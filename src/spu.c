/*
 * spu.c - sound processing unit of the GPL16250-family SoC.  CC0 1.0.
 *
 * Written from the vendor documentation summarised in docs/spu.md (section
 * numbers below refer to it) and from what this ROM's sound driver does.
 * Anything the documents do not settle is marked ASSUMPTION.
 *
 * Registers live in s->io[] like every other peripheral; this file adds
 * the hidden per-channel state (fetch pointer, ADPCM decoder, envelope
 * table position) and runs the channels at the 281.25 kHz frame rate.
 */
#include <math.h>
#include <string.h>
#include "soc.h"

#define IO(a)   (s->io[(a) - 0x7000])
#define ATTR(c, k)  IO(0x7C00 + 16 * (c) + (k))
#define PHASE(c, k) IO(0x7E00 + 16 * (c) + (k))

#define SPU_HZ      281250u
#define OUT_HZ      48000u

enum {
	R_CHEN      = 0x7B80, R_MAINVOL = 0x7B81, R_FIQEN = 0x7B82, R_FIQSTS = 0x7B83,
	R_BEATBASE  = 0x7B84, R_BEATCNT = 0x7B85, R_ENVCLK = 0x7B86, R_RAMPDOWN = 0x7B8A,
	R_STOPSTS   = 0x7B8B, R_ZC = 0x7B8C, R_FLAG = 0x7B8D, R_COMP = 0x7B8E, R_CHSTS = 0x7B8F,
	R_WAVEINL   = 0x7B90, R_WAVEINR = 0x7B91, R_WAVEOUTL = 0x7B92, R_WAVEOUTR = 0x7B93,
	R_REPEATEN  = 0x7B94, R_ENVMODE = 0x7B95, R_TONEREL = 0x7B96, R_ENVIRQ = 0x7B97,
	R_PBEN      = 0x7B98, R_ATTREL = 0x7B9A, R_BANKADDR = 0x7B9F,
	HI          = 0x20,     /* channels 16-31 bank: same layout at +0x20 */
	R_DATECODE  = 0x7BB1,
};

/* ---------------------------------------------------------------- */
/* 32-bit views over the two 16-channel register banks              */

static uint32_t get32(soc_t *s, uint32_t a)
{
	return IO(a) | ((uint32_t)IO(a + HI) << 16);
}

static void set32(soc_t *s, uint32_t a, uint32_t v)
{
	IO(a) = (uint16_t)v;
	IO(a + HI) = (uint16_t)(v >> 16);
}

static int bit_of(soc_t *s, uint32_t a, int ch)
{
	return (get32(s, a) >> ch) & 1;
}

/* ---------------------------------------------------------------- */
/* IMA ADPCM (§2.7: the original GeneralPlus ADPCM matches it)       */

static const int16_t ima_step[89] = {
	7, 8, 9, 10, 11, 12, 13, 14, 16, 17, 19, 21, 23, 25, 28, 31, 34, 37, 41, 45,
	50, 55, 60, 66, 73, 80, 88, 97, 107, 118, 130, 143, 157, 173, 190, 209, 230,
	253, 279, 307, 337, 371, 408, 449, 494, 544, 598, 658, 724, 796, 876, 963,
	1060, 1166, 1282, 1411, 1552, 1707, 1878, 2066, 2272, 2499, 2749, 3024, 3327,
	3660, 4026, 4428, 4871, 5358, 5894, 6484, 7132, 7845, 8630, 9493, 10442,
	11487, 12635, 13899, 15289, 16818, 18500, 20350, 22385, 24623, 27086, 29794,
	32767
};
static const int8_t ima_index[8] = { -1, -1, -1, -1, 2, 4, 6, 8 };

static int adpcm_step(spu_ch_t *h, int code)
{
	int step = ima_step[h->idx];
	int diff = step >> 3;
	if (code & 1) diff += step >> 2;
	if (code & 2) diff += step >> 1;
	if (code & 4) diff += step;
	h->pred += (code & 8) ? -diff : diff;
	if (h->pred > 32767) h->pred = 32767;
	if (h->pred < -32768) h->pred = -32768;
	h->idx += ima_index[code & 7];
	if (h->idx < 0) h->idx = 0;
	if (h->idx > 88) h->idx = 88;
	return h->pred;
}

/* ---------------------------------------------------------------- */
/* addresses                                                         */

static uint32_t wave_addr(soc_t *s, int c)
{
	uint32_t a = ((uint32_t)(ATTR(c, 1) & 0x3F) << 16) | ATTR(c, 0);
	a |= (uint32_t)(ATTR(c, 0xE) & 0x3F) << 22;
	/* ASSUMPTION (§2.6): BankAddr supplies address bits 22 and up. */
	a |= (uint32_t)(IO(R_BANKADDR) & 0x1FF) << 22;
	return a;
}

static uint32_t loop_addr(soc_t *s, int c)
{
	uint32_t a = ((uint32_t)(ATTR(c, 1) & 0x0FC0) << 10) | ATTR(c, 2);
	a |= (uint32_t)((ATTR(c, 0xE) >> 6) & 0x3F) << 22;
	a |= (uint32_t)(IO(R_BANKADDR) & 0x1FF) << 22;
	return a;
}

static uint32_t env_addr(soc_t *s, int c)
{
	uint32_t a = ((uint32_t)(ATTR(c, 7) & 0x3F) << 16) | ATTR(c, 8);
	a |= (uint32_t)(ATTR(c, 0xF) & 0x3F) << 22;
	a |= (uint32_t)(IO(R_BANKADDR) & 0x1FF) << 22;
	return a;
}

/* ---------------------------------------------------------------- */
/* channel start / stop                                              */

static void ch_stop(soc_t *s, int c, const char *why)
{
	spu_t *p = &s->spu;
	uint32_t m = 1u << c;
	p->ch[c].playing = 0;
	p->stop |= m;
	set32(s, R_TONEREL, get32(s, R_TONEREL) & ~m);     /* [G] p.558 */
	/* ASSUMPTION (§4): the ramp-down request clears too; the driver
	   never clears it before reusing a channel. */
	set32(s, R_RAMPDOWN, get32(s, R_RAMPDOWN) & ~m);
	if (s->log && s->trace_spu)
		fprintf(s->log, "spu stop ch%d (%s) frame=%llu\n", c, why, (unsigned long long)s->frame);
}

static void ch_start(soc_t *s, int c)
{
	spu_ch_t *h = &s->spu.ch[c];
	memset(h, 0, sizeof(*h));
	h->playing = 1;
	h->pos = wave_addr(s, c);
	h->acc = ((uint32_t)(PHASE(c, 1) & 7) << 16) | PHASE(c, 5);
	/* §2.7: the first ADPCM word is the initial predictor, which the
	   driver has already put into WDD. */
	h->pred = (int)ATTR(c, 0xB) - 0x8000;
	h->idx = 0;
	h->env_off = 2;          /* ASSUMPTION (§3): pair 0 is preloaded */
	h->rep = -1;
	h->pb_phase = ((uint32_t)(PHASE(c, 0) & 7) << 16) | PHASE(c, 4);
	if (s->log && s->trace_spu)
		fprintf(s->log, "spu start ch%d wave=%06X loop=%06X mode=%04X pan=%04X env=%06X "
			"env0=%04X env1=%04X edd=%04X phase=%05X automode=%d sel=%04X frame=%llu\n",
			c, h->pos, loop_addr(s, c), ATTR(c, 1), ATTR(c, 3), env_addr(s, c),
			ATTR(c, 4), ATTR(c, 6), ATTR(c, 5), h->pb_phase,
			!bit_of(s, R_ENVMODE, c), ATTR(c, 0xD),
			(unsigned long long)s->frame);
	/* ADPCM36 (ChAdpcmSel bit 15 with the ADPCM bit, [G] p.588-593):
	   no document defines its frame format or decoder (docs/spu.md
	   2.7), and no sample in this ROM uses it (docs/spu.md 7).  Rather
	   than decode the frames as plain ADPCM, which would play noise,
	   the channel ends at once as if it held only an end code.
	   ASSUMPTION; never reached with this ROM. */
	if ((ATTR(c, 1) & 0x8000) && (ATTR(c, 0xD) & 0x8000)) {
		if (s->log)
			fprintf(s->log, "spu: ch%d ADPCM36 is not emulated; channel stopped\n", c);
		ch_stop(s, c, "adpcm36");
	}
}

/* §4 rule: a channel starts on the write that makes (ChEn & ~StopSts)
   go from 0 to 1 for its bit. */
static void update_run(soc_t *s, uint32_t before)
{
	spu_t *p = &s->spu;
	uint32_t now = get32(s, R_CHEN) & ~p->stop;
	uint32_t up = now & ~before;
	for (int c = 0; c < 32; c++) {
		uint32_t m = 1u << c;
		if (up & m) ch_start(s, c);
		else if (!(now & m) && p->ch[c].playing) {
			/* ChEn cleared: stops at the next zero crossing ([G] p.610);
			   ASSUMPTION: immediately is close enough.  Like any other
			   stop, this ends a pending ramp-down request: the bank-0
			   driver's voice steal (0x0850D8-0x0850EF) sets the channel's
			   RampDown bit, clears its ChEn bit and later restarts it
			   without clearing RampDown, so a request left set would
			   end the new note at once (docs/spu.md §4). */
			ch_stop(s, c, "ChEn cleared");
		}
	}
}

/* ---------------------------------------------------------------- */
/* register access                                                   */

int spu_io_read(soc_t *s, uint32_t a, uint16_t *v)
{
	spu_t *p = &s->spu;
	uint32_t playing = 0;
	if (a < 0x7B80 || a >= 0x7C00) return 0;
	switch (a) {
	case R_CHSTS: case R_CHSTS + HI:
		for (int c = 0; c < 32; c++) if (p->ch[c].playing) playing |= 1u << c;
		*v = (uint16_t)(a == R_CHSTS ? playing : playing >> 16);
		return 1;
	case R_STOPSTS: case R_STOPSTS + HI:
		*v = (uint16_t)(a == R_STOPSTS ? p->stop : p->stop >> 16);
		return 1;
	case R_DATECODE:
		/* the driver compares this with 0x0614 (§3); ASSUMPTION */
		*v = 0x0614;
		return 1;
	}
	*v = IO(a);
	return 1;
}

int spu_io_write(soc_t *s, uint32_t a, uint16_t v)
{
	spu_t *p = &s->spu;
	uint32_t before;
	if (a < 0x7B80 || a >= 0x7C00) return 0;
	if (s->log && s->trace_spu > 1)
		fprintf(s->log, "spu W %04X = %04X pc=%06X frame=%llu\n", a, v, s->cpu.last_pc,
			(unsigned long long)s->frame);
	before = get32(s, R_CHEN) & ~p->stop;
	switch (a) {
	case R_CHEN: case R_CHEN + HI: {
		int sh = a == R_CHEN ? 0 : 16;
		/* writing 0 to a bit sets that channel's stop status ([S] p.121) */
		p->stop |= ((uint32_t)(uint16_t)~v) << sh;
		IO(a) = v;
		update_run(s, before);
		return 1;
	}
	case R_STOPSTS: case R_STOPSTS + HI: {
		int sh = a == R_STOPSTS ? 0 : 16;
		p->stop &= ~((uint32_t)v << sh);     /* write 1 = clear = start */
		update_run(s, before);
		return 1;
	}
	case R_FIQSTS: case R_FIQSTS + HI:
	case R_ENVIRQ: case R_ENVIRQ + HI:
		IO(a) &= ~v;
		return 1;
	case R_BEATCNT:
		/* bit 15 BIE, bit 14 BIS (read-only, pending), 13:0 count.
		   Writing BIE = 0 clears a pending beat IRQ ([G] p.556);
		   ASSUMPTION: writing 1 to bit 14 also clears it. */
		{
			uint16_t bis = IO(a) & 0x4000;
			if (!(v & 0x8000) || (v & 0x4000)) bis = 0;
			IO(a) = (v & 0xBFFF) | bis;
		}
		s->spu.irq_changed = 1;
		return 1;
	case R_BEATBASE:
		IO(a) = v & 0x7FF;
		p->beat_base = v & 0x7FF;
		return 1;
	case R_FLAG:
		/* 15 Saturate and 5 FOF are write-1-to-clear; 3 Init is a strobe */
		IO(a) = (IO(a) & ~v & 0x8020) | (v & ~0x8028);
		if (v & 8) for (int c = 0; c < 32; c++) p->ch[c].acc = 0;
		return 1;
	case R_WAVEOUTL: case R_WAVEOUTR:
		return 1;                           /* read-only */
	}
	IO(a) = v;
	return 1;
}

int spu_irq(soc_t *s)
{
	uint16_t b = IO(R_BEATCNT);
	return (b & 0xC000) == 0xC000;
}

/* ---------------------------------------------------------------- */
/* per-frame channel work                                            */

static int16_t fetch(soc_t *s, int c, int *ended)
{
	spu_ch_t *h = &s->spu.ch[c];
	uint16_t mode = ATTR(c, 1);
	int tone = (mode >> 12) & 3;
	int tries = 0;
	*ended = 0;
	for (;;) {
		uint16_t w = soc_ppu_read(s, h->pos);
		int end = 0, smp = 0;
		if (mode & 0x8000) {                 /* plain ADPCM */
			if (h->sub == 0 && w == 0xFFFF) end = 1;
			else {
				smp = adpcm_step(h, (w >> (4 * h->sub)) & 0xF);
				if (++h->sub == 4) { h->sub = 0; h->pos++; }
			}
		} else if (mode & 0x4000) {          /* 16-bit PCM, offset binary */
			if (w == 0xFFFF) end = 1;
			else { smp = (int)w - 0x8000; h->pos++; }
		} else {                             /* 8-bit PCM, low byte first */
			int b = h->sub ? (w >> 8) : (w & 0xFF);
			if (b == 0xFF) end = 1;
			else {
				smp = (b - 0x80) * 256;     /* not << 8: b < 0x80 is negative */
				if (++h->sub == 2) { h->sub = 0; h->pos++; }
			}
		}
		if (!end) return (int16_t)smp;
		/* end code */
		if (tone == 1 || ++tries > 2) { *ended = 1; return 0; }
		/* auto-repeat: plain ADPCM drops to PCM after its first region
		   ([G] p.587); the hardware clears the ADPCM bit. */
		if (mode & 0x8000) {
			mode &= ~0x8000;
			ATTR(c, 1) = mode;
		}
		h->pos = loop_addr(s, c);
		h->sub = 0;
	}
}

static void env_load_next(soc_t *s, int c)
{
	spu_ch_t *h = &s->spu.ch[c];
	uint32_t base = env_addr(s, c);
	uint16_t e0 = soc_ppu_read(s, base + h->env_off);
	uint16_t e1 = soc_ppu_read(s, base + h->env_off + 1);
	ATTR(c, 4) = e0;
	ATTR(c, 6) = e1;
	ATTR(c, 5) = (ATTR(c, 5) & 0x00FF) | ((e1 & 0xFF) << 8);
	h->env_off += 2;
	if (e1 & 0x100) {
		/* Envelope repeat ([G] p.597): a loop-control word follows,
		   holding the repeat start (EAoffset) and count.  ASSUMPTION:
		   count in bits 15:9 as in Envelope1, offset in bits 8:0. */
		uint16_t lc = soc_ppu_read(s, base + h->env_off);
		if (h->rep < 0) h->rep = lc >> 9;
		if (h->rep > 0) { h->rep--; h->env_off = lc & 0x1FF; }
		else { h->rep = -1; h->env_off++; }
	}
}

static void env_tick(soc_t *s, int c)
{
	uint16_t e0 = ATTR(c, 4), d = ATTR(c, 5);
	int edd = d & 0x7F, cnt = d >> 8;
	int target = (e0 >> 8) & 0x7F, inc = e0 & 0x7F;
	if (cnt > 0) { ATTR(c, 5) = (uint16_t)(((cnt - 1) << 8) | edd); return; }
	cnt = ATTR(c, 6) & 0xFF;                  /* reload from EnvLoad */
	if (e0 & 0x80) { edd -= inc; if (edd < target) edd = target; }
	else           { edd += inc; if (edd > target) edd = target; }
	ATTR(c, 5) = (uint16_t)((cnt << 8) | edd);
	if (edd == 0 && (e0 & 0x80)) { ch_stop(s, c, "envelope reached 0"); return; }
	if (edd == target && inc) env_load_next(s, c);
}

static const uint32_t rampdown_frames[8] = {
	13 * 16, 13 * 64, 13 * 256, 13 * 1024, 13 * 4096, 13 * 16384, 13 * 32768, 13 * 32768
};

static int ch_step(soc_t *s, int c, uint64_t f)
{
	spu_ch_t *h = &s->spu.ch[c];
	uint32_t m = 1u << c;
	int tone = (ATTR(c, 1) >> 12) & 3;
	uint32_t phase;

	/* pitch bend toward TargetPhase */
	if (bit_of(s, R_PBEN, c)) {
		uint16_t pc = PHASE(c, 7);
		if ((f & ((32u << (pc >> 13)) - 1)) == 0) {
			uint32_t tgt = ((uint32_t)(PHASE(c, 2) & 7) << 16) | PHASE(c, 6);
			uint32_t ph = ((uint32_t)(PHASE(c, 0) & 7) << 16) | PHASE(c, 4);
			uint32_t off = pc & 0xFFF;
			if (pc & 0x1000) ph = (ph > tgt + off) ? ph - off : tgt;
			else             ph = (ph + off < tgt) ? ph + off : tgt;
			PHASE(c, 0) = (PHASE(c, 0) & ~7) | (ph >> 16);
			PHASE(c, 4) = (uint16_t)ph;
		}
	}
	phase = ((uint32_t)(PHASE(c, 0) & 7) << 16) | PHASE(c, 4);

	h->acc += phase;
	while (h->acc >= 0x80000) {
		h->acc -= 0x80000;
		if (tone != 0) {
			int ended;
			int16_t v = fetch(s, c, &ended);
			if (ended) { ch_stop(s, c, "end code"); return 0; }
			ATTR(c, 9) = ATTR(c, 0xB);
			ATTR(c, 0xB) = (uint16_t)(v + 0x8000);
		}
	}

	/* envelope */
	if (get32(s, R_RAMPDOWN) & m) {
		if (f % rampdown_frames[PHASE(c, 3) & 7] == 0) {
			int edd = ATTR(c, 5) & 0x7F;
			edd -= ATTR(c, 0xA) >> 9;
			if (edd <= 0) { ATTR(c, 5) &= ~0x7F; ch_stop(s, c, "ramp-down done"); return 0; }
			ATTR(c, 5) = (ATTR(c, 5) & ~0x7F) | edd;
		}
	} else if (!bit_of(s, R_ENVMODE, c)) {   /* 0 = automatic ([G] p.565) */
		int sel = (IO(R_ENVCLK + (c & 15) / 4 + (c >= 16 ? HI : 0)) >> (4 * (c & 3))) & 0xF;
		if (sel > 11) sel = 11;
		if ((f & ((16u << sel) - 1)) == 0) {
			env_tick(s, c);
			if (!h->playing) return 0;
		}
	}
	return 1;
}

/* mix one 281.25 kHz frame; returns the channel accumulator (sum of all
   channels and WaveIn, before VolSel) in *l, *r */
static void mix_frame(soc_t *s, uint64_t f, int32_t *l, int32_t *r)
{
	spu_t *p = &s->spu;
	int32_t sl = 0, sr = 0;
	int interp = !(IO(R_FLAG) & 0x0200);
	for (int c = 0; c < 32; c++) {
		spu_ch_t *h = &p->ch[c];
		int32_t v, pan, vol, pl, pr;
		if (!h->playing) continue;
		if (!ch_step(s, c, f)) continue;
		v = (int32_t)ATTR(c, 0xB) - 0x8000;
		if (interp) {
			/* ASSUMPTION (§2.5): linear interpolation from WDD0 */
			int32_t v0 = (int32_t)ATTR(c, 9) - 0x8000;
			v = v0 + (int32_t)(((int64_t)(v - v0) * h->acc) >> 19);
		}
		v = v * (ATTR(c, 5) & 0x7F) >> 7;              /* EDD */
		vol = ATTR(c, 3) & 0x7F;
		pan = (ATTR(c, 3) >> 8) & 0x7F;
		if (pan < 64) { pl = 0x7F; pr = 2 * pan; }
		else          { pl = 2 * (127 - pan); pr = 0x7F; }
		sl += (v * vol >> 7) * pl >> 7;
		sr += (v * vol >> 7) * pr >> 7;
	}
	sl += (int16_t)IO(R_WAVEINL);
	sr += (int16_t)IO(R_WAVEINR);
	*l = sl;
	*r = sr;
}

/* ---------------------------------------------------------------- */
/* Compressor ([G] p.573-577, [S] p.125-129, docs/spu.md 2.8)       */

/* Detector time constants for the current 0x7B8E / 0x7B9A values:
   "real" time = AttackTime (ReleaseTime) x scale x about 1.5 ms ([G]
   p.574-575, [S] p.127-128).  ASSUMPTION: that time is the time
   constant of a one-pole follower run at the frame rate; time 0 means no
   smoothing. */
static void comp_coefs(spu_t *p, uint16_t cr, uint16_t at)
{
	static const int scale[4] = { 1, 4, 16, 64 };
	uint32_t key = 0x80000000u | (uint32_t)cr << 16 | at;   /* never 0 */
	double ta, tr;
	if (p->comp_key == key) return;
	p->comp_key = key;
	ta = (at >> 8) * scale[(cr >> 6) & 3] * 0.0015;
	tr = (at & 0xFF) * scale[(cr >> 4) & 3] * 0.0015;
	p->comp_katt = ta > 0 ? 1.0 - exp(-1.0 / (ta * SPU_HZ)) : 1.0;
	p->comp_krel = tr > 0 ? 1.0 - exp(-1.0 / (tr * SPU_HZ)) : 1.0;
}

/* One frame.  al, ar: the channel accumulator (before VolSel, 16-bit
   units per channel); *l, *r: the same after VolSel, scaled in place by
   the compressor's gain.  What [G] fixes:
   - the detector sees the wave data of all channels before the main
     volume multiplier, and the compressor sets the volume that goes into
     that multiplier (p.573, block diagram);
   - level scale: "the maximum value of wave data at all channels is 1",
     and compression starts above Threshold/0x80 (p.573).  INFERRED from
     [S] p.129, whose recommended limit threshold is 1/gain for each
     VolSel gain (x4: 0x20, x16: 0x08, x32: 0x04): 1 is 32 full-scale
     channels, before VolSel;
   - Peak or RMS detection (0x7B8E bit 15, p.576, [S] p.126-127);
   - above the threshold the output level rises by Ratio (1/2 ... 1/8,
     7 = limiter) of the input level (p.575 graph, p.577);
   - attack and release times (p.574-575, see comp_coefs);
   - DisZC = 0: a volume change waits for a zero crossing (p.576).
   The rest is ASSUMPTION: the stereo detector takes the larger of L and
   R; RMS is the root of the mean square averaged with the same attack /
   release follower; the gain is not quantised to 7 bits like MainVol;
   Threshold 0 ("not allowed") disables compression. */
static void compress_frame(soc_t *s, int32_t al, int32_t ar, int32_t *l, int32_t *r)
{
	static const double ratio[8] = { 1. / 2, 1. / 3, 1. / 4, 1. / 5, 1. / 6, 1. / 7, 1. / 8, 0 };
	spu_t *p = &s->spu;
	uint16_t cr = IO(R_COMP);
	int peak = (cr >> 15) & 1;
	double thr = ((cr >> 8) & 0x7F) / 128.0;
	double x, lev, g = 1.0;
	int sl, sr;

	comp_coefs(p, cr, IO(R_ATTREL));
	al = al < 0 ? -al : al;
	ar = ar < 0 ? -ar : ar;
	x = (al > ar ? al : ar) / (32.0 * 32768.0);
	if (!peak) x *= x;
	p->comp_env += (x - p->comp_env) * (x > p->comp_env ? p->comp_katt : p->comp_krel);
	lev = peak ? p->comp_env : sqrt(p->comp_env);
	if (thr > 0 && lev > thr)
		g = (thr + (lev - thr) * ratio[cr & 7]) / lev;

	/* DisZC = 0: take the new gain only when the left or the right
	   output changes sign or touches 0 (comp_sign holds the last signs
	   as sign + 1 in bits 1:0 (L) and 3:2 (R)) */
	sl = (*l > 0) - (*l < 0);
	sr = (*r > 0) - (*r < 0);
	if ((cr & 0x0008) || sl * ((p->comp_sign & 3) - 1) <= 0 ||
	    sr * (((p->comp_sign >> 2) & 3) - 1) <= 0)
		p->comp_gain = g;
	p->comp_sign = (sl + 1) | (sr + 1) << 2;

	if (p->comp_gain != 1.0) {
		*l = (int32_t)(*l * p->comp_gain);
		*r = (int32_t)(*r * p->comp_gain);
	}
}

static void wav_put16(FILE *f, uint16_t v) { fputc(v & 0xFF, f); fputc(v >> 8, f); }
static void wav_put32(FILE *f, uint32_t v) { wav_put16(f, (uint16_t)v); wav_put16(f, (uint16_t)(v >> 16)); }

static void wav_header(FILE *f, uint32_t frames)
{
	fwrite("RIFF", 1, 4, f); wav_put32(f, 36 + frames * 4);
	fwrite("WAVEfmt ", 1, 8, f); wav_put32(f, 16);
	wav_put16(f, 1); wav_put16(f, 2); wav_put32(f, OUT_HZ); wav_put32(f, OUT_HZ * 4);
	wav_put16(f, 4); wav_put16(f, 16);
	fwrite("data", 1, 4, f); wav_put32(f, frames * 4);
}

int spu_open_wav(soc_t *s, const char *path)
{
	s->spu.wav = fopen(path, "wb");
	if (!s->spu.wav) return -1;
	wav_header(s->spu.wav, 0);
	return 0;
}

void spu_close_wav(soc_t *s)
{
	if (!s->spu.wav) return;
	fseek(s->spu.wav, 0, SEEK_SET);
	wav_header(s->spu.wav, s->spu.wav_frames);
	fclose(s->spu.wav);
	s->spu.wav = NULL;
}

/* Advance the SPU by a 1/(fps*lines) slice of time. */
void spu_run(soc_t *s, uint32_t slices_per_sec)
{
	spu_t *p = &s->spu;
	uint32_t n;
	p->frac += SPU_HZ;
	n = p->frac / slices_per_sec;
	p->frac %= slices_per_sec;
	while (n--) {
		uint64_t f = ++p->count;
		int32_t l, r;
		/* beat counter ([G] p.556): base count every 4 frames */
		if ((f & 3) == 0 && p->beat_base) {
			if (p->beat_div == 0) {
				uint16_t b = IO(R_BEATCNT);
				p->beat_div = p->beat_base;
				if (b & 0x3FFF) {
					b = (b & 0xC000) | ((b & 0x3FFF) - 1);
					if (!(b & 0x3FFF)) { b |= 0x4000; p->irq_changed = 1; }
					IO(R_BEATCNT) = b;
				} else if ((b & 0xC000) == 0x8000) {
					/* BeatCnt already 0 with BIE set: [G] p.556 draws
					   the IRQ as the condition "BeatCnt == 0", not as
					   a 1->0 edge.  ASSUMPTION: it is sampled at the
					   base-count reload, so it fires one tick after the
					   write.  The music driver relies on this: on a
					   song loop (bank 6 0x02434D) and on resume
					   (bank 0 0x084A13) it writes 0xC000 and waits for
					   the next beat IRQ (docs/spu.md section 7). */
					IO(R_BEATCNT) = b | 0x4000;
					p->irq_changed = 1;
				}
			}
			p->beat_div--;
		}
		mix_frame(s, f, &l, &r);
		{
			/* VolSel: share of the mix per channel (00 = 1/32 ...
			   11 = 1, [G] p.552) */
			static const int shift[4] = { 5, 3, 1, 0 };
			int sh = shift[(IO(R_FLAG) >> 6) & 3];
			int32_t vl = l >> sh, vr = r >> sh;
			if (IO(R_FLAG) & 0x0800) compress_frame(s, l, r, &vl, &vr);
			p->accl += vl; p->accr += vr; p->nacc++;
		}
		p->ofrac += OUT_HZ;
		if (p->ofrac >= SPU_HZ) {
			float fl, fr;
			int32_t ol, or_;
			int mv = IO(R_MAINVOL) & 0x7F;
			p->ofrac -= SPU_HZ;
			fl = (float)p->accl / p->nacc / 32768.f;
			fr = (float)p->accr / p->nacc / 32768.f;
			p->accl = p->accr = 0; p->nacc = 0;
			ol = (int32_t)(fl * mv / 128.f * 32767.f);
			or_ = (int32_t)(fr * mv / 128.f * 32767.f);
			/* Saturate flag ([G] p.551): set when the output clips */
			if (ol > 32767 || ol < -32768 || or_ > 32767 || or_ < -32768)
				IO(R_FLAG) |= 0x8000;
			ol = ol > 32767 ? 32767 : ol < -32768 ? -32768 : ol;
			or_ = or_ > 32767 ? 32767 : or_ < -32768 ? -32768 : or_;
			IO(R_WAVEOUTL) = (uint16_t)ol;
			IO(R_WAVEOUTR) = (uint16_t)or_;
			if (p->wav) {
				wav_put16(p->wav, (uint16_t)ol);
				wav_put16(p->wav, (uint16_t)or_);
				p->wav_frames++;
			}
		}
	}
	/* write the phase accumulators back where the CPU can read them */
	for (int c = 0; c < 32; c++) if (p->ch[c].playing) {
		PHASE(c, 1) = (PHASE(c, 1) & ~7) | (p->ch[c].acc >> 16);
		PHASE(c, 5) = (uint16_t)p->ch[c].acc;
	}
}

void spu_reset(soc_t *s)
{
	FILE *w = s->spu.wav;
	uint32_t wf = s->spu.wav_frames;
	memset(&s->spu, 0, sizeof(s->spu));
	s->spu.wav = w;
	s->spu.wav_frames = wf;
	s->spu.stop = 0xFFFFFFFFu;
	s->spu.comp_gain = 1.0;
}

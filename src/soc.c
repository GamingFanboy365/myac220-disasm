/*
 * soc.c - GPL16250-family SoC model.  CC0 1.0.
 *
 * Register behaviour comes from GeneralPlus documentation (see
 * docs/hardware.md and docs/ppu.md) and from what the game code does
 * with each register.  Anything guessed is marked ASSUMPTION.
 */
#include <stdlib.h>
#include <string.h>
#include "soc.h"

/* Timing (docs/hardware.md "Timing").
 *
 * CPU_HZ: the start-up code (0x00F80E-0x00F813, every bank) writes
 * P_PLLN 0x7817 = 0x20 and P_Clock_Ctrl 0x7807 = 0x8418.  In the
 * same-family GPL162002A/162003A Programming Guide V1.0 (p.15-18) PLLN
 * 0x20 is the 96 MHz setting (PLL = PLLN x 3 MHz), 0x8418 sets FAST
 * (bit 15), CLK96M "current clock is 96 MHz" (bit 3) and CLKDIV = 0
 * (SYSCLK = clock source), and the CPU runs from SYSCLK.
 *
 * FPS, LINES, VBLANK_LINE: GPL32900A Programming Guide V0.1 §13.1
 * (QVGA 320x240 at 60 fps in NTSC) and §13.7 (NTSC line counter 0-262,
 * i.e. 263 lines); 240 visible lines, so vblank starts at line 240.
 * ASSUMPTION: the handheld runs the PPU in this NTSC QVGA timing (the
 * ROM never writes the TFT timing registers 0x7050-0x706F), and a
 * frame is exactly 1/60 s (the guide gives no finer rate).
 *
 * The CPU runs to an absolute cycle target at the end of each line,
 * so a frame is exactly CPU_HZ / FPS cycles on average and no
 * instruction's overrun is lost. */
#define CPU_HZ          96000000u
#define FPS             60
#define LINES           263
#define VBLANK_LINE     240
#define CYCLES_PER_FRAME ((uint64_t)CPU_HZ / FPS)
/* cycle count at the end of line 'line' of frame 'frame' */
#define LINE_END(frame, line) \
	((uint64_t)(frame) * CYCLES_PER_FRAME + ((uint64_t)(line) + 1) * CPU_HZ / (FPS * LINES))

/* Memory wait states.  The start-up code writes P_MCS0_Ctrl 0x7820 =
 * 0x7F8B: in the GPL162002A guide (p.29-31) that is 128 pages of NOR
 * flash (CS0MD = 10) with CS0WAIT = 11, and an access takes
 * (CS0WAIT + 1) SYSCLK cycles; the reset value is 0x003F (CS0WAIT 15).
 * ASSUMPTION: one of those cycles is the access the base cycle count
 * already includes, so a flash access adds CS0WAIT cycles (the DM/PM
 * term of the unSP guide's Appendix D); internal RAM and the registers
 * below 0x8000 add none.  Instruction fetches go through the I-cache
 * that the start-up code turns on (P_Cache_Ctrl 0x7819 bit 0, per the
 * GPL951_Body.h header; the sibling GPL162004A's datasheet gives 4 KB).
 * ASSUMPTION: every cached fetch hits, since no document gives the
 * cache's line length, mapping or miss cost; with the cache off a fetch
 * from flash pays the flash wait. */
#define R_MCS0_CTRL     0x7820

/* register addresses */
enum {
	R_PPU_IRQ_EN   = 0x7062,
	R_PPU_IRQ_ST   = 0x7063,
	R_SPDMA_SRC    = 0x7070,
	R_SPDMA_DST    = 0x7071,
	R_SPDMA_NUM    = 0x7072,
	R_PPU_RAMBANK  = 0x707E,
	R_STATE        = 0x780F,
	R_CACHE        = 0x7819,
	R_IOA_DATA     = 0x7860,
	R_IOB_DATA     = 0x7868,
	R_IOC_DATA     = 0x7870,
	R_IOD_DATA     = 0x7878,
	R_DMA_CTRL     = 0x7A80,
	R_DMA_SRC      = 0x7A81,
	R_DMA_DST      = 0x7A82,
	R_DMA_LEN      = 0x7A83,
	R_DMA_SRC_HI   = 0x7A84,
	R_DMA_DST_HI   = 0x7A85,
	R_DMA_LEN_HI   = 0x7A86,
	R_DMA_STATUS   = 0x7ABF,
};

#define IO(a) (s->io[(a) - 0x7000])

int soc_load_rom(soc_t *s, const char *path)
{
	FILE *f = fopen(path, "rb");
	long len;
	uint8_t *buf;
	if (!f) return -1;
	fseek(f, 0, SEEK_END);
	len = ftell(f);
	fseek(f, 0, SEEK_SET);
	buf = malloc(len);
	if (!buf || fread(buf, 1, len, f) != (size_t)len) { fclose(f); free(buf); return -1; }
	fclose(f);
	s->rom_words = len / 2;
	/* see rom_word(): a power-of-two flash repeats, others end */
	s->rom_mask = (s->rom_words && !(s->rom_words & (s->rom_words - 1))) ? s->rom_words - 1 : 0xffffffffu;
	cpu_code_changed(&s->cpu);
	s->rom = malloc(s->rom_words * 2);
	for (uint32_t i = 0; i < s->rom_words; i++)
		s->rom[i] = buf[2 * i] | (buf[2 * i + 1] << 8);   /* file is little-endian words */
	free(buf);
	/* Every bank's reset vector (flash word 0xFFF7) is 0xF800, crt0_reset
	   (docs/memory-map.md).  A dump read with a chip programmer often has
	   the two bytes of each word the other way round; recognise that by the
	   vector and swap the whole image back, so either form works. */
	if (s->rom_words > 0xFFF7 && s->rom[0xFFF7] != 0xF800) {
		if (s->rom[0xFFF7] == 0x00F8) {
			for (uint32_t i = 0; i < s->rom_words; i++)
				s->rom[i] = (uint16_t)((s->rom[i] >> 8) | (s->rom[i] << 8));
			fprintf(stderr, "%s: bytes in each word are swapped (big-endian dump); "
				"swapped back while loading\n", path);
		} else
			fprintf(stderr, "%s: reset vector at word 0xFFF7 is %04X, not F800; "
				"this does not look like a My Arcade Go Gamer Portable flash image\n",
				path, s->rom[0xFFF7]);
	}
	/* a full dump is 128 MiB (8 banks of 16 MiB); a single-game image
	   from tools/extract_games.py is one 16 MiB bank */
	if (s->rom_words && s->rom_words != 8u * 0x800000 && s->rom_words != 0x800000)
		fprintf(stderr, "%s: %ld bytes, neither 128 MiB (a full dump) nor 16 MiB "
			"(a single-game image); %s\n", path, len, s->rom_words < 8u * 0x800000
			? "games in banks past the end of the file will not run"
			: "only the first 128 MiB are used");
	return 0;
}

static inline uint16_t rom_word(soc_t *s, uint32_t a)
{
	uint32_t i = (uint32_t)s->bank * BANK_WORDS + (a & (BANK_WORDS - 1));
	/* A flash smaller than 128 MiB whose size is a power of two (such as
	   a 16 MiB single-game image from tools/extract_games.py) has no pins
	   for the top address lines, so it repeats through the whole space and
	   port D's bank bits are ignored.  Other sizes (a truncated dump) read
	   0xFFFF past the end. */
	i &= s->rom_mask;
	return i < s->rom_words ? s->rom[i] : 0xffff;
}

uint16_t soc_ppu_read(soc_t *s, uint32_t a)
{
	/* ASSUMPTION: the PPU sees the same space as the CPU, extended past
	   22 bits so the whole 16 MiB bank is reachable. */
	if (a < 0x7000) return s->ram[a];
	if (a < 0x20000) return rom_word(s, a);
	return rom_word(s, a - 0x20000);
}

static void update_irqs(soc_t *s)
{
	uint16_t lines = 0;
	if (IO(R_PPU_IRQ_EN) & IO(R_PPU_IRQ_ST)) lines |= 1 << 5;   /* IRQ5 = PPU */
	if (spu_irq(s)) lines |= 1 << 4;                            /* IRQ4 = SPU beat */
	s->cpu.irq_lines = lines;
}

static void note_io(soc_t *s, uint32_t a, int write, uint16_t v)
{
	int bit = write ? 2 : 1;
	/* GPIO ports: log every distinct reading location, not just the first */
	if (s->trace_io && !write && a >= 0x7860 && a < 0x7890 && s->log) {
		static uint32_t seen[256];
		static int nseen;
		uint32_t key = ((a & 0xff) << 22) | s->cpu.last_pc;
		int k;
		for (k = 0; k < nseen; k++) if (seen[k] == key) break;
		if (k == nseen && nseen < 256) {
			seen[nseen++] = key;
			fprintf(s->log, "port R %04X = %04X  pc=%06X\n", a, v, s->cpu.last_pc);
		}
	}
	if (s->trace_io && !(s->io_seen[a - 0x7000] & bit) && s->log)
		fprintf(s->log, "io %s %04X = %04X  pc=%06X\n", write ? "W" : "R", a, v,
			s->cpu.last_pc);
	s->io_seen[a - 0x7000] |= bit;
}

static void set_bank_from_portd(soc_t *s, uint16_t v)
{
	/* ASSUMPTION (to be confirmed in the menu's game-launch code): port D
	   bits 15, 1 and 2 drive the flash's top address lines. */
	int b = ((v >> 15) & 1) | (v & 2) | (v & 4);
	if ((b != s->bank || s->cpu.last_pc < 0x7000) && s->log)
		fprintf(s->log, "bank %d -> %d (portd=%04X pc=%06X game=%04X frame=%llu)\n", s->bank, b, v,
			s->cpu.last_pc, s->ram[0x0602], (unsigned long long)s->frame);
	if (b != s->bank) cpu_code_changed(&s->cpu);
	s->bank = b;
}

static void do_dma(soc_t *s)
{
	uint32_t src = ((uint32_t)IO(R_DMA_SRC_HI) << 16) | IO(R_DMA_SRC);
	uint32_t dst = ((uint32_t)IO(R_DMA_DST_HI) << 16) | IO(R_DMA_DST);
	uint32_t len = ((uint32_t)IO(R_DMA_LEN_HI) << 16) | IO(R_DMA_LEN);
	if (s->log && s->trace_io > 1)
		fprintf(s->log, "dma %06X -> %06X len %X ctrl %04X\n", src, dst, len, IO(R_DMA_CTRL));
	if (src == s->dma_break) s->cpu.halted = 2;
	/* The DMA engine's addresses are wider than the CPU's 22 bits: games
	   copy from flash words past 0x3DFFFF of their bank (e.g. source
	   0x447D80 in bank 3), so reads above 0x8000 go through the same
	   extended mapping the PPU uses. */
	for (uint32_t i = 0; i < len; i++) {
		uint32_t a = src + i, d = dst + i;
		uint16_t v = (a < 0x8000) ? soc_read(s, a) : soc_ppu_read(s, a);
		if (d < 0x8000) soc_write(s, d, v);
		else if (s->log && s->trace_io)
			fprintf(s->log, "dma write to %06X ignored\n", d);
	}
	if (s->harvest_dir) harvest_note_dma(s, src, dst, len);
	IO(R_DMA_STATUS) |= 1;
	IO(R_DMA_CTRL) &= ~1;
}

static void do_sprite_dma(soc_t *s, uint16_t num)
{
	/* ASSUMPTION: NUMBER is count-1, unit is 16-bit words, source in
	   page 0, target is a 0x7xxx PPU RAM address. */
	uint32_t src = IO(R_SPDMA_SRC);
	uint32_t dst = IO(R_SPDMA_DST);
	if (src != s->spdma_src[0]) { s->spdma_src[1] = s->spdma_src[0]; s->spdma_src[0] = (uint16_t)src; }
	for (uint32_t i = 0; i <= num; i++)
		soc_write(s, (dst + i) & 0xffff, soc_read(s, (src + i) & 0xffff));
	IO(R_SPDMA_NUM) = 0;
	IO(R_PPU_IRQ_ST) |= 1 << 2;
	update_irqs(s);
}

static uint16_t io_read(soc_t *s, uint32_t a)
{
	uint16_t v;
	if (a >= 0x7400 && a < 0x7800)
		return s->spram[IO(R_PPU_RAMBANK) & 1][a - 0x7400];
	if (spu_io_read(s, a, &v)) { note_io(s, a, 0, v); return v; }

	switch (a) {
	case R_STATE: v = 0x0002; break;                    /* PLL stable */
	case R_CACHE: v = (IO(a) & ~2) | 1; break;          /* not busy, ready */
	case R_IOA_DATA: case R_IOB_DATA: case R_IOC_DATA: case R_IOD_DATA: {
		int p = (a - R_IOA_DATA) >> 3;
		uint16_t dir = IO(a + 2);
		v = (s->port_out[p] & dir) | (s->port_in[p] & ~dir);
		if (p == 1) v = sbus_read_port(s, v);
		break;
	}
	default: v = IO(a); break;
	}
	note_io(s, a, 0, v);
	return v;
}

static void io_write_reg(soc_t *s, uint32_t a, uint16_t v)
{
	note_io(s, a, 1, v);
	if (a >= 0x7400 && a < 0x7800) {
		s->spram[IO(R_PPU_RAMBANK) & 1][a - 0x7400] = v;
		return;
	}
	if (spu_io_write(s, a, v)) {
		if (s->spu.irq_changed) { s->spu.irq_changed = 0; update_irqs(s); }
		return;
	}
	switch (a) {
	case R_IOD_DATA + 2:   /* port D direction: re-evaluate driven pins */
		IO(a) = v;
		set_bank_from_portd(s, s->port_out[3] & v);
		return;
	case R_PPU_IRQ_ST:
		IO(a) &= ~v;
		update_irqs(s);
		return;
	case R_PPU_IRQ_EN:
		IO(a) = v;
		update_irqs(s);
		return;
	case R_SPDMA_NUM:
		IO(a) = v;
		do_sprite_dma(s, v);
		return;
	case R_DMA_CTRL:
		IO(a) = v;
		if (v & 1) do_dma(s);
		return;
	case R_DMA_STATUS:
		IO(a) &= ~v;
		return;
	case R_IOA_DATA: case R_IOB_DATA: case R_IOC_DATA: case R_IOD_DATA: {
		int p = (a - R_IOA_DATA) >> 3;
		s->port_out[p] = v;
		IO(a) = v;
		if (p == 3) set_bank_from_portd(s, v & IO(R_IOD_DATA + 2));
		return;
	}
	}
	IO(a) = v;
}

static void io_write(soc_t *s, uint32_t a, uint16_t v)
{
	io_write_reg(s, a, v);
	/* port B data, buffer and direction drive the serial device
	   (eeprom.c); ASSUMPTION: data and buffer writes set the same latch */
	if (s->sbus.attached && a >= R_IOB_DATA && a <= R_IOB_DATA + 2) {
		if (a != R_IOB_DATA + 2) s->sbus.latch = v;
		sbus_pins_changed(s);
	}
}

uint16_t soc_read(void *ctx, uint32_t a)
{
	soc_t *s = ctx;
	if (a >= s->rwatch_lo && a <= s->rwatch_hi && s->log)
		fprintf(s->log, "rwatch %06X  pc=%06X frame=%llu\n", a, s->cpu.last_pc,
			(unsigned long long)s->frame);
	if (a < 0x7000) return s->ram[a];
	if (a < 0x8000) return io_read(s, a);
	if (a < 0x20000) return rom_word(s, a);
	return rom_word(s, a - 0x20000);
}

void soc_write(void *ctx, uint32_t a, uint16_t v)
{
	soc_t *s = ctx;
	if (a < 0x7000) {
		if (a == s->watch && s->log)
			fprintf(s->log, "watch %04X = %04X  pc=%06X frame=%llu\n", a, v, s->cpu.last_pc,
				(unsigned long long)s->frame);
		s->ram[a] = v;
		return;
	}
	if (a < 0x8000) { io_write(s, a, v); return; }
	if (s->log && s->trace_io)
		fprintf(s->log, "write to ROM %06X = %04X pc=%06X\n", a, v, s->cpu.last_pc);
}

static unsigned bus_wait(void *ctx, uint32_t a, int fetch)
{
	soc_t *s = ctx;
	if (a < 0x8000) return 0;
	if (fetch && (IO(R_CACHE) & 1)) return 0;
	return IO(R_MCS0_CTRL) & 15;
}

void soc_init(soc_t *s)
{
	memset(s, 0, sizeof(*s));
	s->cpu.ctx = s;
	s->cpu.read = soc_read;
	s->cpu.write = soc_write;
	s->cpu.wait = bus_wait;
	for (int i = 0; i < 4; i++) s->port_in[i] = 0xffff;
}

/* Put port D in the state the menu's launcher (0x0A76C2 in bank 0) leaves
   it in before jumping to a bank's reset vector: pins 15, 3, 2, 1 driven,
   carrying the bank number. */
void soc_preset_bank(soc_t *s, int b)
{
	uint16_t v = ((b & 1) ? 0x8000 : 0) | (b & 2) | (b & 4);
	IO(R_IOD_DATA + 2) |= 0x800E;
	IO(R_IOD_DATA + 3) |= 0x800E;
	s->port_out[3] = (s->port_out[3] & 0x7FF1) | v;
	IO(R_IOD_DATA) = s->port_out[3];
	s->bank = b;
	cpu_code_changed(&s->cpu);
}

/* Set up the hand-off the menu's launcher leaves for a game bank:
   warm-boot flag in 0x7841 and the game's BCD ID in RAM 0x0602. */
void soc_preset_game(soc_t *s, uint16_t bcd_id)
{
	IO(0x7841) &= 0x00FF;
	s->ram[0x0602] = bcd_id;
}

/* The block the menu writes before launching a game (bank 0: 0x0A6621
   writes the signature, 0x07FE16 the parameters; see docs/menu.md).
   Games check the "CHIP" signature at 0x0400 before they read the
   catalog number at 0x0412; without it they fall back to catalog 0 and
   relaunch the menu.  0x0410/0x0411 (menu RAM 0x2044/0x2045) are left
   at 0.  0x041C is the music volume (menu RAM 0x214A, 0x3F by default;
   see docs/memory-map.md). */
void soc_preset_handoff(soc_t *s, uint16_t catalog)
{
	s->ram[0x0400] = 'C';
	s->ram[0x0401] = 'H';
	s->ram[0x0402] = 'I';
	s->ram[0x0403] = 'P';
	s->ram[0x0412] = catalog;
	s->ram[0x041C] = 0x3F;
	/* The menu leaves P_PPU_Enable (0x707F) with bits 5 and 6 set, and
	   games test bit 6 to choose how they program the sprite segment
	   (e.g. 0x0B5924 in bank 3); without it City Battle draws garbage
	   sprites.  Registers survive the bank switch on real hardware. */
	IO(0x707F) |= 0x0060;
}

/* The menu's catalog -> program table: 600 words at CPU 0x1ED1EE in
   bank 0 (flash word 0x1CD1EE); 0xFFFF = no game.  See docs/menu.md. */
int soc_catalog_program(soc_t *s, int catalog)
{
	uint32_t i = 0x1CD1EE + (uint32_t)catalog;
	uint16_t v;
	if (catalog < 0 || catalog >= 600 || i >= s->rom_words) return -1;
	v = s->rom[i];
	return v == 0xFFFF ? -1 : v;
}

void soc_reset(soc_t *s)
{
	memset(s->ram, 0, sizeof(s->ram));
	memset(s->io, 0, sizeof(s->io));
	/* chip-select control registers: reset value per the GPL162002A
	   guide p.30 ff. (slowest wait states until the start-up code sets
	   them) */
	for (int i = 0; i < 5; i++) IO(R_MCS0_CTRL + i) = 0x003F;
	memset(s->spram, 0, sizeof(s->spram));
	/* ASSUMPTION: 0x7841 reads 0x01FF after power-on.  Every bank's start-up
	   code treats 0x1FF as "cold boot" (e.g. 0x0A6559 in bank 0, 0x0CABD9
	   in bank 1); the menu's launcher clears bit 8 before jumping to a game
	   bank's reset vector, and the game then reads its ID from RAM 0x0602. */
	IO(0x7841) = 0x01FF;
	spu_reset(s);
	sbus_reset(s);
	s->line = 0;
	cpu_reset(&s->cpu);
}

void soc_run_frame(soc_t *s)
{
	for (s->line = 0; s->line < LINES; s->line++) {
		if (s->line == VBLANK_LINE) {
			ppu_render(s);
			IO(R_PPU_IRQ_ST) |= 1;      /* vblank */
			update_irqs(s);
		}
		cpu_run_until(&s->cpu, LINE_END(s->frame, s->line));
		spu_run(s, FPS * LINES);
		if (s->spu.irq_changed) { s->spu.irq_changed = 0; update_irqs(s); }
		if (s->cpu.halted) break;
	}
	s->frame++;
}

/* ------------------------------------------------------------------ */
/* Savestates.
 *
 * File format (all integers little-endian):
 *   "MYACSTAT"            8-byte magic
 *   u32 version           STATE_VERSION
 *   u32 rom_words, u32 rom_hash   the flash image the state belongs to
 *   chunks: 4-char tag, u32 length in bytes, payload
 *     CPU   registers, flags, shadow bank, interrupt nesting, cycles
 *     CPUP  CPU pipeline state for the stall rules (src/cpu.h cpu_pipe)
 *     MEM   RAM 0x0000-0x6FFF
 *     IO    register file 0x7000-0x7FFF and the two sprite-RAM halves
 *     SOC   bank, line, frame, port latches and inputs, sprite-DMA
 *           sources, frame buffer
 *     SPU   SPU timing, beat counter, output resampler, compressor,
 *           all 32 channels' hidden state
 *     SBUS  serial device (only when one is attached)
 *     END   (length 0)
 * A loader skips chunks it does not know, so new chunks can be added
 * without a version change; a changed chunk layout bumps the version.
 * The ROM itself is not stored.
 */
/* 3: either the SPU compressor state or (on another branch) the vendor
 *    cycle counts and the CPUP chunk;
 * 4: both (the two version-3 layouts were merged) */
#define STATE_VERSION 4

typedef struct { uint8_t *p; size_t n, cap; int err; } sbuf_t;

static void sb_put(sbuf_t *b, const void *d, size_t n)
{
	if (b->n + n > b->cap) {
		size_t c = b->cap ? b->cap * 2 : 65536;
		uint8_t *q;
		while (c < b->n + n) c *= 2;
		q = realloc(b->p, c);
		if (!q) { b->err = 1; return; }
		b->p = q; b->cap = c;
	}
	memcpy(b->p + b->n, d, n);
	b->n += n;
}
static void put8(sbuf_t *b, uint8_t v) { sb_put(b, &v, 1); }
static void put16(sbuf_t *b, uint16_t v) { put8(b, (uint8_t)v); put8(b, (uint8_t)(v >> 8)); }
static void put32(sbuf_t *b, uint32_t v) { put16(b, (uint16_t)v); put16(b, (uint16_t)(v >> 16)); }
static void put64(sbuf_t *b, uint64_t v) { put32(b, (uint32_t)v); put32(b, (uint32_t)(v >> 32)); }
static void put16s(sbuf_t *b, const uint16_t *v, size_t n) { for (size_t i = 0; i < n; i++) put16(b, v[i]); }

/* chunk: tag, then a length patched in by chunk_end */
static size_t chunk_begin(sbuf_t *b, const char *tag)
{
	sb_put(b, tag, 4);
	put32(b, 0);
	return b->n;
}
static void chunk_end(sbuf_t *b, size_t start)
{
	uint32_t len = (uint32_t)(b->n - start);
	if (b->err) return;
	for (int i = 0; i < 4; i++) b->p[start - 4 + i] = (uint8_t)(len >> (8 * i));
}

typedef struct { const uint8_t *p; size_t n, pos; int err; } rbuf_t;

static uint8_t get8(rbuf_t *r) { if (r->pos >= r->n) { r->err = 1; return 0; } return r->p[r->pos++]; }
static uint16_t get16(rbuf_t *r) { uint16_t v = get8(r); return (uint16_t)(v | get8(r) << 8); }
static uint32_t get32(rbuf_t *r) { uint32_t v = get16(r); return v | (uint32_t)get16(r) << 16; }
static uint64_t get64(rbuf_t *r) { uint64_t v = get32(r); return v | (uint64_t)get32(r) << 32; }
static void get16s(rbuf_t *r, uint16_t *v, size_t n) { for (size_t i = 0; i < n; i++) v[i] = get16(r); }

/* identifies the flash image without storing it: length plus a hash of
   every 4096th word */
static uint32_t rom_hash(const soc_t *s)
{
	uint32_t h = 2166136261u;
	for (uint32_t i = 0; i < s->rom_words; i += 4096) { h ^= s->rom[i]; h *= 16777619u; }
	return h;
}

static uint64_t d2u(double d) { uint64_t u; memcpy(&u, &d, 8); return u; }
static double u2d(uint64_t u) { double d; memcpy(&d, &u, 8); return d; }

int soc_save_state(soc_t *s, const char *path)
{
	sbuf_t b = { 0 };
	size_t c;
	cpu_t *k = &s->cpu;
	spu_t *p = &s->spu;
	FILE *f;
	int ok;

	sb_put(&b, "MYACSTAT", 8);
	put32(&b, STATE_VERSION);
	put32(&b, s->rom_words);
	put32(&b, rom_hash(s));

	c = chunk_begin(&b, "CPU ");
	put16s(&b, k->r, 16);
	put16(&b, k->fr);
	put16s(&b, k->shadow, 5);
	put32(&b, (uint32_t)k->depth);
	put16s(&b, k->frame_info, 32);
	put32(&b, (uint32_t)k->in_fiq);
	put64(&b, k->cycles);
	put32(&b, (uint32_t)k->halted);
	put16(&b, k->irq_lines);
	put32(&b, (uint32_t)k->fiq_line);
	put32(&b, k->last_pc);
	put32(&b, k->unknown_ops);
	put16s(&b, k->sb_ctx, 3);
	chunk_end(&b, c);

	c = chunk_begin(&b, "CPUP");
	put16s(&b, k->pipe.wr, 2);
	put8(&b, k->pipe.memw); put8(&b, k->pipe.brnt); put8(&b, k->pipe.flagw);
	put8(&b, k->pipe.mac); put8(&b, k->pipe.bank); put8(&b, k->pipe.nointr);
	chunk_end(&b, c);

	c = chunk_begin(&b, "MEM ");
	put16s(&b, s->ram, 0x7000);
	chunk_end(&b, c);

	c = chunk_begin(&b, "IO  ");
	put16s(&b, s->io, 0x1000);
	put16s(&b, s->spram[0], 0x400);
	put16s(&b, s->spram[1], 0x400);
	chunk_end(&b, c);

	c = chunk_begin(&b, "SOC ");
	put32(&b, (uint32_t)s->bank);
	put32(&b, (uint32_t)s->line);
	put64(&b, s->frame);
	put16s(&b, s->port_in, 4);
	put16s(&b, s->port_out, 4);
	put16s(&b, s->spdma_src, 2);
	for (int i = 0; i < SCREEN_W * SCREEN_H; i++) put32(&b, s->fb[i]);
	chunk_end(&b, c);

	c = chunk_begin(&b, "SPU ");
	put32(&b, p->stop);
	put32(&b, p->frac);
	put64(&b, p->count);
	put32(&b, p->beat_base);
	put32(&b, p->beat_div);
	put32(&b, (uint32_t)p->irq_changed);
	put32(&b, p->ofrac);
	put64(&b, (uint64_t)p->accl);
	put64(&b, (uint64_t)p->accr);
	put32(&b, (uint32_t)p->nacc);
	put64(&b, d2u(p->comp_env));
	put64(&b, d2u(p->comp_gain));
	put32(&b, (uint32_t)p->comp_sign);
	for (int i = 0; i < 32; i++) {
		spu_ch_t *h = &p->ch[i];
		put32(&b, (uint32_t)h->playing);
		put32(&b, h->pos);
		put32(&b, (uint32_t)h->sub);
		put32(&b, h->acc);
		put32(&b, (uint32_t)h->pred);
		put32(&b, (uint32_t)h->idx);
		put32(&b, (uint32_t)h->env_off);
		put32(&b, (uint32_t)h->rep);
		put32(&b, h->pb_phase);
	}
	chunk_end(&b, c);

	if (s->sbus.attached) {
		sbus_dev_t *d = &s->sbus;
		c = chunk_begin(&b, "SBUS");
		sb_put(&b, d->mem, SBUS_MEM);
		put32(&b, (uint32_t)d->written);
		put16(&b, d->latch);
		put8(&b, d->scl); put8(&b, d->sda); put8(&b, d->state); put8(&b, d->nbit);
		put8(&b, d->shift); put8(&b, d->rw); put8(&b, d->mack); put8(&b, d->sda_out);
		put16(&b, d->ptr);
		chunk_end(&b, c);
	}

	c = chunk_begin(&b, "END ");
	chunk_end(&b, c);

	if (b.err) { free(b.p); if (s->log) fprintf(s->log, "savestate: out of memory\n"); return -1; }
	f = fopen(path, "wb");
	ok = f && fwrite(b.p, 1, b.n, f) == b.n;
	if (f && fclose(f)) ok = 0;
	free(b.p);
	if (!ok) { if (s->log) fprintf(s->log, "savestate: cannot write %s\n", path); return -1; }
	return 0;
}

static int load_chunk(soc_t *s, const char *tag, rbuf_t *r)
{
	cpu_t *k = &s->cpu;
	spu_t *p = &s->spu;
	if (!memcmp(tag, "CPU ", 4)) {
		get16s(r, k->r, 16);
		k->fr = get16(r);
		get16s(r, k->shadow, 5);
		k->depth = (int)get32(r);
		get16s(r, k->frame_info, 32);
		k->in_fiq = (int)get32(r);
		k->cycles = get64(r);
		k->halted = (int)get32(r);
		k->irq_lines = get16(r);
		k->fiq_line = (int)get32(r);
		k->last_pc = get32(r);
		k->unknown_ops = get32(r);
		get16s(r, k->sb_ctx, 3);
	} else if (!memcmp(tag, "CPUP", 4)) {
		get16s(r, k->pipe.wr, 2);
		k->pipe.memw = get8(r); k->pipe.brnt = get8(r); k->pipe.flagw = get8(r);
		k->pipe.mac = get8(r); k->pipe.bank = get8(r); k->pipe.nointr = get8(r);
	} else if (!memcmp(tag, "MEM ", 4)) {
		get16s(r, s->ram, 0x7000);
	} else if (!memcmp(tag, "IO  ", 4)) {
		get16s(r, s->io, 0x1000);
		get16s(r, s->spram[0], 0x400);
		get16s(r, s->spram[1], 0x400);
	} else if (!memcmp(tag, "SOC ", 4)) {
		s->bank = (int)get32(r);
		cpu_code_changed(&s->cpu);
		s->line = (int)get32(r);
		s->frame = get64(r);
		get16s(r, s->port_in, 4);
		get16s(r, s->port_out, 4);
		get16s(r, s->spdma_src, 2);
		for (int i = 0; i < SCREEN_W * SCREEN_H; i++) s->fb[i] = get32(r);
	} else if (!memcmp(tag, "SPU ", 4)) {
		p->stop = get32(r);
		p->frac = get32(r);
		p->count = get64(r);
		p->beat_base = get32(r);
		p->beat_div = get32(r);
		p->irq_changed = (int)get32(r);
		p->ofrac = get32(r);
		p->accl = (int64_t)get64(r);
		p->accr = (int64_t)get64(r);
		p->nacc = (int)get32(r);
		p->comp_env = u2d(get64(r));
		p->comp_gain = u2d(get64(r));
		p->comp_sign = (int)get32(r);
		for (int i = 0; i < 32; i++) {
			spu_ch_t *h = &p->ch[i];
			h->playing = (int)get32(r);
			h->pos = get32(r);
			h->sub = (int)get32(r);
			h->acc = get32(r);
			h->pred = (int)get32(r);
			h->idx = (int)get32(r);
			h->env_off = (int)get32(r);
			h->rep = (int)get32(r);
			h->pb_phase = get32(r);
		}
	} else if (!memcmp(tag, "SBUS", 4)) {
		sbus_dev_t *d = &s->sbus;
		for (int i = 0; i < SBUS_MEM; i++) d->mem[i] = get8(r);
		d->written = (int)get32(r);
		d->latch = get16(r);
		d->scl = get8(r); d->sda = get8(r); d->state = get8(r); d->nbit = get8(r);
		d->shift = get8(r); d->rw = get8(r); d->mack = get8(r); d->sda_out = get8(r);
		d->ptr = get16(r);
		d->attached = 1;
	} else {
		return 0;               /* unknown: skipped */
	}
	return 1;
}

int soc_load_state(soc_t *s, const char *path)
{
	FILE *f = fopen(path, "rb");
	long len;
	uint8_t *buf;
	rbuf_t r;
	uint32_t ver, words, hash;
	int seen_end = 0, had_sbus = 0;

	if (!f) { if (s->log) fprintf(s->log, "loadstate: cannot open %s\n", path); return -1; }
	fseek(f, 0, SEEK_END);
	len = ftell(f);
	fseek(f, 0, SEEK_SET);
	buf = len > 0 ? malloc((size_t)len) : NULL;
	if (!buf || fread(buf, 1, (size_t)len, f) != (size_t)len) {
		fclose(f); free(buf);
		if (s->log) fprintf(s->log, "loadstate: cannot read %s\n", path);
		return -1;
	}
	fclose(f);
	r = (rbuf_t){ buf, (size_t)len, 0, 0 };
	if (len < 20 || memcmp(buf, "MYACSTAT", 8)) {
		free(buf);
		if (s->log) fprintf(s->log, "loadstate: %s is not a savestate\n", path);
		return -1;
	}
	r.pos = 8;
	ver = get32(&r);
	words = get32(&r);
	hash = get32(&r);
	if (ver != STATE_VERSION) {
		free(buf);
		if (s->log) fprintf(s->log, "loadstate: %s has version %u, this build reads %u\n", path, ver, STATE_VERSION);
		return -1;
	}
	if (words != s->rom_words || hash != rom_hash(s)) {
		free(buf);
		if (s->log) fprintf(s->log, "loadstate: %s was saved with a different ROM\n", path);
		return -1;
	}
	while (!r.err && r.pos + 8 <= r.n) {
		char tag[4];
		uint32_t clen;
		rbuf_t c;
		memcpy(tag, r.p + r.pos, 4);
		r.pos += 4;
		clen = get32(&r);
		if (clen > r.n - r.pos) { r.err = 1; break; }
		c = (rbuf_t){ r.p + r.pos, clen, 0, 0 };
		r.pos += clen;
		if (!memcmp(tag, "END ", 4)) { seen_end = 1; break; }
		if (!memcmp(tag, "SBUS", 4)) had_sbus = 1;
		if (load_chunk(s, tag, &c) && (c.err || c.pos != c.n)) {
			if (s->log) fprintf(s->log, "loadstate: chunk %.4s has the wrong size\n", tag);
			r.err = 1;
		}
	}
	free(buf);
	if (r.err || !seen_end) {
		if (s->log) fprintf(s->log, "loadstate: %s is damaged (machine state is now undefined)\n", path);
		return -1;
	}
	/* a state saved without the device: keep a device the user attached
	   now, but with its bus idle */
	if (!had_sbus && s->sbus.attached) {
		sbus_reset(s);                  /* bus idle, image kept */
		s->sbus.latch = s->io[0x868];   /* port B data latch */
	}
	s->cpu.halted = 0;
	return 0;
}

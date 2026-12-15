/*
 * ppu.c - picture processing unit renderer.  CC0 1.0.
 *
 * Implements the TEXT (tile) layers and sprites as described in
 * docs/ppu.md (GeneralPlus PPU documentation, restated in our own
 * words).  Whole-frame renderer, run at the start of vertical blank.
 */
#include <string.h>
#include <stdlib.h>
#include "soc.h"
#include "png.h"

#define IO(a) (s->io[(a) - 0x7000])

enum {
	R_TX3_BASE = 0x7000, R_TX1_BASE = 0x7010, R_TX2_BASE = 0x7016,
	R_SEG_TX1 = 0x7020, R_SEG_TX2 = 0x7021, R_SEG_SP = 0x7022, R_SEG_TX3 = 0x7023,
	R_SEG_TX1H = 0x702B, R_SEG_TX2H = 0x702C, R_SEG_SPH = 0x702D, R_SEG_TX3H = 0x702E,
	R_FADE = 0x7030, R_SP_CTRL = 0x7042, R_PPU_EN = 0x707F,
	R_NPTRH_TX1 = 0x70B4, R_APTRH_TX1 = 0x70B5,
	R_NPTRH_TX2 = 0x70B6, R_APTRH_TX2 = 0x70B7,
	R_NPTRH_TX3 = 0x70B8, R_APTRH_TX3 = 0x70B9,
	R_PALETTE = 0x7300,
};

/* fetch 'bpp' bits starting at bit offset 'bit' of the pixel stream
   beginning at word address 'base' */
static unsigned fetch_bits(soc_t *s, uint32_t base, uint32_t bit, int bpp)
{
	unsigned v = 0;
	for (int i = 0; i < bpp; i++, bit++) {
		unsigned b;
		if (s->pix_order == 0) {
			/* byte stream: low byte of each word first, MSB-first in byte */
			uint32_t k = bit >> 3;
			uint16_t w = soc_ppu_read(s, base + (k >> 1));
			unsigned byte = (k & 1) ? (w >> 8) : (w & 0xff);
			b = (byte >> (7 - (bit & 7))) & 1;
		} else {
			uint16_t w = soc_ppu_read(s, base + (bit >> 4));
			b = (w >> (15 - (bit & 15))) & 1;
		}
		v = (v << 1) | b;
	}
	return v;
}

static int bpp_of(int color) { return 2 + 2 * color; }

/* palette index from pixel value */
static unsigned pal_index(unsigned pix, int bpp, int pal)
{
	switch (bpp) {
	case 2: case 4: return ((unsigned)pal << 4) | pix;
	case 6: return ((unsigned)(pal >> 2) << 6) | pix;
	default: return pix;
	}
}

/* 32-bit colour or -1 for transparent */
static int32_t lookup(soc_t *s, unsigned idx)
{
	uint16_t c = IO(R_PALETTE + (idx & 0xff));
	if (c & 0x8000) return -1;
	unsigned r = (c >> 10) & 31, g = (c >> 5) & 31, b = c & 31;
	return (int32_t)(((r << 3 | r >> 2) << 16) | ((g << 3 | g >> 2) << 8) | (b << 3 | b >> 2));
}

/* decoded state of one TEXT layer */
typedef struct {
	uint16_t xpos, ypos, attr, ctrl;
	uint32_t nptr, aptr, seg, csize;
	int bpp, tw, th, W, H, cols, regm, wall, ch0blk;
} layer_t;

/* returns 0 if the layer is off or in a mode we do not draw */
static int layer_setup(soc_t *s, int layer, layer_t *L)
{
	static const uint16_t base_reg[3] = { R_TX1_BASE, R_TX2_BASE, R_TX3_BASE };
	static const uint16_t seg_reg[3]  = { R_SEG_TX1, R_SEG_TX2, R_SEG_TX3 };
	static const uint16_t segh_reg[3] = { R_SEG_TX1H, R_SEG_TX2H, R_SEG_TX3H };
	static const uint16_t nh_reg[3]   = { R_NPTRH_TX1, R_NPTRH_TX2, R_NPTRH_TX3 };
	static const uint16_t ah_reg[3]   = { R_APTRH_TX1, R_APTRH_TX2, R_APTRH_TX3 };
	static const int mw[4] = { 512, 512, 1024, 1024 }, mh[4] = { 256, 512, 512, 1024 };
	uint16_t b = base_reg[layer];
	/* Tx3 has two extra offset registers before attribute/control */
	int k = (layer == 2) ? 2 : 0;
	L->xpos = IO(b + 0); L->ypos = IO(b + 1);
	L->attr = IO(b + 2 + k); L->ctrl = IO(b + 3 + k);
	L->nptr = IO(b + 4 + k) | ((uint32_t)IO(nh_reg[layer]) << 16);
	L->aptr = IO(b + 5 + k) | ((uint32_t)IO(ah_reg[layer]) << 16);
	L->seg = IO(seg_reg[layer]) | ((uint32_t)IO(segh_reg[layer]) << 16);
	if (!(L->ctrl & 0x0008)) return 0;          /* TXN_EN */
	if (L->ctrl & 0x0001) return 0;             /* bitmap mode: not yet */
	L->bpp = bpp_of(L->attr & 3);
	L->tw = 8 << ((L->attr >> 4) & 3); L->th = 8 << ((L->attr >> 6) & 3);
	L->W = mw[(L->attr >> 14) & 3]; L->H = mh[(L->attr >> 14) & 3];
	L->cols = L->W / L->tw;
	L->csize = (uint32_t)L->tw * L->th * L->bpp / 16;
	L->regm = L->ctrl & 0x0002; L->wall = L->ctrl & 0x0004;
	L->ch0blk = IO(R_PPU_EN) & 0x0002;
	return 1;
}

/* colour of layer pixel (lx, ly) in map coordinates, or -1 if transparent */
static int32_t layer_pixel(soc_t *s, const layer_t *L, int lx, int ly)
{
	uint32_t t = L->wall ? 0 : (uint32_t)(ly / L->th) * L->cols + lx / L->tw;
	uint16_t num = soc_ppu_read(s, L->nptr + t);
	int flip, pal;
	if (num == 0 && L->ch0blk) return -1;
	if (L->regm) { flip = (L->attr >> 2) & 3; pal = (L->attr >> 8) & 15; }
	else {
		uint16_t aw = soc_ppu_read(s, L->aptr + t / 2);
		unsigned ab = (t & 1) ? (aw >> 8) : (aw & 0xff);
		pal = ab & 15; flip = (ab >> 4) & 3;
	}
	int px = lx % L->tw, py = ly % L->th;
	if (flip & 1) px = L->tw - 1 - px;
	if (flip & 2) py = L->th - 1 - py;
	unsigned pix = fetch_bits(s, L->seg + num * L->csize, (uint32_t)(py * L->tw + px) * L->bpp, L->bpp);
	return lookup(s, pal_index(pix, L->bpp, pal));
}

static void draw_text(soc_t *s, int layer, uint32_t *out)
{
	layer_t L;
	if (!layer_setup(s, layer, &L)) return;
	for (int sy = 0; sy < SCREEN_H; sy++) {
		int ly = (L.ypos + sy) % L.H;
		int rowx = L.xpos;
		if (L.ctrl & 0x0010) rowx += s->io[0x100 + sy] & 0x3ff;   /* per-line offset */
		for (int sx = 0; sx < SCREEN_W; sx++) {
			int32_t c = layer_pixel(s, &L, (rowx + sx) % L.W, ly);
			if (c >= 0) out[sy * SCREEN_W + sx] = (uint32_t)c;
		}
	}
}

/* ---------- asset harvest ---------- */

#define HARVEST_SET   (1u << 16)
#define HARVEST_MAX   20000         /* files per run */
#define PAL_STABLE_MIN 20           /* frames */

static uint64_t hv_set[HARVEST_SET];
static unsigned hv_files;

static uint64_t fnv(uint64_t h, uint32_t v)
{
	for (int i = 0; i < 4; i++) { h ^= (v >> (8 * i)) & 0xff; h *= 0x100000001b3ull; }
	return h;
}

static int hv_has(uint64_t key)
{
	if (!key) key = 1;
	for (uint32_t i = (uint32_t)(key ^ (key >> 32)) & (HARVEST_SET - 1);; i = (i + 1) & (HARVEST_SET - 1)) {
		if (hv_set[i] == key) return 1;
		if (!hv_set[i]) return 0;
	}
}

/* returns 1 the first time a key is seen */
static int hv_new(uint64_t key)
{
	if (!key) key = 1;
	for (uint32_t i = (uint32_t)(key ^ (key >> 32)) & (HARVEST_SET - 1);; i = (i + 1) & (HARVEST_SET - 1)) {
		if (hv_set[i] == key) return 0;
		if (!hv_set[i]) { hv_set[i] = key; return 1; }
	}
}

static int hv_ready(soc_t *s)
{
	return s->harvest_dir && hv_files < HARVEST_MAX;
}

static uint16_t banks_used(int bpp, int pal);
static int banks_stable(uint16_t mask);
static uint64_t banks_key(uint16_t mask);

static uint32_t argb(int32_t c) { return c < 0 ? 0 : 0xff000000u | (uint32_t)c; }

static void harvest_sprite(soc_t *s, uint32_t base, int w, int h, int bpp, int pal)
{
	uint16_t m = banks_used(bpp, pal);
	if (!hv_ready(s) || !banks_stable(m)) return;
	uint64_t key = fnv(fnv(fnv(0xcbf29ce484222325ull, base), (uint32_t)(w | h << 8 | bpp << 16 | pal << 20)),
	                   (uint32_t)s->bank << 28 | 1);
	if (!hv_new(key)) return;
	uint32_t *img = malloc(sizeof(uint32_t) * w * h);
	for (int y = 0; y < h; y++)
		for (int x = 0; x < w; x++) {
			unsigned pix = fetch_bits(s, base, (uint32_t)(y * w + x) * bpp, bpp);
			img[y * w + x] = argb(lookup(s, pal_index(pix, bpp, pal)));
		}
	char path[1024];
	snprintf(path, sizeof path, "%s/sprites/b%d_%06X_%dx%d_%dbpp_p%X.png", s->harvest_dir, s->bank,
		base, w, h, bpp, pal);
	if (!png_write_rgba(path, img, w, h)) {
		hv_files++;
		if (s->harvest_index)
			fprintf(s->harvest_index, "sprite,%s,%d,%llu,%06X,%d,%d,%d,%X\n", path, s->bank,
				(unsigned long long)s->frame, base, w, h, bpp, pal);
	}
	free(img);
}

static void harvest_layers(soc_t *s)
{
	if (!hv_ready(s)) return;
	for (int l = 0; l < 3; l++) {
		layer_t L;
		if (!layer_setup(s, l, &L)) continue;
		/* key: everything that decides the layer's look */
		uint64_t h = 0xcbf29ce484222325ull;
		h = fnv(h, L.attr | (uint32_t)L.ctrl << 16);
		h = fnv(h, L.seg); h = fnv(h, (uint32_t)s->bank);
		uint32_t ntiles = L.wall ? 1 : (uint32_t)L.cols * (L.H / L.th);
		uint16_t m = 0;
		for (uint32_t t = 0; t < ntiles; t++) h = fnv(h, soc_ppu_read(s, L.nptr + t));
		if (!L.regm) {
			for (uint32_t t = 0; t < (ntiles + 1) / 2; t++) {
				uint16_t aw = soc_ppu_read(s, L.aptr + t);
				h = fnv(h, aw);
				m |= banks_used(L.bpp, aw & 15) | banks_used(L.bpp, (aw >> 8) & 15);
			}
		} else m = banks_used(L.bpp, (L.attr >> 8) & 15);
		if (!banks_stable(m)) continue;
		h = fnv(h, (uint32_t)banks_key(m));
		if (!hv_new(h ^ 2)) continue;
		uint32_t *img = malloc(sizeof(uint32_t) * L.W * L.H);
		for (int y = 0; y < L.H; y++)
			for (int x = 0; x < L.W; x++) img[y * L.W + x] = argb(layer_pixel(s, &L, x, y));
		char path[1024];
		snprintf(path, sizeof path, "%s/layers/b%d_f%06llu_L%d_%016llX.png", s->harvest_dir, s->bank,
			(unsigned long long)s->frame, l + 1, (unsigned long long)h);
		if (!png_write_rgba(path, img, L.W, L.H)) {
			hv_files++;
			if (s->harvest_index)
				fprintf(s->harvest_index, "layer,%s,%d,%llu,TX%d,seg=%06X,attr=%04X,ctrl=%04X\n", path,
					s->bank, (unsigned long long)s->frame, l + 1, L.seg, L.attr, L.ctrl);
		}
		free(img);
	}
}

/* per 16-colour bank: hash and how many frames it has stayed unchanged */
static uint32_t bank_hash[16];
static int bank_stable[16];

static void track_palette(soc_t *s)
{
	uint64_t all = 0xcbf29ce484222325ull;
	for (int b = 0; b < 16; b++) {
		uint64_t h = 0xcbf29ce484222325ull;
		for (int i = 0; i < 16; i++) h = fnv(h, IO(R_PALETTE + b * 16 + i));
		uint32_t h32 = (uint32_t)(h ^ (h >> 32));
		if (h32 == bank_hash[b]) bank_stable[b]++;
		else { bank_hash[b] = h32; bank_stable[b] = 0; }
		all = fnv(all, h32);
	}
	s->pal_hash = (uint32_t)(all ^ (all >> 32));
}

/* palette banks (bit mask) that a graphic with this depth and palette uses */
static uint16_t banks_used(int bpp, int pal)
{
	switch (bpp) {
	case 2: case 4: return (uint16_t)(1u << pal);
	case 6: return (uint16_t)(0xfu << ((pal >> 2) * 4));
	default: return 0xffff;
	}
}

static int banks_stable(uint16_t mask)
{
	for (int b = 0; b < 16; b++)
		if ((mask >> b & 1) && bank_stable[b] < PAL_STABLE_MIN) return 0;
	return 1;
}

static uint64_t banks_key(uint16_t mask)
{
	uint64_t h = 0xcbf29ce484222325ull;
	for (int b = 0; b < 16; b++) if (mask >> b & 1) h = fnv(h, bank_hash[b]);
	return h;
}

/* ---------- meta-sprites ----------
   A meta-sprite frame is a block of 4-word sprite records (char, x, y,
   attr0) in the ROM's record table; the x/y in it are offsets from an
   anchor the code adds afterwards (docs/assets.md 1.4).  The library puts
   a frame into the RAM sprite buffer (the one the sprite DMA sends to
   sprite RAM) in one of two ways:

   - draw_sprite_pair (bank 0 0x0895A5) DMA-copies the block from ROM
     straight into the buffer, then adds x/y: seen in harvest_note_dma as
     a ROM-to-sprite-buffer DMA.
   - metasprite_load (bank 0 0x089FB5) DMA-copies the block from ROM into
     a RAM buffer of the game's own, once; sprite_put_clipped (bank 0
     0x089903) then copies it with the CPU (memcpy16) into the sprite
     buffer each frame, adding x/y.  The ROM-to-RAM DMA is remembered
     (meta_ram) and at each vblank sprite RAM is searched for a run of
     slots that holds that block moved by one common offset (meta_scan).

   Either way the group is one ROM record block, so each distinct block is
   a meta-sprite exactly as the game defines it; it is composed from the
   ROM records with their own offsets and named after the block. */

#define META_PENDING 1024
#define META_SETTLE 30                    /* consecutive frames on screen */
typedef struct { uint32_t src, len; int bank; uint64_t frame; uint64_t key; int run; uint32_t via; } meta_t;
static meta_t meta_q[META_PENDING];      /* candidate blocks being watched */
static int meta_n;

/* ROM record blocks DMA-copied into RAM outside the sprite buffers and the
   stack (metasprite_load), by RAM address; kept until overwritten or, when
   the table is full, dropped oldest first, those never seen on screen
   before those that were */
#define META_RAM 1024
typedef struct { uint32_t dst, src, len; int bank, hit; } meta_ram_t;
static meta_ram_t meta_ram[META_RAM];
static int meta_ram_n;

static int in_sprite_buffer(soc_t *s, uint32_t dst)
{
	for (int i = 0; i < 2; i++) {
		uint32_t b = s->spdma_src[i];
		if (b && dst >= b && dst < b + 0x400) return 1;
	}
	return 0;
}

/* a block was put into the sprite buffer this frame (via 0: by DMA from
   ROM; otherwise the RAM copy it came from) */
static void meta_seen(soc_t *s, uint32_t src, uint32_t len, uint32_t via)
{
	uint64_t key = fnv(fnv(fnv(0xcbf29ce484222325ull, src), len), (uint32_t)s->bank | 0x300);
	if (hv_has(key)) return;                      /* already written */
	for (int i = 0; i < meta_n; i++)
		if (meta_q[i].key == key && !meta_q[i].via == !via) {  /* each route its own run */
			if (meta_q[i].frame + 1 == s->frame) meta_q[i].run++;
			else if (meta_q[i].frame != s->frame) meta_q[i].run = 1;
			meta_q[i].frame = s->frame;
			return;
		}
	if (meta_n < META_PENDING)
		meta_q[meta_n++] = (meta_t){ src, len, s->bank, s->frame, key, 1, via };
}

static void meta_ram_note(soc_t *s, uint32_t src, uint32_t dst, uint32_t len)
{
	int k = 0;
	for (int i = 0; i < meta_ram_n; i++) {          /* drop what it overwrites */
		meta_ram_t *r = &meta_ram[i];
		if (r->dst < dst + len && dst < r->dst + r->len) continue;
		meta_ram[k++] = *r;
	}
	meta_ram_n = k;
	if (meta_ram_n == META_RAM) {
		int v = 0;
		while (v < meta_ram_n - 1 && meta_ram[v].hit) v++;
		memmove(meta_ram + v, meta_ram + v + 1, sizeof meta_ram[0] * (size_t)(--meta_ram_n - v));
	}
	meta_ram[meta_ram_n++] = (meta_ram_t){ dst, src, len, s->bank, 0 };
}

/* The test above allows 0x400 words after both sprite-DMA sources, so it
   also takes game RAM after the 0x100-word second half for the buffer
   (Tennis loads records to 0x17D1, inside 0x1400 + 0x400).  The RAM route
   uses the buffers' exact extent from the library's pointers (0x1FEA:
   0x400 words, 0x1FEB: 0x100 words; docs/memory-map.md). */
static int in_sprite_buffer_exact(soc_t *s, uint32_t dst, uint32_t len)
{
	uint32_t b0 = s->ram[0x1FEA], b1 = s->ram[0x1FEB];
	return (dst < b0 + 0x400 && dst + len > b0) || (dst < b1 + 0x100 && dst + len > b1);
}

void harvest_note_dma(soc_t *s, uint32_t src, uint32_t dst, uint32_t len)
{
	if (src < 0x8000 || len == 0 || (len & 3) || len > 256) return;
	if (in_sprite_buffer(s, dst)) meta_seen(s, src, len, 0);
	/* not above SP either: a local of the running routine, gone when it
	   returns */
	if (dst + len <= 0x7000 && dst <= s->cpu.r[0] && !in_sprite_buffer_exact(s, dst, len))
		meta_ram_note(s, src, dst, len);
}

/* ATTR0 bits a copy must keep: depth, size, flip, colour depth.  Palette
   (11:8), blend (14) and PB (15) are left out because the library's
   sprite_set_palette_range / sprite_set_blend_range change them in the
   buffer after the copy. */
#define META_A0_MASK 0x30FF

/* sprite_put_clipped clamps each record's x to -0x60..0x19F and y to
   -0x80..0x177 (bank 0 0x08995E-0x0899C4): a coordinate at a limit no
   longer tells the offset */
static int clamped_x(uint16_t x) { return x == 0xFFA0 || x == 0x019F; }
static int clamped_y(uint16_t y) { return y == 0xFF80 || y == 0x0177; }

/* does sprite RAM hold the n records of ROM block src, in order from slot
   i, all moved by one (dx, dy)? */
static int meta_match(soc_t *s, const uint16_t *sp, uint32_t src, int n)
{
	int any = 0, hx = 0, hy = 0;
	uint16_t dx = 0, dy = 0;
	for (int k = 0; k < n; k++) {
		uint16_t num = soc_ppu_read(s, src + k * 4);
		if (sp[k * 4] != num) return 0;
		if (!num) continue;
		if ((sp[k * 4 + 3] ^ soc_ppu_read(s, src + k * 4 + 3)) & META_A0_MASK) return 0;
		any = 1;
		uint16_t ox = (uint16_t)(sp[k * 4 + 1] - soc_ppu_read(s, src + k * 4 + 1));
		uint16_t oy = (uint16_t)(sp[k * 4 + 2] - soc_ppu_read(s, src + k * 4 + 2));
		if (!clamped_x(sp[k * 4 + 1])) {
			if (hx && ox != dx) return 0;
			dx = ox; hx = 1;
		}
		if (!clamped_y(sp[k * 4 + 2])) {
			if (hy && oy != dy) return 0;
			dy = oy; hy = 1;
		}
	}
	return any;
}

/* at vblank, before meta_flush: which remembered RAM copies are on screen */
static void meta_scan(soc_t *s)
{
	uint16_t ctl = IO(R_SP_CTRL);
	if (!(ctl & 1)) return;
	int nsp = (ctl >> 8) ? (ctl >> 8) * 4 : 256;
	if (nsp > 256) nsp = 256;
	for (int e = 0; e < meta_ram_n; e++) {
		meta_ram_t *r = &meta_ram[e];
		int n = (int)r->len / 4, ok = 1;
		if (r->bank != s->bank || n > nsp) continue;
		/* the game's copy must still hold the block's characters and
		   attributes (it may have moved or recoloured it) */
		for (int k = 0; k < n && ok; k++) {
			const uint16_t *w = &s->ram[r->dst + k * 4];
			if (w[0] != soc_ppu_read(s, r->src + k * 4) ||
			    (w[0] && ((w[3] ^ soc_ppu_read(s, r->src + k * 4 + 3)) & META_A0_MASK))) ok = 0;
		}
		if (!ok) continue;
		for (int i = 0; i + n <= nsp; i++)
			if (s->spram[0][i * 4] == s->ram[r->dst] && meta_match(s, &s->spram[0][i * 4], r->src, n)) {
				meta_seen(s, r->src, r->len, r->dst);
				r->hit = 1;
				break;
			}
	}
}

/* try to write one queued meta-sprite; returns 1 if done (written or dropped) */
static int meta_emit(soc_t *s, const meta_t *m)
{
	uint16_t ctl = IO(R_SP_CTRL);
	uint32_t seg = IO(R_SEG_SP) | ((uint32_t)IO(R_SEG_SPH) << 16);
	int n = (int)m->len / 4;
	int x0 = 1 << 30, y0 = 1 << 30, x1 = -(1 << 30), y1 = -(1 << 30);
	uint16_t mask = 0;
	if (m->bank != s->bank) return 1;
	for (int i = 0; i < n; i++) {
		uint16_t num = soc_ppu_read(s, m->src + i * 4), a0 = soc_ppu_read(s, m->src + i * 4 + 3);
		if (!num) continue;
		int w = 8 << ((a0 >> 4) & 3), h = 8 << ((a0 >> 6) & 3);
		int x = (int16_t)soc_ppu_read(s, m->src + i * 4 + 1), y = (int16_t)soc_ppu_read(s, m->src + i * 4 + 2);
		int l = (ctl & 2) ? x : x - w / 2, t = (ctl & 2) ? y : -y - h / 2;
		if (l < x0) x0 = l;
		if (t < y0) y0 = t;
		if (l + w > x1) x1 = l + w;
		if (t + h > y1) y1 = t + h;
		mask |= banks_used(bpp_of(a0 & 3), (a0 >> 8) & 15);
	}
	if (x1 <= x0 || x1 - x0 > 1024 || y1 - y0 > 1024) return 1;
	if (!banks_stable(mask)) return 0;
	int W = x1 - x0, H = y1 - y0;
	uint32_t *img = calloc((size_t)W * H, sizeof(uint32_t));
	for (int d = 0; d < 4; d++)
		for (int i = 0; i < n; i++) {
			uint16_t num = soc_ppu_read(s, m->src + i * 4), a0 = soc_ppu_read(s, m->src + i * 4 + 3);
			if (!num || ((a0 >> 12) & 3) != d) continue;
			int bpp = bpp_of(a0 & 3), pal = (a0 >> 8) & 15, flip = (a0 >> 2) & 3;
			int w = 8 << ((a0 >> 4) & 3), h = 8 << ((a0 >> 6) & 3);
			int x = (int16_t)soc_ppu_read(s, m->src + i * 4 + 1), y = (int16_t)soc_ppu_read(s, m->src + i * 4 + 2);
			int l = ((ctl & 2) ? x : x - w / 2) - x0, t = ((ctl & 2) ? y : -y - h / 2) - y0;
			uint32_t base = seg + (uint32_t)num * ((uint32_t)w * h * bpp / 16);
			for (int py = 0; py < h; py++)
				for (int px = 0; px < w; px++) {
					int tx = (flip & 1) ? w - 1 - px : px, ty = (flip & 2) ? h - 1 - py : py;
					unsigned pix = fetch_bits(s, base, (uint32_t)(ty * w + tx) * bpp, bpp);
					int32_t c = lookup(s, pal_index(pix, bpp, pal));
					if (c >= 0) img[(t + py) * W + l + px] = argb(c);
				}
		}
	char path[1024];
	snprintf(path, sizeof path, "%s/metasprites/b%d_%06X_n%d.png", s->harvest_dir, m->bank, m->src, n);
	if (!png_write_rgba(path, img, W, H)) {
		hv_files++;
		if (s->harvest_index) {
			fprintf(s->harvest_index, "metasprite,%s,%d,%llu,src=%06X,sprites=%d,origin=%d:%d,mode=%s",
				path, m->bank, (unsigned long long)m->frame, m->src, n, -x0, -y0,
				(ctl & 2) ? "topleft" : "centre");
			/* blocks found through a RAM copy name it; DMA'd ones keep the old line */
			if (m->via) fprintf(s->harvest_index, ",via=ram:%04X", m->via);
			fputc('\n', s->harvest_index);
		}
	}
	free(img);
	return 1;
}

/* at vblank: compose blocks the game has copied on each of the last
   META_SETTLE frames (so they are on screen with their own palette), once
   the palette banks they use are stable */
static void meta_flush(soc_t *s)
{
	int k = 0;
	for (int i = 0; i < meta_n; i++) {
		meta_t *m = &meta_q[i];
		if (m->frame + 2 < s->frame) continue;            /* no longer drawn */
		if (hv_has(m->key)) continue;                     /* the other route wrote it */
		if (m->frame + 1 >= s->frame && m->run >= META_SETTLE && hv_files < HARVEST_MAX &&
		    meta_emit(s, m)) { hv_new(m->key); continue; }
		meta_q[k++] = *m;
	}
	meta_n = k;
}

static void draw_sprites(soc_t *s, int depth, uint32_t *out)
{
	uint16_t ctl = IO(R_SP_CTRL);
	uint32_t seg = IO(R_SEG_SP) | ((uint32_t)IO(R_SEG_SPH) << 16);
	if (!(ctl & 1)) return;
	int n = (ctl >> 8) ? (ctl >> 8) * 4 : 256;
	if (n > 256) n = 256;

	for (int i = 0; i < n; i++) {
		const uint16_t *sp = &s->spram[0][i * 4];
		uint16_t num = sp[0], a0 = sp[3];
		if (!num) continue;
		if (((a0 >> 12) & 3) != depth) continue;
		int bpp = bpp_of(a0 & 3);
		int w = 8 << ((a0 >> 4) & 3), h = 8 << ((a0 >> 6) & 3);
		int flip = (a0 >> 2) & 3, pal = (a0 >> 8) & 15;
		int x = sp[1] & 0x3ff, y = sp[2] & 0x3ff;
		if (x & 0x200) x -= 0x400;
		if (y & 0x200) y -= 0x400;
		int left, top;
		if (ctl & 2) { left = x; top = y; }
		else { left = SCREEN_W / 2 + x - w / 2; top = SCREEN_H / 2 + 8 - y - h / 2; }
		uint32_t base = seg + (uint32_t)num * ((uint32_t)w * h * bpp / 16);
		if (s->harvest_dir) harvest_sprite(s, base, w, h, bpp, pal);
		for (int py = 0; py < h; py++) {
			int sy = top + py;
			if (sy < 0 || sy >= SCREEN_H) continue;
			int ty = (flip & 2) ? h - 1 - py : py;
			for (int px = 0; px < w; px++) {
				int sx = left + px;
				if (sx < 0 || sx >= SCREEN_W) continue;
				int tx = (flip & 1) ? w - 1 - px : px;
				unsigned pix = fetch_bits(s, base, (uint32_t)(ty * w + tx) * bpp, bpp);
				int32_t c = lookup(s, pal_index(pix, bpp, pal));
				if (c >= 0) out[sy * SCREEN_W + sx] = (uint32_t)c;
			}
		}
	}
}

void ppu_render(soc_t *s)
{
	uint32_t *fb = s->fb;
	memset(fb, 0, sizeof(s->fb));
	track_palette(s);
	if (s->harvest_dir) { harvest_layers(s); meta_scan(s); meta_flush(s); }

	for (int d = 0; d < 4; d++) {
		for (int l = 0; l < 3; l++) {
			int bidx = (l == 2) ? R_TX3_BASE : (l == 0 ? R_TX1_BASE : R_TX2_BASE);
			int k = (l == 2) ? 2 : 0;
			if (((IO(bidx + 2 + k) >> 12) & 3) == d) draw_text(s, l, fb);
		}
		draw_sprites(s, d, fb);
	}

	unsigned fade = IO(R_FADE) & 0xff;
	if (fade) {
		for (int i = 0; i < SCREEN_W * SCREEN_H; i++) {
			uint32_t c = fb[i];
			int r = (int)((c >> 16) & 255) - (int)fade, g = (int)((c >> 8) & 255) - (int)fade,
			    b = (int)(c & 255) - (int)fade;
			fb[i] = ((r < 0 ? 0 : r) << 16) | ((g < 0 ? 0 : g) << 8) | (b < 0 ? 0 : b);
		}
	}
}

/* debugging: print sprite i's pixel values (hex digits, '.' = transparent) */
void ppu_debug_sprite(soc_t *s, int i, FILE *o)
{
	const uint16_t *sp = &s->spram[0][i * 4];
	uint16_t num = sp[0], a0 = sp[3];
	uint32_t seg = IO(R_SEG_SP) | ((uint32_t)IO(R_SEG_SPH) << 16);
	int bpp = bpp_of(a0 & 3);
	int w = 8 << ((a0 >> 4) & 3), h = 8 << ((a0 >> 6) & 3), pal = (a0 >> 8) & 15;
	uint32_t base = seg + (uint32_t)num * ((uint32_t)w * h * bpp / 16);
	fprintf(o, "sprite %d: seg %06X char base %06X\n", i, seg, base);
	for (int y = 0; y < h; y++) {
		for (int x = 0; x < w; x++) {
			unsigned pix = fetch_bits(s, base, (uint32_t)(y * w + x) * bpp, bpp);
			fputc(lookup(s, pal_index(pix, bpp, pal)) < 0 ? '.' : "0123456789ABCDEF"[pix & 15], o);
		}
		fputc('\n', o);
	}
}

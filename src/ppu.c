/*
 * ppu.c - picture processing unit renderer.  CC0 1.0.
 *
 * Implements the TEXT (tile) layers and sprites as described in
 * docs/ppu.md (GeneralPlus PPU documentation, restated in our own
 * words).  Whole-frame renderer, run at the start of vertical blank.
 */
#include <string.h>
#include "soc.h"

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

static void draw_text(soc_t *s, int layer, uint32_t *out)
{
	static const uint16_t base_reg[3] = { R_TX1_BASE, R_TX2_BASE, R_TX3_BASE };
	static const uint16_t seg_reg[3]  = { R_SEG_TX1, R_SEG_TX2, R_SEG_TX3 };
	static const uint16_t segh_reg[3] = { R_SEG_TX1H, R_SEG_TX2H, R_SEG_TX3H };
	static const uint16_t nh_reg[3]   = { R_NPTRH_TX1, R_NPTRH_TX2, R_NPTRH_TX3 };
	static const uint16_t ah_reg[3]   = { R_APTRH_TX1, R_APTRH_TX2, R_APTRH_TX3 };
	uint16_t b = base_reg[layer];
	/* Tx3 has two extra offset registers before attribute/control */
	int k = (layer == 2) ? 2 : 0;
	uint16_t xpos = IO(b + 0), ypos = IO(b + 1);
	uint16_t attr = IO(b + 2 + k), ctrl = IO(b + 3 + k);
	uint32_t nptr = IO(b + 4 + k) | ((uint32_t)IO(nh_reg[layer]) << 16);
	uint32_t aptr = IO(b + 5 + k) | ((uint32_t)IO(ah_reg[layer]) << 16);
	uint32_t seg = IO(seg_reg[layer]) | ((uint32_t)IO(segh_reg[layer]) << 16);

	if (!(ctrl & 0x0008)) return;          /* TXN_EN */
	if (ctrl & 0x0001) return;             /* bitmap mode: not yet */

	int bpp = bpp_of(attr & 3);
	int tw = 8 << ((attr >> 4) & 3), th = 8 << ((attr >> 6) & 3);
	static const int mw[4] = { 512, 512, 1024, 1024 }, mh[4] = { 256, 512, 512, 1024 };
	int W = mw[(attr >> 14) & 3], H = mh[(attr >> 14) & 3];
	int cols = W / tw;
	uint32_t csize = (uint32_t)tw * th * bpp / 16;
	int regm = ctrl & 0x0002, wall = ctrl & 0x0004;
	int ch0blk = IO(R_PPU_EN) & 0x0002;

	for (int sy = 0; sy < SCREEN_H; sy++) {
		int ly = (ypos + sy) % H;
		int rowx = xpos;
		if (ctrl & 0x0010) rowx += s->io[0x100 + sy] & 0x3ff;   /* per-line offset */
		for (int sx = 0; sx < SCREEN_W; sx++) {
			int lx = (rowx + sx) % W;
			uint32_t t = wall ? 0 : (uint32_t)(ly / th) * cols + lx / tw;
			uint16_t num = soc_ppu_read(s, nptr + t);
			if (num == 0 && ch0blk) continue;
			int flip, pal;
			if (regm) { flip = (attr >> 2) & 3; pal = (attr >> 8) & 15; }
			else {
				uint16_t aw = soc_ppu_read(s, aptr + t / 2);
				unsigned ab = (t & 1) ? (aw >> 8) : (aw & 0xff);
				pal = ab & 15; flip = (ab >> 4) & 3;
			}
			int px = lx % tw, py = ly % th;
			if (flip & 1) px = tw - 1 - px;
			if (flip & 2) py = th - 1 - py;
			unsigned pix = fetch_bits(s, seg + num * csize, (uint32_t)(py * tw + px) * bpp, bpp);
			int32_t c = lookup(s, pal_index(pix, bpp, pal));
			if (c >= 0) out[sy * SCREEN_W + sx] = (uint32_t)c;
		}
	}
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

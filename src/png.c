/*
 * png.c - minimal dependency-free PNG writer (stored deflate blocks).
 * CC0 1.0.
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "png.h"

static uint32_t crc_table[256];
static void crc_init(void)
{
	static int done;
	if (done) return;
	for (uint32_t n = 0; n < 256; n++) {
		uint32_t c = n;
		for (int k = 0; k < 8; k++) c = (c & 1) ? 0xedb88320u ^ (c >> 1) : c >> 1;
		crc_table[n] = c;
	}
	done = 1;
}
static uint32_t crc(uint32_t c, const uint8_t *b, size_t n)
{
	c ^= 0xffffffffu;
	while (n--) c = crc_table[(c ^ *b++) & 0xff] ^ (c >> 8);
	return c ^ 0xffffffffu;
}
static void be32(uint8_t *p, uint32_t v) { p[0] = v >> 24; p[1] = v >> 16; p[2] = v >> 8; p[3] = v; }

static void chunk(FILE *f, const char *type, const uint8_t *data, uint32_t len)
{
	uint8_t hdr[8];
	be32(hdr, len);
	memcpy(hdr + 4, type, 4);
	fwrite(hdr, 1, 8, f);
	if (len) fwrite(data, 1, len, f);
	uint32_t c = crc(0, (const uint8_t *)type, 4);
	c = crc(c, data, len);
	be32(hdr, c);
	fwrite(hdr, 1, 4, f);
}

static int png_write(const char *path, const uint32_t *px, int w, int h, int alpha)
{
	int ch = alpha ? 4 : 3;
	FILE *f = fopen(path, "wb");
	if (!f) return -1;
	crc_init();
	static const uint8_t sig[8] = { 137, 'P', 'N', 'G', 13, 10, 26, 10 };
	fwrite(sig, 1, 8, f);
	uint8_t ihdr[13];
	be32(ihdr, w); be32(ihdr + 4, h);
	ihdr[8] = 8; ihdr[9] = alpha ? 6 : 2; ihdr[10] = 0; ihdr[11] = 0; ihdr[12] = 0;
	chunk(f, "IHDR", ihdr, 13);

	size_t raw_len = (size_t)h * (1 + ch * (size_t)w);
	uint8_t *raw = malloc(raw_len);
	size_t o = 0;
	for (int y = 0; y < h; y++) {
		raw[o++] = 0;
		for (int x = 0; x < w; x++) {
			uint32_t c = px[y * w + x];
			raw[o++] = c >> 16; raw[o++] = c >> 8; raw[o++] = c;
			if (alpha) raw[o++] = c >> 24;
		}
	}
	/* zlib stream with stored blocks */
	size_t nblk = (raw_len + 65534) / 65535;
	size_t z_len = 2 + raw_len + nblk * 5 + 4;
	uint8_t *z = malloc(z_len);
	size_t zo = 0;
	z[zo++] = 0x78; z[zo++] = 0x01;
	uint32_t a = 1, b = 0;
	for (size_t i = 0; i < raw_len; i++) { a = (a + raw[i]) % 65521; b = (b + a) % 65521; }
	for (size_t p = 0; p < raw_len; p += 65535) {
		size_t n = raw_len - p > 65535 ? 65535 : raw_len - p;
		z[zo++] = (p + n == raw_len) ? 1 : 0;
		z[zo++] = n & 0xff; z[zo++] = n >> 8;
		z[zo++] = ~n & 0xff; z[zo++] = (~n >> 8) & 0xff;
		memcpy(z + zo, raw + p, n); zo += n;
	}
	be32(z + zo, (b << 16) | a); zo += 4;
	chunk(f, "IDAT", z, (uint32_t)zo);
	chunk(f, "IEND", NULL, 0);
	free(raw); free(z);
	fclose(f);
	return 0;
}

int png_write_rgb(const char *path, const uint32_t *px, int w, int h)
{
	return png_write(path, px, w, h, 0);
}

int png_write_rgba(const char *path, const uint32_t *px, int w, int h)
{
	return png_write(path, px, w, h, 1);
}

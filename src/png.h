/* png.h - minimal PNG writer.  CC0 1.0. */
#ifndef PNG_H
#define PNG_H
#include <stdint.h>
/* write w*h pixels of 0x00RRGGBB as an RGB PNG; returns 0 on success */
int png_write_rgb(const char *path, const uint32_t *px, int w, int h);
/* same for 0xAARRGGBB pixels, with an alpha channel */
int png_write_rgba(const char *path, const uint32_t *px, int w, int h);
#endif

/*
 * soc.h - GPL16250-family system-on-chip model for the My Arcade Go
 * Gamer Portable.  CC0 1.0.
 *
 * Memory map as seen by the CPU (22-bit word addresses), worked out
 * from the ROM (see docs/memory-map.md):
 *
 *   000000-006FFF  internal SRAM
 *   007000-007FFF  peripheral registers (PPU 70xx-77xx, system 78xx,
 *                  DMA 7Axx, SPU 7Bxx...)
 *   008000-01FFFF  boot window: ROM words 008000-01FFFF of the current
 *                  bank (holds the vector table at 00FFF5 and the
 *                  start-up code)
 *   020000-3FFFFF  chip-select 0: ROM word (addr - 0x20000) of the
 *                  current 16 MiB bank
 *
 * The 128 MiB flash holds eight 16 MiB program images; port D selects
 * which one the CPU sees.
 */
#ifndef SOC_H
#define SOC_H

#include <stdint.h>
#include <stdio.h>
#include "cpu.h"

#define SCREEN_W 320
#define SCREEN_H 240

#define BANK_WORDS (0x800000u)   /* 16 MiB = 8M words per bank */

/* hidden SPU state (registers themselves are in soc_t.io) */
typedef struct spu_ch {
	int playing;
	uint32_t pos;           /* next wave word to fetch              */
	int sub;                /* byte / nibble within that word       */
	uint32_t acc;           /* phase accumulator, 19 bits           */
	int pred, idx;          /* ADPCM predictor and step index       */
	int env_off;            /* word offset into the envelope table  */
	int rep;                /* envelope repeats left, -1 = not set  */
	uint32_t pb_phase;
} spu_ch_t;

typedef struct spu {
	spu_ch_t ch[32];
	uint32_t stop;          /* stop status, 1 = stopped             */
	uint32_t frac;          /* time accumulator                     */
	uint64_t count;         /* SPU frames since reset               */
	uint32_t beat_base, beat_div;
	int irq_changed;
	/* output */
	uint32_t ofrac;
	int64_t accl, accr;
	int nacc;
	/* compressor (spu.c compress_frame) */
	double comp_env;        /* detector: peak level or mean square    */
	double comp_gain;       /* gain applied to the mix (1 = none)     */
	int comp_sign;          /* sign of the last L/R output, for ZC    */
	uint32_t comp_key;      /* not saved: 0x7B8E/0x7B9A of the cache  */
	double comp_katt, comp_krel;
	FILE *wav;
	uint32_t wav_frames;
} spu_t;

/* serial device on port B bits 5 (SCL) and 6 (SDA): see src/eeprom.c
   and docs/hardware.md "Serial bus" */
#define SBUS_MEM 1024
typedef struct sbus_dev {
	int attached;           /* 0 = not modelled (pins as before)    */
	uint8_t mem[SBUS_MEM];
	int written;            /* a write transfer stored bytes        */
	int trace;              /* log every byte (MYAC_SBUS_TRACE)     */
	uint16_t latch;         /* port B output latch (data/buffer)    */
	uint8_t scl, sda;       /* last bus levels                      */
	uint8_t state, nbit, shift, rw, mack;
	uint8_t sda_out;        /* device side: 1 = released, 0 = low  */
	uint16_t ptr;           /* byte pointer, 0 after each START     */
} sbus_dev_t;

typedef struct soc {
	cpu_t cpu;

	uint16_t *rom;          /* whole flash, host order           */
	uint32_t rom_words;
	uint32_t rom_mask;       /* rom_words - 1 for a power-of-two size, else all ones */
	int bank;

	uint16_t ram[0x7000];
	uint16_t io[0x1000];    /* 0x7000-0x7FFF raw register file   */
	uint16_t spram[2][0x400]; /* sprite RAM, two halves (0x707E) */

	/* inputs: value read back from each port's data register;
	   active-low buttons */
	uint16_t port_in[4];
	uint16_t port_out[4];

	/* video */
	int line;
	uint64_t frame;
	uint32_t fb[SCREEN_W * SCREEN_H];   /* 0x00RRGGBB */
	int pix_order;          /* 0 = low byte first, 1 = MSB of word first */

	/* asset harvest (BYOR): when set, every unique sprite character and
	   TEXT layer the game draws is written as a PNG under this directory */
	const char *harvest_dir;
	FILE *harvest_index;
	uint32_t pal_hash;
	int pal_stable;            /* (unused) */
	uint16_t spdma_src[2];     /* last two sprite-DMA source addresses */

	spu_t spu;
	sbus_dev_t sbus;

	/* debugging */
	int trace_io;
	int trace_spu;             /* 1 = channel start/stop, 2 = every write */
	FILE *log;
	uint8_t io_seen[0x1000];   /* bit0 read, bit1 written           */
	uint32_t watch;            /* RAM address to log writes to       */
	uint32_t rwatch_lo, rwatch_hi; /* log CPU reads in this range    */
	uint32_t dma_break;        /* stop when a DMA reads from here    */
} soc_t;

int  soc_load_rom(soc_t *s, const char *path);
void soc_init(soc_t *s);
void soc_reset(soc_t *s);
/* drive the port D bank pins as the menu's game launcher does */
void soc_preset_bank(soc_t *s, int bank);
/* warm-boot hand-off: start game with this BCD ID (e.g. 0x042) */
void soc_preset_game(soc_t *s, uint16_t bcd_id);
/* the parameter block the menu leaves at RAM 0x0400 for a game */
void soc_preset_handoff(soc_t *s, uint16_t catalog);
/* program ID for a catalog number, from the menu's table; -1 = none */
int  soc_catalog_program(soc_t *s, int catalog);
/* run one video frame (CPU + vblank interrupt + render) */
void soc_run_frame(soc_t *s);

uint16_t soc_read(void *ctx, uint32_t addr);
void soc_write(void *ctx, uint32_t addr, uint16_t data);

/* PPU-side memory read (word address in the chip-select space) */
uint16_t soc_ppu_read(soc_t *s, uint32_t addr);

void ppu_render(soc_t *s);

/* SPU (spu.c) */
void spu_reset(soc_t *s);
int  spu_io_read(soc_t *s, uint32_t a, uint16_t *v);
int  spu_io_write(soc_t *s, uint32_t a, uint16_t v);
int  spu_irq(soc_t *s);
void spu_run(soc_t *s, uint32_t slices_per_sec);
int  spu_open_wav(soc_t *s, const char *path);
void spu_close_wav(soc_t *s);
/* asset harvest: a DMA copied len words from src to dst (RAM) */
void harvest_note_dma(soc_t *s, uint32_t src, uint32_t dst, uint32_t len);
void ppu_debug_sprite(soc_t *s, int i, FILE *o);

/* serial device on port B (eeprom.c) */
int  sbus_attach(soc_t *s, const char *path);   /* load image (blank if missing) */
int  sbus_save(soc_t *s, const char *path);
void sbus_reset(soc_t *s);
void sbus_pins_changed(soc_t *s);              /* after a port B register write */
uint16_t sbus_read_port(soc_t *s, uint16_t v); /* adjust a port B data read */

/* savestates (soc.c); return 0 on success, -1 with a message on s->log */
int  soc_save_state(soc_t *s, const char *path);
int  soc_load_state(soc_t *s, const char *path);

#endif

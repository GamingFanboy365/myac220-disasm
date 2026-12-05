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

#define CPU_HZ          96000000u
#define FPS             60
#define LINES           263
#define VBLANK_LINE     240
#define CYCLES_PER_LINE (CPU_HZ / FPS / LINES)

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
	s->rom = malloc(s->rom_words * 2);
	for (uint32_t i = 0; i < s->rom_words; i++)
		s->rom[i] = buf[2 * i] | (buf[2 * i + 1] << 8);   /* file is little-endian words */
	free(buf);
	return 0;
}

static inline uint16_t rom_word(soc_t *s, uint32_t a)
{
	uint32_t i = (uint32_t)s->bank * BANK_WORDS + (a & (BANK_WORDS - 1));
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
		break;
	}
	default: v = IO(a); break;
	}
	note_io(s, a, 0, v);
	return v;
}

static void io_write(soc_t *s, uint32_t a, uint16_t v)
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

void soc_init(soc_t *s)
{
	memset(s, 0, sizeof(*s));
	s->cpu.ctx = s;
	s->cpu.read = soc_read;
	s->cpu.write = soc_write;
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
   at 0.  0x041C is the menu's 0x214A setting (0x3F when the menu is
   left at its defaults); ASSUMPTION: it is the sound volume. */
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
	memset(s->spram, 0, sizeof(s->spram));
	/* ASSUMPTION: 0x7841 reads 0x01FF after power-on.  Every bank's start-up
	   code treats 0x1FF as "cold boot" (e.g. 0x0A6559 in bank 0, 0x0CABD9
	   in bank 1); the menu's launcher clears bit 8 before jumping to a game
	   bank's reset vector, and the game then reads its ID from RAM 0x0602. */
	IO(0x7841) = 0x01FF;
	spu_reset(s);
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
		cpu_run(&s->cpu, CYCLES_PER_LINE);
		spu_run(s, FPS * LINES);
		if (s->spu.irq_changed) { s->spu.irq_changed = 0; update_irqs(s); }
		if (s->cpu.halted) break;
	}
	s->frame++;
}

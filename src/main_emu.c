/*
 * main_emu.c - headless runner for the in-house emulator.  CC0 1.0.
 *
 *   myac220emu ROM [options]
 *     -f N          run N frames (default 600)
 *     -o DIR        write PNG frames into DIR
 *     -e N          write every Nth frame (default 60)
 *     -b N          start with flash bank N selected (default 0)
 *     -t            log first access to each I/O register (to stderr)
 *     -T            also log every DMA
 *     -p N          pixel bit order (0 = low byte first, 1 = word MSB first)
 *     -i P:MASK:F0:F1  hold bits MASK low on port P (A-D) from frame F0 to F1
 *     -x FILE       instruction trace (every executed PC + disassembly)
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "soc.h"
#include "png.h"

#define HIST 64

typedef struct {
	int port;
	uint16_t mask;
	long f0, f1;
} press_t;

static uint32_t hist[HIST];
static int hist_pos;
static FILE *xtrace;

static int hook(cpu_t *c, uint32_t pc, void *ctx)
{
	(void)c;
	hist[hist_pos++ % HIST] = pc;
	if (xtrace) {
		soc_t *s = ctx;
		uint16_t w[3] = { soc_read(s, pc), soc_read(s, pc + 1), soc_read(s, pc + 2) };
		unsp_insn d;
		char buf[128];
		unsp_decode(pc, w, &d);
		unsp_format(&d, buf, NULL, NULL);
		fprintf(xtrace, "%06X %s\n", pc, buf);
	}
	return 0;
}

static void dump_state(soc_t *s)
{
	cpu_t *c = &s->cpu;
	fprintf(stderr, "frame %llu line %d bank %d\n", (unsigned long long)s->frame, s->line, s->bank);
	fprintf(stderr, "SP=%04X R1=%04X R2=%04X R3=%04X R4=%04X BP=%04X SR=%04X PC=%04X FR=%04X\n",
		c->r[0], c->r[1], c->r[2], c->r[3], c->r[4], c->r[5], c->r[6], c->r[7], c->fr);
	fprintf(stderr, "recent PCs:\n");
	for (int i = 0; i < HIST; i++) {
		uint32_t pc = hist[(hist_pos + i) % HIST];
		uint16_t w[3] = { soc_read(s, pc), soc_read(s, pc + 1), soc_read(s, pc + 2) };
		unsp_insn d;
		char buf[128];
		unsp_decode(pc, w, &d);
		unsp_format(&d, buf, NULL, NULL);
		fprintf(stderr, "  %06X  %04X  %s\n", pc, w[0], buf);
	}
}

int main(int argc, char **argv)
{
	static soc_t s;
	const char *rom = NULL, *outdir = NULL;
	long frames = 600, every = 60;
	int bank = 0;
	press_t presses[64];
	int npress = 0;

	soc_init(&s);
	for (int i = 1; i < argc; i++) {
		const char *a = argv[i];
		if (!strcmp(a, "-f") && i + 1 < argc) frames = strtol(argv[++i], 0, 0);
		else if (!strcmp(a, "-o") && i + 1 < argc) outdir = argv[++i];
		else if (!strcmp(a, "-e") && i + 1 < argc) every = strtol(argv[++i], 0, 0);
		else if (!strcmp(a, "-b") && i + 1 < argc) bank = strtol(argv[++i], 0, 0);
		else if (!strcmp(a, "-p") && i + 1 < argc) s.pix_order = strtol(argv[++i], 0, 0);
		else if (!strcmp(a, "-t")) s.trace_io = 1;
		else if (!strcmp(a, "-T")) s.trace_io = 2;
		else if (!strcmp(a, "-x") && i + 1 < argc) xtrace = fopen(argv[++i], "w");
		else if (!strcmp(a, "-i") && i + 1 < argc && npress < 64) {
			char p; unsigned m; long f0, f1;
			if (sscanf(argv[++i], "%c:%x:%ld:%ld", &p, &m, &f0, &f1) == 4) {
				presses[npress].port = p - 'A';
				presses[npress].mask = m;
				presses[npress].f0 = f0; presses[npress].f1 = f1;
				npress++;
			}
		} else if (a[0] != '-') rom = a;
		else { fprintf(stderr, "unknown option %s\n", a); return 1; }
	}
	if (!rom) {
		fprintf(stderr, "usage: myac220emu ROM [-f frames] [-o dir] [-e every] [-b bank] [-t] [-p order] [-i P:MASK:F0:F1] [-x trace]\n");
		return 1;
	}
	if (soc_load_rom(&s, rom)) { fprintf(stderr, "cannot read %s\n", rom); return 1; }
	s.log = stderr;
	s.cpu.hook = hook;
	s.bank = bank;
	soc_reset(&s);

	for (long f = 0; f < frames; f++) {
		for (int p = 0; p < 4; p++) s.port_in[p] = 0xffff;
		/* port B bit 6 is a power/standby sense line: high = shut down
		   (see the check at 0x0A5F97 in bank 0) */
		s.port_in[1] &= ~0x0040;
		for (int k = 0; k < npress; k++)
			if (f >= presses[k].f0 && f <= presses[k].f1)
				s.port_in[presses[k].port] &= ~presses[k].mask;
		soc_run_frame(&s);
		if (outdir && (f % every == 0 || f == frames - 1)) {
			char path[512];
			snprintf(path, sizeof path, "%s/frame%05ld.png", outdir, f);
			png_write_rgb(path, s.fb, SCREEN_W, SCREEN_H);
		}
		if (s.cpu.halted) {
			fprintf(stderr, "CPU halted (%s) at %06X\n",
				s.cpu.halted == 1 ? "invalid opcode" : "hook", s.cpu.last_pc);
			dump_state(&s);
			return 2;
		}
	}
	fprintf(stderr, "ran %ld frames, %llu cycles, pc=%06X\n", frames,
		(unsigned long long)s.cpu.cycles, cpu_pc22(&s.cpu));
	if (xtrace) fclose(xtrace);
	return 0;
}

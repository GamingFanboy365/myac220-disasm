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
 *     -g ID         start game ID (3 hex/BCD digits, e.g. 042) as if the
 *                   menu had launched it; use with -b
 *     -c N          start catalog game N (decimal 0-599) as if the menu had
 *                   launched it: looks up its program in the menu's
 *                   catalog table and sets bank, program ID and the
 *                   hand-off block at 0x0400; with -g, that program is
 *                   used instead of the table's
 *     -B            simulate a low battery (port B bit 5 high); was -L
 *     -a FILE       write the SPU output to FILE as a 48 kHz stereo WAV
 *                   (extracted from your own ROM: keep it out of the repo)
 *     -H DIR        harvest assets: write every unique sprite character and
 *                   TEXT layer the game draws as PNG under DIR (sprites/,
 *                   layers/, metasprites/, index.csv).  A meta-sprite is one
 *                   ROM block of sprite records, found on screen whether the
 *                   game DMAs it into the sprite buffer or copies it there
 *                   with the CPU from a RAM copy (index.csv: via=ram:ADDR);
 *                   see docs/assets.md 1.4.  Use a directory outside the repo:
 *                   these are extracted from your own ROM dump.
 *     -S FILE[@N]   savestate: write the whole machine state to FILE at the
 *                   end of the run, or once N frames have run in total
 *                   (frame numbers count from power-on, across -L)
 *     -L FILE       load a savestate before running; -f then counts the
 *                   frames run after it, and -o, -e, -i and MYAC_POKE use
 *                   the machine's frame number, so PNG names match a run
 *                   that did not stop.  -b, -g and -c are ignored with -L.
 *                   The state holds CPU, RAM, I/O registers, sprite RAM,
 *                   PPU and SPU state (all channels, resampler, compressor),
 *                   IRQ lines, bank, frame counter, port latches and the
 *                   serial device if one is attached; never the ROM.  It
 *                   only loads with the ROM it was saved with.  Format:
 *                   "MYACSTAT", u32 version, then tagged little-endian
 *                   chunks (see soc_save_state in src/soc.c).
 *     -E FILE       attach the serial configuration device on port B
 *                   (src/eeprom.c, docs/hardware.md "Serial bus on port B")
 *                   with the 1 KiB image in FILE; a missing FILE is a
 *                   blank (0xFF) device (-E /dev/null: blank, not kept).
 *                   The image is written back to
 *                   FILE at exit.  Without -E no device is modelled and
 *                   the pins behave as before (the menu then reads zeros
 *                   and keeps its default settings).
 *
 *   Debug environment variables (hex values):
 *     MYAC_WATCH=ADDR        log every write to RAM word ADDR
 *     MYAC_BREAK_PC=ADDR     stop and dump state when PC reaches ADDR
 *     MYAC_BREAK_SKIP=N      ...but let the first N hits pass (decimal)
 *     MYAC_DMA_BREAK=SRC     stop when a DMA starts reading at SRC
 *     MYAC_DUMP_SPRITES=1    print palette and sprite RAM at exit
 *     MYAC_RWATCH=LO[-HI]    log CPU reads of addresses LO..HI
 *     MYAC_RAMDUMP=FILE      on a stop, write RAM 0000-6FFF (host-order words)
 *     MYAC_IODUMP=FILE       on a stop, write registers 7000-7FFF the same way
 *     MYAC_SPU_TRACE=1|2     log SPU channel starts/stops (2: every SPU write)
 *     MYAC_SBUS_TRACE=1      log every byte on the port B serial bus (needs -E)
 *     MYAC_POKE=ADDR=VAL@F0[-F1][;...]
 *                            write VAL to RAM word ADDR before each frame F0..F1
 *                            (decimal frames; one frame if -F1 is left out)
 *     MYAC_PATCH=BANK:ADDR=W[,W...][;...]
 *                            replace words of the loaded flash image (in memory
 *                            only) at CPU address ADDR of BANK, mapped as in
 *                            myac220dasm: e.g. redirect a CALL to show a screen
 *                            that no code reaches
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "soc.h"
#include "png.h"

#define MAX_PRESS 8192

typedef struct {
	int port;
	uint16_t mask;
	long f0, f1;
} press_t;

static FILE *xtrace;

#define MAX_POKE 64
typedef struct { uint16_t addr, val; long f0, f1; } poke_t;
static poke_t pokes[MAX_POKE];
static int npoke;

static void parse_pokes(const char *spec)
{
	while (spec && *spec && npoke < MAX_POKE) {
		unsigned a, v;
		long f0, f1;
		int n = 0;
		if (sscanf(spec, "%x=%x@%ld%n", &a, &v, &f0, &n) < 3) break;
		spec += n;
		f1 = f0;
		if (*spec == '-') f1 = strtol(spec + 1, (char **)&spec, 10);
		pokes[npoke++] = (poke_t){ (uint16_t)a, (uint16_t)v, f0, f1 };
		if (*spec == ';') spec++;
	}
}

static void apply_patches(soc_t *s, const char *spec)
{
	while (spec && *spec) {
		unsigned b, a;
		int n = 0;
		if (sscanf(spec, "%u:%x=%n", &b, &a, &n) < 2 || !n) break;
		spec += n;
		for (;;) {
			char *e;
			unsigned long w = strtoul(spec, &e, 16);
			uint32_t i = (a < 0x20000 ? a : a - 0x20000) + b * 0x800000u;
			if (e == spec) break;
			if (i < s->rom_words) s->rom[i] = (uint16_t)w;
			a++;
			spec = e;
			if (*spec != ',') break;
			spec++;
		}
		if (*spec == ';') spec++;
	}
}

static uint32_t break_pc = 0xffffffff;
static long break_skip;

static int hook(cpu_t *c, uint32_t pc, void *ctx)
{
	(void)c;
	if (pc == break_pc && break_skip-- <= 0) return 1;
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
	if (getenv("MYAC_RAMDUMP")) {
		FILE *rf = fopen(getenv("MYAC_RAMDUMP"), "wb");
		if (rf) { fwrite(s->ram, 2, 0x7000, rf); fclose(rf); }
	}
	if (getenv("MYAC_IODUMP")) {
		FILE *rf = fopen(getenv("MYAC_IODUMP"), "wb");
		if (rf) { fwrite(s->io, 2, 0x1000, rf); fclose(rf); }
	}
	fprintf(stderr, "stack:");
	for (int i = 1; i <= 48 && c->r[0] + i < 0x7000; i++)
		fprintf(stderr, "%s%04X", (i - 1) % 16 ? " " : "\n  ", s->ram[c->r[0] + i]);
	fprintf(stderr, "\nrecent PCs:\n");
	for (int i = 0; i < CPU_HIST; i++) {
		uint32_t pc = c->hist[(c->hist_pos + i) % CPU_HIST];
		uint16_t w[3] = { soc_read(s, pc), soc_read(s, pc + 1), soc_read(s, pc + 2) };
		unsp_insn d;
		char buf[128];
		unsp_decode(pc, w, &d);
		unsp_format(&d, buf, NULL, NULL);
		fprintf(stderr, "  %06X  %04X  %s\n", pc, w[0], buf);
	}
}

static int save_state(soc_t *s, const char *path)
{
	if (soc_save_state(s, path)) return -1;
	fprintf(stderr, "saved %s at frame %llu\n", path, (unsigned long long)s->frame);
	return 0;
}

int main(int argc, char **argv)
{
	static soc_t s;
	const char *rom = NULL, *outdir = NULL;
	long frames = 600, every = 60;
	int bank = 0, low_battery = 0;
	const char *save_path = NULL, *load_path = NULL, *sbus_path = NULL;
	long save_at = -1;
	static char save_buf[1024];
	long game = -1;
	const char *wavpath = NULL;
	long catalog = -1;
	static press_t presses[MAX_PRESS];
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
		else if (!strcmp(a, "-B")) low_battery = 1;
		else if (!strcmp(a, "-L") && i + 1 < argc) load_path = argv[++i];
		else if (!strcmp(a, "-E") && i + 1 < argc) sbus_path = argv[++i];
		else if (!strcmp(a, "-S") && i + 1 < argc) {
			char *at;
			snprintf(save_buf, sizeof save_buf, "%s", argv[++i]);
			at = strrchr(save_buf, '@');
			if (at && at[1] >= '0' && at[1] <= '9') { *at = 0; save_at = strtol(at + 1, 0, 10); }
			save_path = save_buf;
		}
		else if (!strcmp(a, "-H") && i + 1 < argc) s.harvest_dir = argv[++i];
		else if (!strcmp(a, "-a") && i + 1 < argc) wavpath = argv[++i];
		else if (!strcmp(a, "-g") && i + 1 < argc) game = strtol(argv[++i], 0, 16);
		else if (!strcmp(a, "-c") && i + 1 < argc) catalog = strtol(argv[++i], 0, 10);
		else if (!strcmp(a, "-x") && i + 1 < argc) xtrace = fopen(argv[++i], "w");
		else if (!strcmp(a, "-i") && i + 1 < argc && npress < MAX_PRESS) {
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
		fprintf(stderr, "usage: myac220emu ROM [-f frames] [-o dir] [-e every] [-b bank] [-t] [-p order] [-i P:MASK:F0:F1] [-x trace] [-g id] [-c catalog] [-B] [-H dir] [-a out.wav] [-S state[@N]] [-L state] [-E eeprom]\n");
		return 1;
	}
	if (soc_load_rom(&s, rom)) { fprintf(stderr, "cannot read %s\n", rom); return 1; }
	s.log = stderr;
	if (getenv("MYAC_PATCH")) apply_patches(&s, getenv("MYAC_PATCH"));
	if (getenv("MYAC_POKE")) parse_pokes(getenv("MYAC_POKE"));
	if (s.harvest_dir) {
		char p[1024];
		snprintf(p, sizeof p, "mkdir -p '%s/sprites' '%s/layers' '%s/metasprites'", s.harvest_dir, s.harvest_dir, s.harvest_dir);
		if (system(p) != 0) { fprintf(stderr, "cannot create %s\n", s.harvest_dir); return 1; }
		snprintf(p, sizeof p, "%s/index.csv", s.harvest_dir);
		s.harvest_index = fopen(p, "w");
		if (s.harvest_index) fprintf(s.harvest_index, "kind,file,bank,frame,params...\n");
	}
	if (getenv("MYAC_SPU_TRACE")) s.trace_spu = atoi(getenv("MYAC_SPU_TRACE"));
	if (wavpath && spu_open_wav(&s, wavpath)) { fprintf(stderr, "cannot write %s\n", wavpath); return 1; }
	soc_reset(&s);
	if (sbus_path && sbus_attach(&s, sbus_path)) { fprintf(stderr, "cannot read %s\n", sbus_path); return 1; }
	if (getenv("MYAC_SBUS_TRACE")) s.sbus.trace = 1;
	if (load_path) {
		if (soc_load_state(&s, load_path)) return 1;
		if (catalog >= 0 || game >= 0 || bank) fprintf(stderr, "-b/-g/-c ignored: the state sets the bank\n");
		catalog = game = -1;
		fprintf(stderr, "loaded %s: frame %llu, bank %d, pc=%06X\n", load_path,
			(unsigned long long)s.frame, s.bank, cpu_pc22(&s.cpu));
	} else if (catalog >= 0) {
		/* -g given as well: force that program (for catalog numbers the
		   table leaves empty) */
		int prog = game >= 0 ? (int)game : soc_catalog_program(&s, (int)catalog);
		if (prog < 0) { fprintf(stderr, "catalog %ld has no game (force one with -g)\n", catalog); return 1; }
		fprintf(stderr, "catalog %ld -> program %02X (bank %d)\n", catalog, prog, prog >> 4);
		bank = prog >> 4;
		game = prog;
	}
	if (!load_path) soc_preset_bank(&s, bank);
	if (game >= 0) soc_preset_game(&s, (uint16_t)game);
	if (catalog >= 0) soc_preset_handoff(&s, (uint16_t)catalog);
	if (getenv("MYAC_WATCH")) s.watch = strtoul(getenv("MYAC_WATCH"), 0, 16);
	else s.watch = 0xffffffff;
	if (getenv("MYAC_BREAK_PC")) break_pc = strtoul(getenv("MYAC_BREAK_PC"), 0, 16);
	/* the per-instruction hook costs time: install it only when used */
	if (break_pc != 0xffffffff || xtrace) s.cpu.hook = hook;
	if (getenv("MYAC_BREAK_SKIP")) break_skip = strtol(getenv("MYAC_BREAK_SKIP"), 0, 0);
	s.rwatch_lo = 1; s.rwatch_hi = 0;
	if (getenv("MYAC_RWATCH")) {
		char *e;
		s.rwatch_lo = s.rwatch_hi = strtoul(getenv("MYAC_RWATCH"), &e, 16);
		if (*e == '-') s.rwatch_hi = strtoul(e + 1, 0, 16);
		s.cpu.nodcache = 1;     /* the watch must see instruction fetches too */
	}
	/* MYAC_NOSKIP: step every instruction of idle loops (for checking
	   that skipping them changes nothing) */
	if (getenv("MYAC_NOSKIP")) s.cpu.noskip = 1;
	s.dma_break = getenv("MYAC_DMA_BREAK") ? strtoul(getenv("MYAC_DMA_BREAK"), 0, 16) : 0xffffffff;

	long start = (long)s.frame, end = start + frames;
	if (save_path && save_at >= 0 && save_at == start && save_state(&s, save_path)) return 1;
	for (long f = start; f < end; f++) {
		for (int p = 0; p < 4; p++) s.port_in[p] = 0xffff;
		/* port B bit 6 is a power/standby sense line: high = shut down
		   (see the check at 0x0A5F97 in bank 0) */
		s.port_in[1] &= ~0x0040;
		/* port B bit 5 is the low-battery detect line: high = battery low
		   (sampled by 0x09FF04 in bank 0; see docs/hardware.md) */
		if (!low_battery) s.port_in[1] &= ~0x0020;
		for (int k = 0; k < npress; k++)
			if (f >= presses[k].f0 && f <= presses[k].f1)
				s.port_in[presses[k].port] &= ~presses[k].mask;
		for (int k = 0; k < npoke; k++)
			if (f >= pokes[k].f0 && f <= pokes[k].f1 && pokes[k].addr < 0x7000)
				s.ram[pokes[k].addr] = pokes[k].val;
		soc_run_frame(&s);
		if (save_path && save_at >= 0 && (long)s.frame == save_at && save_state(&s, save_path)) return 1;
		if (outdir && (f % every == 0 || f == end - 1)) {
			char path[512];
			snprintf(path, sizeof path, "%s/frame%05ld.png", outdir, f);
			png_write_rgb(path, s.fb, SCREEN_W, SCREEN_H);
		}
		if (s.cpu.halted) {
			fprintf(stderr, "CPU halted (%s) at %06X\n",
				s.cpu.halted == 1 ? "invalid opcode" : "hook", s.cpu.last_pc);
			dump_state(&s);
			spu_close_wav(&s);
			if (sbus_path) sbus_save(&s, sbus_path);
			return 2;
		}
	}
	if (getenv("MYAC_DUMP_SPRITES")) {
		fprintf(stderr, "sprite buffer at %04X  707E=%04X 703A=%04X 7042=%04X\n", s.ram[0x1FEA],
			s.io[0x7E], s.io[0x3A], s.io[0x42]);
		for (int i = 0; i < 256; i++)
			fprintf(stderr, "%04X%c", s.io[0x300 + i], (i & 15) == 15 ? '\n' : ' ');
		for (int i = 0; i < 256; i++) {
			const uint16_t *sp = &s.spram[0][i * 4];
			if (!sp[0]) continue;
			if (i >= 251 && i <= 252) ppu_debug_sprite(&s, i, stderr);
			fprintf(stderr, "spr %3d num=%04X x=%04X y=%04X a0=%04X  a1=%04X\n", i, sp[0], sp[1], sp[2], sp[3], s.spram[1][i * 4]);
		}
	}
	fprintf(stderr, "ran %ld frames, %llu cycles, pc=%06X\n", frames,
		(unsigned long long)s.cpu.cycles, cpu_pc22(&s.cpu));
	if (xtrace) fclose(xtrace);
	spu_close_wav(&s);
	if (save_path && save_at < 0 && save_state(&s, save_path)) return 1;
	if (save_path && save_at > (long)s.frame) fprintf(stderr, "frame %ld not reached: %s not written\n", save_at, save_path);
	if (sbus_path && sbus_save(&s, sbus_path)) { fprintf(stderr, "cannot write %s\n", sbus_path); return 1; }
	return 0;
}

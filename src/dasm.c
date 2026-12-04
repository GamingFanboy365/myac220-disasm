/*
 * dasm.c - recursive-traversal disassembler for the My Arcade Go Gamer
 * Portable flash.  CC0 1.0.
 *
 *   myac220dasm ROM [options]
 *     -b N           flash bank (0-7, default 0)
 *     -s FILE        symbol file (may be repeated); lines are
 *                        ADDR NAME            label an address
 *                        ADDR ; text          comment on an address
 *                        ADDR @data N         N words of data (not code)
 *                    ADDR is a 22-bit hex CPU address; '#' starts a
 *                    comment line
 *     -o FILE        write the listing to FILE (default stdout)
 *     -a ADDR N      linear listing of N instructions at ADDR
 *     -S             print coverage statistics only
 *
 * CPU address -> flash word mapping (per bank), see docs/memory-map.md:
 *   008000-01FFFF -> word ADDR (boot window)
 *   020000-3FFFFF -> word ADDR-0x20000
 */
#define _POSIX_C_SOURCE 200809L
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "unsp.h"

#define SPACE   0x400000u
#define BANKW   0x800000u

static uint16_t *rom;
static uint32_t rom_words;
static int bank;

static uint8_t *is_code;     /* 1 = instruction start, 2 = operand word */
static uint8_t *is_data;
static char **labels;
static char **comments;
static uint8_t *ref;         /* 1 = call target, 2 = jump target */

static int mapped(uint32_t a) { return a >= 0x8000 && a < SPACE; }

static uint16_t rd(uint32_t a)
{
	uint32_t w;
	if (!mapped(a)) return 0xffff;
	w = (a < 0x20000) ? a : a - 0x20000;
	w += (uint32_t)bank * BANKW;
	return w < rom_words ? rom[w] : 0xffff;
}

static const char *labeler(uint32_t a, void *ctx)
{
	static char buf[4][32];
	static int k;
	(void)ctx;
	a &= 0x3fffff;
	if (labels[a]) return labels[a];
	if (ref[a] & 1) { k = (k + 1) & 3; snprintf(buf[k], 32, "sub_%06X", a); return buf[k]; }
	if (ref[a] & 2) { k = (k + 1) & 3; snprintf(buf[k], 32, "loc_%06X", a); return buf[k]; }
	return NULL;
}

static void decode_at(uint32_t a, unsp_insn *d)
{
	uint16_t w[3] = { rd(a), rd(a + 1), rd(a + 2) };
	unsp_decode(a, w, d);
}

/* ---------- traversal ---------- */

static uint32_t *stack;
static size_t sp, scap;

static void push_addr(uint32_t a)
{
	if (!mapped(a) || is_code[a] || is_data[a]) return;
	if (sp == scap) { scap = scap ? scap * 2 : 4096; stack = realloc(stack, scap * sizeof *stack); }
	stack[sp++] = a;
}

static void trace(void)
{
	while (sp) {
		uint32_t a = stack[--sp];
		for (;;) {
			unsp_insn d;
			if (!mapped(a) || is_code[a] || is_data[a]) break;
			decode_at(a, &d);
			if (d.kind == K_INVALID) break;
			is_code[a] = 1;
			for (int i = 1; i < d.len; i++) is_code[(a + i) & 0x3fffff] = 2;
			switch (d.flow) {
			case F_BRANCH: ref[d.target] |= 2; push_addr(d.target); break;
			case F_JUMP:   ref[d.target] |= 2; push_addr(d.target); break;
			case F_CALL:   ref[d.target] |= 1; push_addr(d.target); break;
			default: break;
			}
			if (d.flow == F_JUMP || d.flow == F_RETURN || d.flow == F_INDIRECT ||
			    d.flow == F_STOP)
				break;
			a = (a + d.len) & 0x3fffff;
		}
	}
}

/* ---------- symbols ---------- */

static void load_symbols(const char *path)
{
	FILE *f = fopen(path, "r");
	char line[1024];
	if (!f) { fprintf(stderr, "cannot open %s\n", path); exit(1); }
	while (fgets(line, sizeof line, f)) {
		char *p = line, *e;
		uint32_t a;
		while (isspace((unsigned char)*p)) p++;
		if (!*p || *p == '#') continue;
		a = strtoul(p, &e, 16) & 0x3fffff;
		if (e == p) continue;
		p = e;
		while (*p == ' ' || *p == '\t') p++;
		e = p + strlen(p);
		while (e > p && isspace((unsigned char)e[-1])) *--e = 0;
		if (*p == ';') {
			p++;
			while (*p == ' ') p++;
			if (comments[a]) {
				size_t n = strlen(comments[a]) + strlen(p) + 4;
				char *c = malloc(n);
				snprintf(c, n, "%s\n%s", comments[a], p);
				free(comments[a]);
				comments[a] = c;
			} else comments[a] = strdup(p);
		} else if (*p == '@') {
			if (!strncmp(p, "@data", 5)) {
				long n = strtol(p + 5, NULL, 0);
				for (long i = 0; i < n; i++) is_data[(a + i) & 0x3fffff] = 1;
			} else if (!strncmp(p, "@code", 5)) {
				push_addr(a);
			}
		} else if (*p) {
			char *sp2 = p;
			while (*sp2 && !isspace((unsigned char)*sp2)) sp2++;
			*sp2 = 0;
			labels[a] = strdup(p);
			push_addr(a);
		}
	}
	fclose(f);
}

/* ---------- output ---------- */

static void print_comment(FILE *o, const char *c, const char *indent)
{
	const char *p = c;
	while (*p) {
		const char *e = strchr(p, '\n');
		size_t n = e ? (size_t)(e - p) : strlen(p);
		fprintf(o, "%s; %.*s\n", indent, (int)n, p);
		p += n;
		if (*p) p++;
	}
}

static void print_insn(FILE *o, uint32_t a, unsp_insn *d)
{
	char buf[128], hex[24];
	unsp_format(d, buf, labeler, NULL);
	if (d->len == 1) snprintf(hex, sizeof hex, "%04X", d->w[0]);
	else if (d->len == 2) snprintf(hex, sizeof hex, "%04X %04X", d->w[0], d->w[1]);
	else snprintf(hex, sizeof hex, "%04X %04X %04X", d->w[0], d->w[1], d->w[2]);
	fprintf(o, "    %-36s ; %06X  %s\n", buf, a, hex);
}

static void listing(FILE *o)
{
	uint32_t a = 0x8000;
	fprintf(o, "; My Arcade Go Gamer Portable - flash bank %d\n", bank);
	fprintf(o, "; generated by myac220dasm from the user's own ROM dump\n\n");
	while (a < SPACE) {
		if (is_code[a] == 1) {
			unsp_insn d;
			const char *l = labeler(a, NULL);
			if (ref[a] & 1 || labels[a]) fprintf(o, "\n");
			if (comments[a]) print_comment(o, comments[a], "");
			if (l) fprintf(o, "%s:\n", l);
			decode_at(a, &d);
			print_insn(o, a, &d);
			a += d.len;
		} else {
			uint32_t b = a;
			while (b < SPACE && is_code[b] != 1) b++;
			if (b - a <= 8) {
				for (uint32_t i = a; i < b; i++) {
					if (labels[i]) fprintf(o, "%s:\n", labels[i]);
					fprintf(o, "    .DW 0x%04X%27s ; %06X\n", rd(i), "", i);
				}
			} else if (b < SPACE || a < SPACE) {
				fprintf(o, "\n; ---- %06X-%06X: %u words not traced as code ----\n\n",
					a, b - 1, b - a);
			}
			a = b;
		}
	}
}

int main(int argc, char **argv)
{
	const char *romp = NULL, *outp = NULL;
	const char *syms[32];
	int nsyms = 0, stats = 0;
	long at = -1, atn = 0;
	FILE *f, *o = stdout;

	for (int i = 1; i < argc; i++) {
		if (!strcmp(argv[i], "-b") && i + 1 < argc) bank = atoi(argv[++i]);
		else if (!strcmp(argv[i], "-s") && i + 1 < argc && nsyms < 32) syms[nsyms++] = argv[++i];
		else if (!strcmp(argv[i], "-o") && i + 1 < argc) outp = argv[++i];
		else if (!strcmp(argv[i], "-a") && i + 2 < argc) { at = strtol(argv[++i], 0, 16); atn = strtol(argv[++i], 0, 0); }
		else if (!strcmp(argv[i], "-S")) stats = 1;
		else if (argv[i][0] != '-') romp = argv[i];
		else { fprintf(stderr, "unknown option %s\n", argv[i]); return 1; }
	}
	if (!romp) { fprintf(stderr, "usage: myac220dasm ROM [-b bank] [-s syms] [-o out] [-a ADDR N] [-S]\n"); return 1; }

	f = fopen(romp, "rb");
	if (!f) { perror(romp); return 1; }
	fseek(f, 0, SEEK_END);
	long len = ftell(f);
	fseek(f, 0, SEEK_SET);
	uint8_t *buf = malloc(len);
	if (fread(buf, 1, len, f) != (size_t)len) { perror("read"); return 1; }
	fclose(f);
	rom_words = len / 2;
	rom = malloc(rom_words * 2);
	for (uint32_t i = 0; i < rom_words; i++) rom[i] = buf[2 * i] | (buf[2 * i + 1] << 8);
	free(buf);

	is_code = calloc(SPACE, 1);
	is_data = calloc(SPACE, 1);
	ref = calloc(SPACE, 1);
	labels = calloc(SPACE, sizeof *labels);
	comments = calloc(SPACE, sizeof *comments);

	if (outp) { o = fopen(outp, "w"); if (!o) { perror(outp); return 1; } }

	if (at >= 0) {
		uint32_t a = (uint32_t)at;
		for (int i = 0; i < nsyms; i++) load_symbols(syms[i]);
		sp = 0;
		for (long i = 0; i < atn; i++) {
			unsp_insn d;
			decode_at(a, &d);
			const char *l = labels[a];
			if (comments[a]) print_comment(o, comments[a], "");
			if (l) fprintf(o, "%s:\n", l);
			print_insn(o, a, &d);
			a += d.len;
		}
		return 0;
	}

	/* entry points: vector table */
	static const char *const vecname[11] = {
		"vec_break", "vec_fiq", "vec_reset", "vec_irq0", "vec_irq1", "vec_irq2",
		"vec_irq3", "vec_irq4", "vec_irq5", "vec_irq6", "vec_irq7"
	};
	for (int i = 0; i < 11; i++) {
		uint32_t v = rd(0xfff5 + i);
		is_data[0xfff5 + i] = 1;
		if (!labels[v]) labels[v] = strdup(vecname[i]);
		push_addr(v);
	}
	for (int i = 0; i < nsyms; i++) load_symbols(syms[i]);
	trace();

	uint32_t ncode = 0, nsub = 0;
	for (uint32_t a = 0; a < SPACE; a++) {
		if (is_code[a]) ncode++;
		if (ref[a] & 1) nsub++;
	}
	if (stats) {
		printf("bank %d: %u code words traced, %u subroutines\n", bank, ncode, nsub);
		return 0;
	}
	listing(o);
	fprintf(stderr, "bank %d: %u code words traced, %u subroutines\n", bank, ncode, nsub);
	if (o != stdout) fclose(o);
	return 0;
}

/*
 * cpu.c - u'nSP 2.0 interpreter.  CC0 1.0.
 *
 * Behaviour follows GeneralPlus' "u'nSP Instruction Set Summary" and
 * "unSP Programmer's Guide".  Points the documents leave open are
 * marked "ASSUMPTION" and listed in docs/unsp-isa.md.
 */
#include <stdio.h>
#include <string.h>
#include "cpu.h"

#define SR   (c->r[R_SR])
#define PC   (c->r[R_PC])

/* Every data access pays the bus's wait cycles (the DM term of the
   unSP Programmer's Guide V1.0, Appendix D, p.189-191). */
static inline uint16_t rd(cpu_t *c, uint32_t a)
{
	a &= 0x3fffff;
	if (c->wait) c->cycles += c->wait(c->ctx, a, 0);
	if ((a & 0x3ff000) == 0x7000) c->fx++;
	return c->read(c->ctx, a);
}
static inline void wr(cpu_t *c, uint32_t a, uint16_t v)
{
	a &= 0x3fffff;
	if (c->wait) c->cycles += c->wait(c->ctx, a, 0);
	c->fx++;
	c->write(c->ctx, a, v);
}

static inline uint32_t ds_page(cpu_t *c) { return (uint32_t)(SR >> SR_DS_SHIFT) << 16; }
static inline void set_ds(cpu_t *c, unsigned v) { SR = (SR & 0x03ff) | ((v & 0x3f) << SR_DS_SHIFT); }
static inline void set_pc22(cpu_t *c, uint32_t a)
{
	PC = a & 0xffff;
	SR = (SR & ~SR_CS_MASK) | ((a >> 16) & SR_CS_MASK);
}

static inline unsigned get_sb(cpu_t *c) { return (c->fr >> FR_SB_SHIFT) & 15; }
static inline void set_sb(cpu_t *c, unsigned v)
{
	c->fr = (c->fr & ~FR_SB_MASK) | ((v & 15) << FR_SB_SHIFT);
}

static inline void set_nz(cpu_t *c, uint16_t r)
{
	SR &= ~(SR_N | SR_Z);
	if (r & 0x8000) SR |= SR_N;
	if (!r) SR |= SR_Z;
}

static void push(cpu_t *c, int sp, uint16_t v)
{
	wr(c, c->r[sp], v);
	c->r[sp]--;
}
static uint16_t pop(cpu_t *c, int sp)
{
	c->r[sp]++;
	return rd(c, c->r[sp]);
}

/* Which shift-buffer context is running (sb_ctx index). */
static inline int sb_context(const cpu_t *c)
{
	return c->in_fiq ? 2 : (c->depth > 0 ? 1 : 0);
}

void cpu_reset(cpu_t *c)
{
	memset(c->r, 0, sizeof(c->r));
	memset(c->shadow, 0, sizeof(c->shadow));
	c->fr = 0x0008;        /* PRI = 4'b1000 after reset */
	c->depth = 0;
	c->in_fiq = 0;
	memset(c->sb_ctx, 0, sizeof(c->sb_ctx));
	c->halted = 0;
	c->irq_lines = 0;
	c->fiq_line = 0;
	memset(&c->pipe, 0, sizeof(c->pipe));
	SR = 0;
	PC = c->read(c->ctx, 0xfff7);    /* reset vector, CS = 0 */
}

/* ---------------------------------------------------------------- */
/* barrel shifter used by the "Rs SFT n" operand (works on SB too)  */

static uint16_t barrel(cpu_t *c, uint16_t v, int kind, int n)
{
	uint32_t sb = get_sb(c), x;
	switch (kind) {
	case SFT_ASR:   /* 20-bit {v,SB} arithmetic shift right */
		x = ((uint32_t)(int32_t)(int16_t)v << 4) | sb;
		x = (uint32_t)((int32_t)(x << 8) >> (8 + n));
		set_sb(c, x & 15);
		return (x >> 4) & 0xffff;
	case SFT_LSR:
		x = ((uint32_t)v << 4) | sb;
		x >>= n;
		set_sb(c, x & 15);
		return (x >> 4) & 0xffff;
	case SFT_LSL:   /* bits shifted out of the top enter SB from below */
		set_sb(c, ((sb << n) | (v >> (16 - n))) & 15);
		return (uint16_t)(v << n);
	case SFT_ROL:   /* 20-bit rotate of {v,SB} */
		x = ((uint32_t)v << 4) | sb;
		x = ((x << n) | (x >> (20 - n))) & 0xfffff;
		set_sb(c, x & 15);
		return (x >> 4) & 0xffff;
	case SFT_ROR:
		x = ((uint32_t)v << 4) | sb;
		x = ((x >> n) | (x << (20 - n))) & 0xfffff;
		set_sb(c, x & 15);
		return (x >> 4) & 0xffff;
	}
	return v;
}

/* ---------------------------------------------------------------- */
/* ALU                                                              */

/* returns result; *wb set to 1 if the result should be written back */
static uint16_t alu(cpu_t *c, int op, uint16_t a, uint16_t b, int *wb)
{
	uint32_t res, bb, cin;
	int32_t sres;
	*wb = 1;
	switch (op) {
	case OP_ADD: case OP_ADC: case OP_SUB: case OP_SBC: case OP_CMP:
		if (op == OP_ADD || op == OP_ADC) bb = b;
		else bb = (~b) & 0xffff;
		if (op == OP_ADD) cin = 0;
		else if (op == OP_SUB || op == OP_CMP) cin = 1;
		else cin = (SR & SR_C) ? 1 : 0;
		res = (uint32_t)a + bb + cin;
		sres = (int32_t)(int16_t)a + (int32_t)(int16_t)bb + (int32_t)cin;
		SR &= ~(SR_N | SR_Z | SR_S | SR_C);
		if (res & 0x8000) SR |= SR_N;
		if (!(res & 0xffff)) SR |= SR_Z;
		if (res > 0xffff) SR |= SR_C;
		if (sres < 0) SR |= SR_S;
		if (op == OP_CMP) *wb = 0;
		return res & 0xffff;
	case OP_NEG: res = (-(uint32_t)b) & 0xffff; set_nz(c, res); return res;
	case OP_XOR: res = a ^ b; set_nz(c, res); return res;
	case OP_LD:  res = b; set_nz(c, res); return res;
	case OP_OR:  res = a | b; set_nz(c, res); return res;
	case OP_AND: res = a & b; set_nz(c, res); return res;
	case OP_TEST: res = a & b; set_nz(c, res); *wb = 0; return res;
	}
	*wb = 0;
	return 0;
}

/* write a register as the destination of a data op */
static void write_reg(cpu_t *c, int r, uint16_t v)
{
	c->r[r] = v;
}

/* compute the effective address of an indirect operand, applying the
   pointer side effects */
static uint32_t ind_addr(cpu_t *c, int rs, int ind, int dsflag)
{
	uint32_t page = dsflag ? ds_page(c) : 0;
	uint16_t p = c->r[rs];
	uint32_t ea;
	switch (ind) {
	case IND_PLAIN:
		return page | p;
	case IND_POSTDEC:
		ea = page | p;
		c->r[rs] = p - 1;
		if (dsflag && p == 0x0000) set_ds(c, (SR >> SR_DS_SHIFT) - 1);
		return ea;
	case IND_POSTINC:
		ea = page | p;
		c->r[rs] = p + 1;
		if (dsflag && p == 0xffff) set_ds(c, (SR >> SR_DS_SHIFT) + 1);
		return ea;
	case IND_PREINC:
		c->r[rs] = p + 1;
		if (dsflag && p == 0xffff) set_ds(c, (SR >> SR_DS_SHIFT) + 1);
		return (dsflag ? ds_page(c) : 0) | c->r[rs];
	}
	return 0;
}

static void exec_data(cpu_t *c, const unsp_insn *d)
{
	int op = d->op, wb;
	uint16_t a = c->r[d->rA], b = 0, res;
	uint32_t ea = 0;
	int mem_dst = 0;

	switch (d->mode) {
	case M_BP6:
		ea = (uint16_t)(c->r[R_BP] + d->imm);
		mem_dst = 1;
		if (op != OP_ST) b = rd(c, ea);
		break;
	case M_IMM6:
		b = d->imm;
		break;
	case M_IND:
		ea = ind_addr(c, d->rB, d->ind, d->ds);
		mem_dst = 1;
		if (op != OP_ST) b = rd(c, ea);
		/* if rA was the pointer register itself, use the old value? the
		   compiler never does this; use the current one */
		a = c->r[d->rA];
		break;
	case M_REG:
		b = c->r[d->rB];
		break;
	case M_IMM16:
		a = c->r[d->rB];
		b = d->imm;
		break;
	case M_A16_R:
		a = c->r[d->rB];
		ea = d->imm;
		if (op == OP_ST) { wr(c, ea, c->r[d->rB]); return; }   /* ASSUMPTION */
		b = rd(c, ea);
		break;
	case M_A16_W:
		/* [A16] = rB op rA */
		ea = d->imm;
		if (op == OP_ST || op == OP_LD) {
			if (op == OP_LD) set_nz(c, c->r[d->rA]);
			wr(c, ea, c->r[d->rA]);
			return;
		}
		res = alu(c, op, c->r[d->rB], c->r[d->rA], &wb);
		if (wb) wr(c, ea, res);
		return;
	case M_SFT:
		b = barrel(c, c->r[d->rB], d->sft, d->nsft);
		break;
	case M_DIR6:
		ea = d->imm;
		mem_dst = 1;
		if (op != OP_ST) b = rd(c, ea);
		break;
	}

	if (op == OP_ST) {
		if (mem_dst) wr(c, ea, c->r[d->rA]);
		return;
	}
	res = alu(c, op, a, b, &wb);
	if (wb) write_reg(c, d->rA, res);
}

/* ---------------------------------------------------------------- */

static void do_mul(cpu_t *c, uint16_t x, uint16_t y, int sign)
{
	/* x is the Rd operand, y the Rs operand.  us: Rd unsigned, Rs signed */
	int64_t a = (sign == MUL_SS) ? (int16_t)x : (int64_t)x;
	int64_t b = (sign == MUL_UU) ? (int64_t)y : (int16_t)y;
	uint32_t r = (uint32_t)(a * b);
	if (c->fr & FR_FRA) r <<= 1;
	c->r[R_R3] = r & 0xffff;
	c->r[R_R4] = r >> 16;
}

static void do_muls(cpu_t *c, const unsp_insn *d)
{
	/* multiply-accumulate over n pairs; pointers advance.  FIR_MOV
	   (data move) is not modelled.  ASSUMPTION: 36-bit accumulator with
	   the guard bits in SB. */
	int64_t acc = ((int64_t)(int32_t)(((uint32_t)c->r[R_R4] << 16) | c->r[R_R3]));
	for (int i = 0; i < d->count; i++) {
		uint16_t x = rd(c, c->r[d->rA]);
		uint16_t y = rd(c, c->r[d->rB]);
		int64_t a = (d->sub == MUL_SS) ? (int16_t)x : (int64_t)x;
		int64_t b = (d->sub == MUL_UU) ? (int64_t)y : (int16_t)y;
		int64_t p = a * b;
		if (c->fr & FR_FRA) p <<= 1;
		acc += p;
		c->r[d->rA]++;
		c->r[d->rB]++;
	}
	c->r[R_R3] = acc & 0xffff;
	c->r[R_R4] = (acc >> 16) & 0xffff;
	set_sb(c, (acc >> 32) & 15);
}

static void do_shift16(cpu_t *c, const unsp_insn *d)
{
	uint16_t v = c->r[d->rA];
	unsigned n = c->r[d->rB] & 31;
	uint32_t x;
	switch (d->sub) {
	case LSFT_ASR:
		v = (n >= 16) ? (((int16_t)v < 0) ? 0xffff : 0) : (uint16_t)((int16_t)v >> n);
		c->r[d->rA] = v; set_nz(c, v); break;
	case LSFT_LSL:
		v = (n >= 16) ? 0 : (uint16_t)(v << n);
		c->r[d->rA] = v; set_nz(c, v); break;
	case LSFT_LSR:
		v = (n >= 16) ? 0 : (uint16_t)(v >> n);
		c->r[d->rA] = v; set_nz(c, v); break;
	case LSFT_LSLOR:   /* MR |= Rd LSL n, Rd is the low word */
		x = (n >= 32) ? 0 : ((uint32_t)v << n);
		c->r[R_R3] = x & 0xffff;
		c->r[R_R4] |= x >> 16;
		set_nz(c, c->r[R_R4]);
		break;
	case LSFT_LSROR:   /* MR |= Rd LSR n, Rd is the high word */
		x = (n >= 32) ? 0 : (((uint32_t)v << 16) >> n);
		c->r[R_R4] = x >> 16;
		c->r[R_R3] |= x & 0xffff;
		set_nz(c, c->r[R_R4]);
		break;
	case LSFT_ASROR:
		x = (n >= 32) ? (((int16_t)v < 0) ? 0xffffffffu : 0)
			      : (uint32_t)((int32_t)((uint32_t)v << 16) >> n);
		c->r[R_R4] = x >> 16;
		c->r[R_R3] |= x & 0xffff;
		set_nz(c, c->r[R_R4]);
		break;
	case LSFT_ROL: { /* 17-bit rotate through carry */
		uint32_t cy = (SR & SR_C) ? 1 : 0;
		uint32_t y = ((uint32_t)v << 1) | cy;  /* placeholder for n==0 */
		n &= 15;
		y = ((uint32_t)cy << 16) | v;
		for (unsigned i = 0; i < n; i++)
			y = ((y << 1) | (y >> 16)) & 0x1ffff;
		c->r[d->rA] = y & 0xffff;
		SR = (y & 0x10000) ? (SR | SR_C) : (SR & ~SR_C);
		set_nz(c, c->r[d->rA]);
		break;
	}
	case LSFT_ROR: {
		uint32_t cy = (SR & SR_C) ? 1 : 0;
		uint32_t y = ((uint32_t)cy << 16) | v;
		n &= 15;
		for (unsigned i = 0; i < n; i++)
			y = ((y >> 1) | ((y & 1) << 16)) & 0x1ffff;
		c->r[d->rA] = y & 0xffff;
		SR = (y & 0x10000) ? (SR | SR_C) : (SR & ~SR_C);
		set_nz(c, c->r[d->rA]);
		break;
	}
	}
}

static uint16_t bitop(cpu_t *c, uint16_t v, int op, int bit)
{
	uint16_t m = 1u << (bit & 15);
	if (v & m) SR &= ~SR_Z; else SR |= SR_Z;
	switch (op) {
	case BIT_SETB: v |= m; break;
	case BIT_CLRB: v &= ~m; break;
	case BIT_INVB: v ^= m; break;
	}
	return v;
}

/* non-restoring division step, as described for DIVS/DIVQ.  MR holds
   the 32-bit dividend/partial remainder (R4 high, R3 low), R2 the
   divisor, FR.AQ the running sign. */
static void do_divs(cpu_t *c)
{
	uint16_t hi = c->r[R_R4], dv = c->r[R_R2];
	int aq = ((hi ^ dv) & 0x8000) ? 1 : 0;
	c->fr = aq ? (c->fr | FR_AQ) : (c->fr & ~FR_AQ);
	uint32_t mr = ((uint32_t)hi << 16) | c->r[R_R3];
	mr = (mr << 1) | aq;
	c->r[R_R4] = mr >> 16;
	c->r[R_R3] = mr & 0xffff;
}

static void do_divq(cpu_t *c)
{
	uint16_t hi = c->r[R_R4], dv = c->r[R_R2];
	int aq = (c->fr & FR_AQ) ? 1 : 0;
	uint16_t nh = aq ? (uint16_t)(hi + dv) : (uint16_t)(hi - dv);
	int naq = ((nh ^ dv) & 0x8000) ? 1 : 0;
	uint32_t mr = ((uint32_t)nh << 16) | c->r[R_R3];
	mr = (mr << 1) | (naq ? 0 : 1);
	c->r[R_R4] = mr >> 16;
	c->r[R_R3] = mr & 0xffff;
	c->fr = naq ? (c->fr | FR_AQ) : (c->fr & ~FR_AQ);
}

static void set_bank(cpu_t *c, int on)
{
	int cur = (c->fr & FR_BNK) ? 1 : 0;
	if (cur == on) return;
	for (int i = 1; i <= 4; i++) {
		uint16_t t = c->r[i]; c->r[i] = c->shadow[i]; c->shadow[i] = t;
	}
	c->fr = on ? (c->fr | FR_BNK) : (c->fr & ~FR_BNK);
}

/* ---------------------------------------------------------------- */
/* Cycle counts.
 *
 * Sources (GeneralPlus documents; see docs/unsp-isa.md §12 for the
 * full table and where each was found):
 *   [G6.3]  unSP Programmer's Guide V1.0 (26 Nov 2007), Table 6.3,
 *           "Instruction Set Summary" for ISA 2.0, p.170-173, with its
 *           notes (e)-(p).  These are the cycles with no wait states.
 *   [GD]    same guide, Appendix D "unSP 2.0 Cycle Formula", p.189-191:
 *           each instruction word fetched adds PM wait cycles and each
 *           data access adds DM wait cycles (cpu_t.wait, rd/wr below).
 *   [G6.4]  same guide, §6.3 "Stall Condition", p.174-178.
 *   [G1.8]  same guide, §1.8.4 "Interrupts of unSP-2.0" and the timing
 *           diagrams on p.56-59.
 *   [GB]    same guide, Appendix B, p.180 (interrupt sampling).
 * Anything the documents leave open is marked ASSUMPTION.
 *
 * Total for one instruction = base (below) + stalls (below) + waits
 * (added by rd/wr and by the fetch in cpu_step as they happen).
 */

#define RBIT(r) ((uint16_t)(1u << ((r) & 15)))
#define R34     (RBIT(R_R3) | RBIT(R_R4))

/* What the stall rules need to know about one instruction. */
typedef struct {
	uint16_t src;    /* registers read as data operands                */
	uint16_t addr;   /* registers used to form a data address          */
	uint16_t dst;    /* registers written in the execute stage         */
	uint8_t rmem;    /* reads data memory                              */
	uint8_t wmem;    /* writes data memory                             */
	uint8_t flags;   /* may change N/Z/S/C                             */
	uint8_t nointr;  /* no interrupt may follow it [GB]                */
} tinfo_t;

static inline int is_reti(const unsp_insn *d)
{
	return d->kind == K_POP && !d->ext && d->rA == R_BP && d->count == 3;
}

/* ASSUMPTION in 'dst': pointer updates done by the address unit
   (Rs++/Rs--, SP of PUSH, POP, CALL) are not counted; the guide's stall
   examples only show ALU and load results (§6.3 items 3, 4, 8). */
static void classify(const cpu_t *c, const unsp_insn *d, tinfo_t *t)
{
	memset(t, 0, sizeof(*t));
	switch (d->kind) {
	case K_ALU: case K_EXT: {
		int op = d->op, noa = (op == OP_LD || op == OP_NEG);
		int mem = d->mode == M_BP6 || d->mode == M_IND || d->mode == M_DIR6 || d->mode == M_A16_R;
		switch (d->mode) {
		case M_IMM16: case M_A16_R: t->src = noa ? 0 : RBIT(d->rB); break;
		case M_A16_W: t->src = RBIT(d->rA) | ((op == OP_ST || op == OP_LD) ? 0 : RBIT(d->rB)); break;
		default:
			t->src = noa ? 0 : RBIT(d->rA);
			if (d->mode == M_REG || d->mode == M_SFT) t->src |= RBIT(d->rB);
			break;
		}
		if (d->mode == M_IND) t->addr = RBIT(d->rB);
		else if (d->mode == M_BP6) t->addr = RBIT(R_BP);
		t->rmem = mem && op != OP_ST;
		if (d->mode == M_A16_W) t->wmem = op != OP_CMP && op != OP_TEST;
		else t->wmem = mem && op == OP_ST;
		if (d->mode != M_A16_W && op != OP_ST && op != OP_CMP && op != OP_TEST)
			t->dst = RBIT(d->rA);
		t->flags = op != OP_ST;
		t->nointr = d->mode == M_A16_R || d->mode == M_A16_W;
		break;
	}
	case K_PUSH:
		for (int r = d->rA - d->count + 1; r <= d->rA; r++) if (r >= 0 && r < 16) t->src |= RBIT(r);
		t->addr = RBIT(d->rB);
		t->wmem = 1;
		break;
	case K_POP: {
		int n = is_reti(d) ? 2 : d->count;
		for (int r = d->rA + 1; r <= d->rA + n; r++) if (r < 16) t->dst |= RBIT(r);
		t->addr = RBIT(d->rB);
		t->rmem = t->flags = 1;
		t->nointr = (uint8_t)is_reti(d);
		break;
	}
	case K_MUL:
		t->src = RBIT(d->rA) | RBIT(d->rB);
		t->dst = R34;
		break;
	case K_MULS:
		t->addr = RBIT(d->rA) | RBIT(d->rB);
		t->dst = R34;
		t->rmem = 1;
		t->wmem = !(c->fr & FR_FIR) && d->count > 1;   /* FIR_MOV on */
		break;
	case K_SHIFT16:
		t->src = RBIT(d->rA) | RBIT(d->rB);
		if (d->sub == LSFT_ASROR || d->sub == LSFT_LSLOR || d->sub == LSFT_LSROR) t->dst = R34;
		else t->dst = RBIT(d->rA);
		t->flags = 1;
		break;
	case K_DIVS: case K_DIVQ: t->src = RBIT(R_R2) | R34; t->dst = R34; break;
	case K_EXP:  t->src = RBIT(R_R4); t->dst = RBIT(R_R2); break;
	case K_DS_ACC: case K_FR_ACC:
		if (d->sub) t->src = RBIT(d->rB); else t->dst = RBIT(d->rB);
		break;
	case K_BITOP_RR: case K_BITOP_RI:
		t->src = RBIT(d->rA) | (d->kind == K_BITOP_RR ? RBIT(d->rB) : 0);
		if (d->sub != BIT_TSTB) t->dst = RBIT(d->rA);
		t->flags = 1;
		break;
	case K_BITOP_MR: case K_BITOP_MI: case K_BITOP_AI:
		if (d->kind == K_BITOP_MR) t->src = RBIT(d->rB);
		if (d->kind != K_BITOP_AI) t->addr = RBIT(d->rA);
		t->rmem = t->flags = 1;
		t->wmem = d->sub != BIT_TSTB;
		break;
	case K_GOTO_MR: t->src = R34; break;
	case K_CALL_MR: t->src = R34; t->wmem = 1; break;
	case K_CALL: case K_BREAK: t->wmem = 1; break;
	default: break;
	}
}

/* Stall cycles [G6.4], from the state the previous instructions left.
   ASSUMPTION: the four data-address stalls (items 1, 2, 4, 8) hold the
   same pipeline stage, so together they cost one cycle, not one each;
   the other kinds add up. */
static unsigned stall_cycles(cpu_t *c, const unsp_insn *d, const tinfo_t *t)
{
	struct cpu_pipe *p = &c->pipe;
	unsigned n = 0;

	/* 1: data read right after a data write.  2: data read right after
	   a branch; ASSUMPTION: only when the branch was not taken (a taken
	   branch drops that instruction and already costs 4 cycles).
	   4 and 8: address register written by the previous instruction
	   (8 covers [++Rs], POP and [BP+IM6], 4 the other register-addressed
	   accesses). */
	if ((t->rmem && (p->memw || p->brnt)) || (t->addr & p->wr[0])) n++;
	/* 3: instruction address from a register written just before
	   (GOTO MR / CALL MR); MULS sends Rs to the instruction bus, and the
	   guide's example stalls on a write two instructions back */
	if ((d->kind == K_GOTO_MR || d->kind == K_CALL_MR) && (p->wr[0] & R34)) n++;
	if (d->kind == K_MULS && ((p->wr[0] | p->wr[1]) & RBIT(d->rB))) n++;
	/* 5: MR (R3, R4) read as an operand soon after MUL/MULS.  The
	   guide's example stalls the second instruction after the MUL.
	   ASSUMPTION: the first one stalls as well, and only once. */
	if (p->mac && (t->src & R34)) { n++; p->mac = 0; }
	/* 6: R1-R4 read in the two instructions after a bank change */
	if (p->bank && (t->src & (RBIT(R_R1) | RBIT(R_R2) | R34))) { n++; p->bank = 0; }
	/* 7: 16-bit shifter input or count written just before, or a
	   ROL/ROR (needs C) right after a flag change */
	if (d->kind == K_SHIFT16 &&
	    ((t->src & p->wr[0]) ||
	     ((d->sub == LSFT_ROL || d->sub == LSFT_ROR) && p->flagw)))
		n++;
	return n;
}

/* Base cycles with no wait states [G6.3], notes in parentheses.
   'taken': a taken branch; 'fr_popped': a RETI that restored FR. */
static unsigned base_cycles(const cpu_t *c, const unsp_insn *d, int taken, int fr_popped)
{
	unsigned n;
	switch (d->kind) {
	case K_ALU: case K_EXT:
		switch (d->mode) {
		case M_BP6:   n = d->op == OP_ST ? 1 : 2; break;   /* (j) */
		case M_IND:   n = (d->ind == IND_PREINC && d->op != OP_ST) ? 3 : 2; break; /* (n) */
		case M_IMM16: case M_A16_R: case M_A16_W: n = 2; break;
		default:      n = 1; break;                       /* IM6, Rs, Rs SFT, A6 */
		}
		if (d->ext) n++;                                  /* Ext rows, (j), (n) */
		/* (p): writing PC flushes the pipeline, 2 more cycles */
		if (d->rA == R_PC && d->mode != M_A16_W && d->op != OP_ST &&
		    d->op != OP_CMP && d->op != OP_TEST)
			n += 2;
		return n;
	case K_BRANCH:  return taken ? 4 : 1;                 /* (l) */
	case K_PUSH:    return d->count + 1 + d->ext;         /* (m) */
	case K_POP:
		if (is_reti(d)) return fr_popped ? 7 : 6;         /* (i) */
		/* (m): N+2, N+4 when PC is popped (so RETF = 6) */
		n = d->count + 2 + d->ext;
		if (d->rA + 1 <= R_PC && d->rA + d->count >= R_PC) n += 2;
		return n;
	case K_MUL:     return 1;                             /* (e) */
	case K_MULS: {                                        /* (f) */
		unsigned N = d->count;
		int fir = !(c->fr & FR_FIR);
		/* ASSUMPTION: the operands conflict when both pointers are in
		   the same memory (both below 0x8000, or both in flash); the
		   guide's no-conflict example has one in data and one in
		   program memory */
		int conflict = (c->r[d->rA] < 0x8000) == (c->r[d->rB] < 0x8000);
		if (!conflict) return fir ? 2 * N + 1 : N + 2;
		return fir ? 3 * N : 2 * N + 2;
	}
	case K_CALL:    return 3;
	case K_GOTO:    return 3;
	case K_GOTO_MR: return 2;
	case K_CALL_MR: return 4;
	case K_BREAK:   return 4;
	case K_SHIFT16:                                       /* (h) */
		return (d->sub == LSFT_ASROR || d->sub == LSFT_LSLOR || d->sub == LSFT_LSROR) ? 2 : 1;
	case K_BITOP_AI: return 2;
	/* DS=IM6, DS/FR access, mode switches, DIVS, DIVQ, EXP, NOP and the
	   register and [Rd] bit operations: 1 cycle */
	default:        return 1;
	}
}

/* After an instruction: remember what the stall rules need. */
static void pipe_after(cpu_t *c, const unsp_insn *d, const tinfo_t *t, int taken, int bank_changed)
{
	struct cpu_pipe *p = &c->pipe;
	p->wr[1] = p->wr[0];
	p->wr[0] = t->dst;
	p->memw = t->wmem;
	p->brnt = (uint8_t)(d->kind == K_BRANCH && !taken);
	p->flagw = t->flags;
	if (d->kind == K_MUL || d->kind == K_MULS) p->mac = 2;
	else if (p->mac) p->mac--;
	if (bank_changed) p->bank = 2;
	else if (p->bank) p->bank--;
	/* [GB]: no interrupt is taken right after a Direct16 read or write
	   (for semaphores) or after RETI (at least one instruction of the
	   interrupted program runs) */
	p->nointr = t->nointr;
}

/* ---------------------------------------------------------------- */

static int take_interrupt(cpu_t *c)
{
	int vec = -1, irqn = -1, save_fr;

	if (c->fiq_line && (c->fr & FR_FIQ) && !c->in_fiq) {
		vec = 0xfff6;
	} else if (c->irq_lines && (c->fr & FR_IRQ)) {
		for (int n = 0; n < 8; n++) if (c->irq_lines & (1 << n)) { irqn = n; break; }
		if (c->fr & FR_INE) {
			/* nest mode: only IRQs with priority above PRI */
			int pri = c->fr & FR_PRI_MASK;
			if (irqn >= pri) irqn = -1;
		}
		if (irqn >= 0) vec = 0xfff8 + irqn;
	}
	if (vec < 0) return 0;

	/* Frame: [FR,] PC, SR.  FR is saved only for an IRQ taken with IRQ
	   nesting on; RETI then restores it.  Other interrupts save only PC
	   and SR (unSP Programmer's Guide V1.0: RETI cycle notes and the
	   "RETI (IRQ, FIQ, BRK)" vs "RETI (Nested IRQ ON)" timing rows, which
	   differ by one stack read).  The bank-0 sound IRQ at 0x084653 relies
	   on this: it leaves through a hand-built PC/SR frame. */
	/* FIQ, IRQ and user code each have their own SB (unSP Programmer's
	   Guide V1.0 p.70, p.150): park the interrupted context's SB. */
	c->sb_ctx[sb_context(c)] = (uint16_t)get_sb(c);
	{
		save_fr = (vec != 0xfff6) && (c->fr & FR_INE);
		uint16_t info = (uint16_t)((save_fr ? 1 : 0) | (vec == 0xfff6 ? 2 : 0) |
		                           ((c->fr & (FR_FIQ | FR_IRQ)) << 8));
		if (save_fr) push(c, R_SP, c->fr);
		push(c, R_SP, PC);
		push(c, R_SP, SR);
		if (c->depth < 32) c->frame_info[c->depth] = info;
		c->depth++;
	}
	if (vec == 0xfff6) {
		c->in_fiq = 1;
		c->fr &= ~(FR_FIQ | FR_IRQ);
	} else {
		c->fr &= ~FR_IRQ;
		if (c->fr & FR_INE) c->fr = (c->fr & ~FR_PRI_MASK) | irqn;
	}
	set_sb(c, c->sb_ctx[sb_context(c)]);
	SR &= ~SR_CS_MASK;
	PC = rd(c, vec);
	/* [G1.8] p.56-59: 4 cycles from accepting the request to fetching
	   the handler's first instruction, 5 when FR is pushed too (IRQ
	   with nesting on).  The stack writes and the vector read add their
	   wait cycles in wr/rd. */
	c->cycles += save_fr ? 5 : 4;
	c->pipe.wr[1] = c->pipe.wr[0] = 0;
	c->pipe.memw = 1;
	c->pipe.brnt = c->pipe.flagw = 0;
	return 1;
}

/* Decoded-instruction cache, direct-mapped on the 22-bit PC.  An entry
   is valid only for the code generation it was decoded in; generations
   are unique across all CPUs of the process, so one table serves them
   all.  Flash cannot be written, so a generation stays valid until the
   owner reports a change (cpu_code_changed). */
#define DC_BITS 15
static struct dc_ent { uint32_t pc, gen; unsp_insn d; tinfo_t ti; } dcache[1 << DC_BITS];
static uint32_t dc_next_gen;

void cpu_code_changed(cpu_t *c)
{
	c->code_gen = ++dc_next_gen;
}

static void fetch_decode(cpu_t *c, uint32_t pc, unsp_insn *d)
{
	uint16_t w[3];
	w[0] = c->read(c->ctx, pc);
	w[1] = c->read(c->ctx, (pc + 1) & 0x3fffff);
	/* a third word exists only after the ISA 2.0 prefix */
	w[2] = w[0] == 0xff80 ? c->read(c->ctx, (pc + 2) & 0x3fffff) : 0;
	unsp_decode(pc, w, d);
}

int cpu_step(cpu_t *c)
{
	uint32_t pc = cpu_pc22(c);
	const unsp_insn *dp;
	unsp_insn dl;

	int taken = 0, fr_popped = 0, bank_changed = 0;
	tinfo_t ti;

	if (c->halted) return 0;
	if (!c->pipe.nointr && take_interrupt(c)) return 1;

	if (c->hook && c->hook(c, pc, c->ctx)) { c->halted = 2; return 0; }

	const tinfo_t *cti = NULL;
	if (pc >= 0x8000 && !c->nodcache) {
		struct dc_ent *e = &dcache[pc & ((1 << DC_BITS) - 1)];
		if (!c->code_gen) cpu_code_changed(c);
		if (e->pc != pc || e->gen != c->code_gen) {
			fetch_decode(c, pc, &e->d);
			classify(c, &e->d, &e->ti);
			e->pc = pc;
			e->gen = c->code_gen;
		}
		dp = &e->d;
		/* classify() depends only on the instruction, except for MULS
		   (FR's FIR_MOV bit) */
		if (dp->kind != K_MULS) cti = &e->ti;
	} else {
		fetch_decode(c, pc, &dl);
		dp = &dl;
	}
	c->hist[c->hist_pos++ % CPU_HIST] = pc;
	c->last_pc = pc;
	/* fetch wait cycles: PM per instruction word [GD] */
	if (c->wait)
		for (int i = 0; i < dp->len; i++)
			c->cycles += c->wait(c->ctx, (pc + i) & 0x3fffff, 1);
	if (cti) ti = *cti; else classify(c, dp, &ti);
	c->cycles += stall_cycles(c, dp, &ti);
	set_pc22(c, pc + dp->len);

	switch (dp->kind) {
	case K_INVALID:
		c->unknown_ops++;
		c->halted = 1;
		set_pc22(c, pc);
		return 0;
	case K_ALU:
	case K_EXT:
		exec_data(c, dp);
		break;
	case K_BRANCH: {
		int take = 0;
		uint16_t s = SR;
		int C = !!(s & SR_C), Z = !!(s & SR_Z), S = !!(s & SR_S), N = !!(s & SR_N);
		switch (dp->op) {
		case 0: take = !C; break;
		case 1: take = C; break;
		case 2: take = !S; break;
		case 3: take = S; break;
		case 4: take = !Z; break;
		case 5: take = Z; break;
		case 6: take = !N; break;
		case 7: take = N; break;
		case 8: take = !( !Z && C); break;
		case 9: take = !Z && C; break;
		case 10: take = !( !Z && !S); break;
		case 11: take = !Z && !S; break;
		case 12: take = (N == S); break;
		case 13: take = (N != S); break;
		case 14: take = 1; break;
		}
		if (take) set_pc22(c, dp->target);
		taken = take;
		break;
	}
	case K_PUSH: {
		int sp = dp->rB;
		int hi = dp->rA, lo = dp->rA - dp->count + 1;
		/* out-of-range registers (never encoded by the ROM) push 0 */
		for (int r = hi; r >= lo; r--) push(c, sp, (r >= 0 && r < 16) ? c->r[r] : 0);
		break;
	}
	case K_POP: {
		int sp = dp->rB;
		if (!dp->ext && dp->rA == R_BP && dp->count == 3) {
			/* RETI */
			SR = pop(c, sp);
			PC = pop(c, sp);
			if (c->depth > 0) {
				c->sb_ctx[sb_context(c)] = (uint16_t)get_sb(c);
				uint16_t info = c->depth <= 32 ? c->frame_info[c->depth - 1] : 1;
				c->depth--;
				fr_popped = info & 1;
				if (info & 1) c->fr = pop(c, sp);
				else c->fr = (c->fr & ~(FR_FIQ | FR_IRQ)) | ((info >> 8) & (FR_FIQ | FR_IRQ));
				if (info & 2) c->in_fiq = 0;
				/* back to the interrupted context's own SB; this
				   also wins over the SB field of a popped FR */
				set_sb(c, c->sb_ctx[sb_context(c)]);
			}
			break;
		}
		int lo = dp->rA + 1, hi = dp->rA + dp->count;
		/* an ext POP whose field is R15 would run past r[15]: the
		   words are still popped, but dropped (docs/unsp-isa.md D9) */
		uint16_t last = 0;
		for (int r = lo; r <= hi; r++) {
			last = pop(c, sp);
			if (r < 16) c->r[r] = last;
		}
		if (!(lo <= R_SR && hi >= R_SR)) set_nz(c, last);
		break;
	}
	case K_MUL:
		do_mul(c, c->r[dp->rA], c->r[dp->rB], dp->sub);
		break;
	case K_MULS:
		do_muls(c, dp);
		break;
	case K_CALL:
		push(c, R_SP, PC);
		push(c, R_SP, SR);
		set_pc22(c, dp->target);
		break;
	case K_GOTO:
		set_pc22(c, dp->target);
		break;
	case K_GOTO_MR:
		set_pc22(c, ((uint32_t)c->r[R_R4] << 16) | c->r[R_R3]);
		break;
	case K_CALL_MR:
		push(c, R_SP, PC);
		push(c, R_SP, SR);
		set_pc22(c, ((uint32_t)c->r[R_R4] << 16) | c->r[R_R3]);
		break;
	case K_DS_IMM:
		set_ds(c, dp->imm);
		break;
	case K_DS_ACC:
		if (dp->sub) set_ds(c, c->r[dp->rB]);
		else c->r[dp->rB] = SR >> SR_DS_SHIFT;
		break;
	case K_FR_ACC:
		if (dp->sub) {
			uint16_t v = c->r[dp->rB];
			bank_changed = !(v & FR_BNK) != !(c->fr & FR_BNK);
			set_bank(c, (v & FR_BNK) ? 1 : 0);
			c->fr = v;
		} else c->r[dp->rB] = c->fr;
		break;
	case K_FLAGSET:
		switch (dp->sub) {
		case FS_INT:
			c->fr &= ~(FR_FIQ | FR_IRQ);
			if (dp->arg & 1) c->fr |= FR_IRQ;
			if (dp->arg & 2) c->fr |= FR_FIQ;
			break;
		case FS_FIRMOV:   c->fr = dp->arg ? (c->fr & ~FR_FIR) : (c->fr | FR_FIR); break;
		case FS_FRACTION: c->fr = dp->arg ? (c->fr | FR_FRA) : (c->fr & ~FR_FRA); break;
		case FS_IRQ:      c->fr = dp->arg ? (c->fr | FR_IRQ) : (c->fr & ~FR_IRQ); break;
		case FS_FIQ:      c->fr = dp->arg ? (c->fr | FR_FIQ) : (c->fr & ~FR_FIQ); break;
		case FS_IRQNEST:  c->fr = dp->arg ? (c->fr | FR_INE) : (c->fr & ~FR_INE); break;
		case FS_SECBANK:
			bank_changed = !dp->arg != !(c->fr & FR_BNK);
			set_bank(c, dp->arg);
			break;
		}
		break;
	case K_BREAK:
		push(c, R_SP, PC);
		push(c, R_SP, SR);
		SR &= ~SR_CS_MASK;
		PC = rd(c, 0xfff5);
		break;
	case K_DIVS: do_divs(c); break;
	case K_DIVQ: do_divq(c); break;
	case K_EXP: {
		uint16_t v = c->r[R_R4];
		int n = 0;
		uint16_t s = v & 0x8000;
		for (int i = 14; i >= 0; i--) {
			if (((v >> i) & 1) == (s >> 15)) n++; else break;
		}
		c->r[R_R2] = n;
		break;
	}
	case K_NOP:
		break;
	case K_BITOP_RR:
		c->r[dp->rA] = bitop(c, c->r[dp->rA], dp->sub, c->r[dp->rB]);
		break;
	case K_BITOP_RI:
		c->r[dp->rA] = bitop(c, c->r[dp->rA], dp->sub, dp->imm);
		break;
	case K_BITOP_MR:
	case K_BITOP_MI: {
		uint32_t ea = (dp->ds ? ds_page(c) : 0) | c->r[dp->rA];
		int bit = (dp->kind == K_BITOP_MR) ? c->r[dp->rB] : dp->imm;
		uint16_t v = bitop(c, rd(c, ea), dp->sub, bit);
		if (dp->sub != BIT_TSTB) wr(c, ea, v);
		break;
	}
	case K_BITOP_AI: {
		uint32_t ea = (dp->ds ? ds_page(c) : 0) | dp->imm;
		uint16_t v = bitop(c, rd(c, ea), dp->sub, dp->arg);
		if (dp->sub != BIT_TSTB) wr(c, ea, v);
		break;
	}
	case K_SHIFT16:
		do_shift16(c, dp);
		break;
	}
	c->cycles += base_cycles(c, dp, taken, fr_popped);
	pipe_after(c, dp, &ti, taken, bank_changed);
	return 1;
}

/* Idle-loop skipping.
 *
 * Programs spend most of a frame in short loops that poll RAM until an
 * interrupt handler changes it (the menu's frame wait at 0x0A6E71 in
 * bank 0 runs about 60,000 times a frame).  Within one cpu_run_until
 * call nothing outside the CPU changes: the SoC updates the interrupt
 * lines, the SPU and the PPU only between calls.  So when an iteration
 * of a loop wrote nothing, read no I/O register and brought the CPU
 * back to exactly the state it started in (cycle counter aside), every
 * further iteration up to `end` would do the same, and they can be
 * skipped by advancing the cycle counter by whole iterations.  The
 * last, partial iteration still runs instruction by instruction, so
 * the result is the same as stepping every instruction.
 *
 * A loop is recognised at a backward jump or branch: its target is the
 * anchor, and the CPU state is compared at successive arrivals there. */
struct cpu_snap {
	uint16_t r[16], fr, shadow[5], sb_ctx[3];
	int depth, in_fiq, halted;
	uint16_t irq_lines;
	int fiq_line;
	struct cpu_pipe pipe;
};

static void take_snap(const cpu_t *c, struct cpu_snap *s)
{
	memset(s, 0, sizeof(*s));
	memcpy(s->r, c->r, sizeof(s->r));
	s->fr = c->fr;
	memcpy(s->shadow, c->shadow, sizeof(s->shadow));
	memcpy(s->sb_ctx, c->sb_ctx, sizeof(s->sb_ctx));
	s->depth = c->depth;
	s->in_fiq = c->in_fiq;
	s->halted = c->halted;
	s->irq_lines = c->irq_lines;
	s->fiq_line = c->fiq_line;
	s->pipe = c->pipe;
}

void cpu_run_until(cpu_t *c, uint64_t end)
{
	if (c->noskip || c->nodcache || c->hook) {
		while (c->cycles < end && !c->halted)
			cpu_step(c);
		return;
	}
	uint32_t anchor = 0xffffffff, anchor_fx = 0;
	uint64_t anchor_cycles = 0;
	struct cpu_snap snap, now;
	while (c->cycles < end && !c->halted) {
		uint32_t from = cpu_pc22(c);
		cpu_step(c);
		uint32_t to = cpu_pc22(c);
		if (to >= from) continue;
		if (to == anchor && c->fx == anchor_fx) {
			take_snap(c, &now);
			if (!memcmp(&now, &snap, sizeof(now))) {
				uint64_t per = c->cycles - anchor_cycles;
				if (per && c->cycles < end) {
					uint64_t n = (end - 1 - c->cycles) / per;
					c->cycles += n * per;
				}
			} else memcpy(&snap, &now, sizeof(now));
		} else {
			anchor = to;
			take_snap(c, &snap);
		}
		anchor_fx = c->fx;
		anchor_cycles = c->cycles;
	}
}

void cpu_run(cpu_t *c, uint64_t cycles)
{
	cpu_run_until(c, c->cycles + cycles);
}

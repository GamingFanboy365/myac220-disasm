/*
 * unsp.c - u'nSP instruction decoder and formatter.  CC0 1.0.
 * See unsp.h and docs/unsp-isa.md.
 */
#include <stdio.h>
#include <string.h>
#include "unsp.h"

const char *const unsp_regname[16] = {
	"SP", "R1", "R2", "R3", "R4", "BP", "SR", "PC",
	"R8", "R9", "R10", "R11", "R12", "R13", "R14", "R15"
};

const char *const unsp_condname[16] = {
	"JCC", "JCS", "JSC", "JSS", "JNE", "JE", "JPL", "JMI",
	"JBE", "JA", "JLE", "JG", "JVC", "JVS", "JMP", "J??"
};

static uint32_t addr22(uint32_t a) { return a & 0x3fffff; }

/* decode a data operation in the base (non-extended) encoding */
static void decode_alu(const uint16_t *w, unsp_insn *d)
{
	int op0 = w[0] >> 12, opA = (w[0] >> 9) & 7, op1 = (w[0] >> 6) & 7;
	int opN = (w[0] >> 3) & 7, opB = w[0] & 7;

	d->op = op0;
	d->rA = opA;
	d->rB = opB;
	d->kind = K_ALU;

	switch (op1) {
	case 0: d->mode = M_BP6;  d->imm = w[0] & 0x3f; break;
	case 1: d->mode = M_IMM6; d->imm = w[0] & 0x3f;
		if (op0 == OP_ST) d->kind = K_INVALID;
		break;
	case 2:
		if (op0 == OP_LD)      { d->kind = K_POP;  d->count = opN; }
		else if (op0 == OP_ST) { d->kind = K_PUSH; d->count = opN; }
		else d->kind = K_INVALID;
		break;
	case 3:
		d->mode = M_IND;
		d->ds = (opN >> 2) & 1;
		d->ind = opN & 3;
		break;
	case 4:
		switch (opN) {
		case 0: d->mode = M_REG; break;
		case 1: d->mode = M_IMM16; d->imm = w[1]; d->len = 2;
			if (op0 == OP_ST) d->kind = K_INVALID;
			break;
		case 2: d->mode = M_A16_R; d->imm = w[1]; d->len = 2; break;
		case 3: d->mode = M_A16_W; d->imm = w[1]; d->len = 2; break;
		default: d->mode = M_SFT; d->sft = SFT_ASR; d->nsft = (opN & 3) + 1; break;
		}
		break;
	case 5:
		d->mode = M_SFT; d->sft = (opN & 4) ? SFT_LSR : SFT_LSL;
		d->nsft = (opN & 3) + 1;
		break;
	case 6:
		d->mode = M_SFT; d->sft = (opN & 4) ? SFT_ROR : SFT_ROL;
		d->nsft = (opN & 3) + 1;
		break;
	case 7: d->mode = M_DIR6; d->imm = w[0] & 0x3f; break;
	}

	if (d->kind == K_ALU) {
		/* a data op that writes PC is an indirect jump */
		int writes_pc;
		if (op0 == OP_ST || op0 == OP_CMP || op0 == OP_TEST)
			writes_pc = 0;
		else
			writes_pc = (d->mode == M_A16_W) ? 0 : (opA == R_PC);
		if (writes_pc) d->flow = F_INDIRECT;
		/* ld pc, imm16 is the near "goto" */
		if (writes_pc && op0 == OP_LD && d->mode == M_IMM16) {
			d->flow = F_JUMP;
			d->target = 0; /* filled in by caller (needs CS) */
		}
	}
	if (d->kind == K_POP) {
		/* registers popped are opA+1 .. opA+count */
		int hi = opA + d->count;
		if (opA == R_BP && d->count == 3) d->flow = F_RETURN; /* RETI: SR, PC, FR */
		else if (d->count == 0 || hi > 7) d->kind = K_INVALID;
		else if (hi == 7) d->flow = F_RETURN;
	}
	if (d->kind == K_PUSH) {
		/* registers pushed are opA-count+1 .. opA */
		if (d->count == 0 || opA - d->count + 1 < 0) d->kind = K_INVALID;
	}
}

/* 0xE group: bit ops, 16-bit shifts, unsigned multiplies */
static void decode_e(const uint16_t *w, unsp_insn *d)
{
	int opA = (w[0] >> 9) & 7, op1 = (w[0] >> 6) & 7;
	int opN = (w[0] >> 3) & 7, opB = w[0] & 7;

	d->rA = opA;
	d->rB = opB;
	switch (op1) {
	case 0:
		if (opN == 1) { d->kind = K_MUL; d->sub = MUL_UU; }
		else if (!(opN & 1)) { d->kind = K_BITOP_RR; d->sub = opN >> 1; }
		break;
	case 1:
		d->kind = K_BITOP_RI; d->sub = (w[0] >> 4) & 3; d->imm = w[0] & 15;
		break;
	case 2: case 3:
		d->kind = K_MULS; d->sub = MUL_UU;
		d->count = (w[0] >> 3) & 15; if (!d->count) d->count = 16;
		break;
	case 4: case 5:
		if (w[0] & 8) {
			d->kind = K_SHIFT16; d->sub = (w[0] >> 4) & 7;
		} else {
			d->kind = K_BITOP_MR; d->ds = (w[0] >> 6) & 1;
			d->sub = (w[0] >> 4) & 3;
		}
		break;
	case 6: case 7:
		d->kind = K_BITOP_MI; d->ds = (w[0] >> 6) & 1;
		d->sub = (w[0] >> 4) & 3; d->imm = w[0] & 15;
		break;
	}
}

/* 0xF group: control, multiplies, misc */
static void decode_f(uint32_t pc, const uint16_t *w, unsp_insn *d)
{
	int opA = (w[0] >> 9) & 7, op1 = (w[0] >> 6) & 7;
	int opN = (w[0] >> 3) & 7, opB = w[0] & 7;
	int imm6 = w[0] & 0x3f;

	d->rA = opA;
	d->rB = opB;
	switch (op1) {
	case 0:
		if (opA == 7) { d->kind = K_DS_IMM; d->imm = imm6; }
		else if (opN == 1) { d->kind = K_MUL; d->sub = MUL_US; }
		else if (opN == 4 || opN == 5) { d->kind = K_DS_ACC; d->sub = opN & 1; }
		else if (opN == 6 || opN == 7) { d->kind = K_FR_ACC; d->sub = opN & 1; }
		break;
	case 1:
		if (!(opA & 1)) {
			d->kind = K_CALL; d->len = 2;
			d->target = ((uint32_t)imm6 << 16) | w[1];
			d->flow = F_CALL;
		} else {
			d->kind = K_BITOP_AI; d->len = 2;
			d->ds = (w[0] >> 10) & 1;
			d->sub = (w[0] >> 4) & 3; d->arg = w[0] & 15;
			d->imm = w[1];
		}
		break;
	case 2: case 3:
		if (opA == 7) {
			if (op1 == 2) {
				d->kind = K_GOTO; d->len = 2;
				d->target = ((uint32_t)imm6 << 16) | w[1];
				d->flow = F_JUMP;
			} else {
				d->kind = K_GOTO_MR; d->flow = F_INDIRECT;
			}
		} else {
			d->kind = K_MULS; d->sub = MUL_US;
			d->count = (w[0] >> 3) & 15; if (!d->count) d->count = 16;
		}
		break;
	case 4:
		if (opN == 1) { d->kind = K_MUL; d->sub = MUL_SS; }
		break;
	case 5:
		if (!(imm6 & 0x20)) {
			int v = imm6 & 0x1f;
			d->kind = K_FLAGSET;
			if (v <= 3)              { d->sub = FS_INT;      d->arg = v; }
			else if (v <= 5)         { d->sub = FS_FIRMOV;   d->arg = !(v & 1); }
			else if (v <= 7)         { d->sub = FS_FRACTION; d->arg = v & 1; }
			else if (v <= 9)         { d->sub = FS_IRQ;      d->arg = v & 1; }
			else if (v <= 11)        { d->sub = FS_SECBANK;  d->arg = v & 1; }
			else if (v == 12 || v == 14) { d->sub = FS_FIQ;  d->arg = (v >> 1) & 1; }
			else if (v == 13 || v == 15) { d->sub = FS_IRQNEST; d->arg = (v >> 1) & 1; }
			else d->kind = K_INVALID;
		} else {
			switch (imm6 & 7) {
			case 0: d->kind = K_BREAK; d->flow = F_STOP; break;
			case 1: d->kind = K_CALL_MR; d->flow = F_INDCALL; break;
			case 2: d->kind = K_DIVS; break;
			case 3: d->kind = K_DIVQ; break;
			case 4: d->kind = K_EXP; break;
			case 5: d->kind = K_NOP; break;
			}
		}
		break;
	case 6: case 7:
		d->kind = K_MULS; d->sub = MUL_SS;
		d->count = (w[0] >> 3) & 15; if (!d->count) d->count = 16;
		break;
	}
	(void)pc;
}

/* ISA 2.0 extended instruction (after the 0xff80 prefix) */
static void decode_ext(const uint16_t *w, unsp_insn *d)
{
	uint16_t e = w[1];
	int op1 = (e >> 6) & 7, b54 = (e >> 4) & 3;

	d->ext = 1;
	d->len = 2;
	d->op = e >> 12;
	d->kind = K_EXT;

	switch (op1) {
	case 0: case 4:
		if (b54 == 0) {
			d->mode = M_REG;
			d->rA = ((e >> 9) & 7) | (((e >> 8) & 1) << 3);
			d->rB = e & 15;
		} else if (b54 == 2 && op1 == 0) {
			d->kind = (e & 0x8000) ? K_PUSH : K_POP;
			d->count = (e >> 12) & 7;
			d->rA = 8 + ((e >> 9) & 7);
			d->rB = e & 15;
			if (d->count == 0) d->kind = K_INVALID;
			return;
		} else d->kind = K_INVALID;
		break;
	case 1: case 5:
		d->rA = ((e >> 9) & 7) | (((e >> 8) & 1) << 3);
		d->rB = e & 15;
		d->imm = w[2];
		d->len = 3;
		if (b54 == 0) d->mode = M_IMM16;
		else if (b54 == 2) d->mode = M_A16_R;
		else if (b54 == 3) d->mode = M_A16_W;
		else d->kind = K_INVALID;
		break;
	case 2:
		d->mode = M_IND;
		d->rA = 8 + ((e >> 9) & 7);
		d->rB = 8 + (e & 7);
		d->ds = (e >> 5) & 1;
		d->ind = (e >> 3) & 3;
		break;
	case 3:
		d->mode = M_BP6; d->rA = 8 + ((e >> 9) & 7); d->imm = e & 0x3f; break;
	case 6:
		d->mode = M_IMM6; d->rA = 8 + ((e >> 9) & 7); d->imm = e & 0x3f; break;
	case 7:
		d->mode = M_DIR6; d->rA = 8 + ((e >> 9) & 7); d->imm = e & 0x3f; break;
	}
	if (d->op == 5 || d->op == 7 || d->op == 14 || d->op == 15)
		d->kind = K_INVALID;
	if (d->kind == K_EXT && d->op == OP_ST &&
	    (d->mode == M_IMM6 || d->mode == M_IMM16))
		d->kind = K_INVALID;
	if (d->kind == K_EXT && d->rA == R_PC && d->mode != M_A16_W &&
	    d->op != OP_ST && d->op != OP_CMP && d->op != OP_TEST)
		d->flow = F_INDIRECT;
}

void unsp_decode(uint32_t pc, const uint16_t w[3], unsp_insn *d)
{
	int op0 = w[0] >> 12, opA = (w[0] >> 9) & 7, op1 = (w[0] >> 6) & 7;

	memset(d, 0, sizeof(*d));
	d->w[0] = w[0]; d->w[1] = w[1]; d->w[2] = w[2];
	d->len = 1;
	d->flow = F_NORMAL;

	if (w[0] == 0xff80) {
		decode_ext(w, d);
	} else if (op0 != 15 && opA == 7 && op1 < 2) {
		/* relative branch: target = pc+1 +/- imm6 */
		int off = w[0] & 0x3f;
		d->kind = K_BRANCH;
		d->op = op0;
		d->imm = off;
		d->target = addr22(pc + 1 + (op1 ? -off : off));
		d->flow = (op0 == 14) ? F_JUMP : F_BRANCH;
		if (op0 == 15) d->kind = K_INVALID;
	} else if (op0 == 15) {
		decode_f(pc, w, d);
	} else if (op0 == 14) {
		decode_e(w, d);
	} else if (op0 == 5 || op0 == 7) {
		d->kind = K_INVALID;
	} else {
		decode_alu(w, d);
		if (d->flow == F_JUMP && d->kind == K_ALU)
			d->target = (pc & 0x3f0000) | d->imm;
	}

	if (d->kind == K_INVALID) {
		d->len = 1;
		d->flow = F_STOP;
	}
}

/* ------------------------------------------------------------------ */
/* text output                                                        */

static const char *const alu_sym[16] = {
	"+=", "+=", "-=", "-=", "", "", "=-", "",
	"^=", "=", "|=", "&=", "", "=", "", ""
};
static const char *const alu_bin[16] = {
	"+", "+", "-", "-", "-", "", "", "",
	"^", "", "|", "&", "&", "", "", ""
};
static const char *const sft_name[6] = { "", "ASR", "LSL", "LSR", "ROL", "ROR" };
static const char *const lsft_name[8] = {
	"ASR", "ASROR", "LSL", "LSLOR", "LSR", "LSROR", "ROL", "ROR"
};
static const char *const bit_name[4] = { "TSTB", "SETB", "CLRB", "INVB" };
static const char *const mul_name[4] = { "uu", "", "us", "ss" };

static void fmt_addr(char *o, size_t n, uint32_t a, int wide,
		     unsp_labeler lab, void *ctx)
{
	const char *s = lab ? lab(a, ctx) : NULL;
	if (s) snprintf(o, n, "%s", s);
	else if (wide) snprintf(o, n, "0x%06X", a);
	else snprintf(o, n, "0x%04X", a);
}

/* the "B" operand of a data op, as text */
static void fmt_operand(const unsp_insn *d, char *o, size_t n,
			unsp_labeler lab, void *ctx)
{
	char a[48];
	static const char *const pre[4] = { "", "", "", "++" };
	static const char *const post[4] = { "", "--", "++", "" };
	switch (d->mode) {
	case M_BP6:  snprintf(o, n, "[BP+%u]", d->imm); break;
	case M_IMM6: snprintf(o, n, "0x%02X", d->imm); break;
	case M_IND:
		snprintf(o, n, "%s[%s%s%s]", d->ds ? "D:" : "", pre[d->ind],
			 unsp_regname[d->rB], post[d->ind]);
		break;
	case M_REG:  snprintf(o, n, "%s", unsp_regname[d->rB]); break;
	case M_IMM16: snprintf(o, n, "0x%04X", d->imm); break;
	case M_A16_R: case M_A16_W:
		fmt_addr(a, sizeof a, d->imm, 0, lab, ctx);
		snprintf(o, n, "[%s]", a);
		break;
	case M_SFT:
		snprintf(o, n, "%s %s %d", unsp_regname[d->rB], sft_name[d->sft], d->nsft);
		break;
	case M_DIR6: snprintf(o, n, "[0x%02X]", d->imm); break;
	}
}

static void fmt_data(const unsp_insn *d, char *buf, unsp_labeler lab, void *ctx)
{
	char b[64], a[48];
	const char *rA = unsp_regname[d->rA];
	const char *rB = unsp_regname[d->rB];
	int op = d->op;

	fmt_operand(d, b, sizeof b, lab, ctx);

	if (d->mode == M_IMM16 || d->mode == M_A16_R) {
		/* rA = rB op C */
		if (op == OP_LD)       sprintf(buf, "%s = %s", rA, b);
		else if (op == OP_ST)  sprintf(buf, "%s = %s", b, rA);
		else if (op == OP_NEG) sprintf(buf, "%s = -%s", rA, b);
		else if (op == OP_CMP) sprintf(buf, "CMP %s, %s", rB, b);
		else if (op == OP_TEST) sprintf(buf, "TEST %s, %s", rB, b);
		else sprintf(buf, "%s = %s %s %s%s", rA, rB, alu_bin[op], b,
			     (op == OP_ADC || op == OP_SBC) ? ", carry" : "");
		return;
	}
	if (d->mode == M_A16_W) {
		/* [A16] = rA op rB  (B operand is rB, A is rA) */
		fmt_addr(a, sizeof a, d->imm, 0, lab, ctx);
		if (op == OP_ST)       sprintf(buf, "[%s] = %s", a, rA);
		else if (op == OP_LD)  sprintf(buf, "[%s] = %s", a, rA);
		else if (op == OP_NEG) sprintf(buf, "[%s] = -%s", a, rA);
		else if (op == OP_CMP) sprintf(buf, "CMP %s, %s", rB, rA);
		else if (op == OP_TEST) sprintf(buf, "TEST %s, %s", rB, rA);
		else sprintf(buf, "[%s] = %s %s %s%s", a, rB, alu_bin[op], rA,
			     (op == OP_ADC || op == OP_SBC) ? ", carry" : "");
		return;
	}
	switch (op) {
	case OP_CMP:  sprintf(buf, "CMP %s, %s", rA, b); break;
	case OP_TEST: sprintf(buf, "TEST %s, %s", rA, b); break;
	case OP_ST:   sprintf(buf, "%s = %s", b, rA); break;
	case OP_LD:   sprintf(buf, "%s = %s", rA, b); break;
	case OP_NEG:  sprintf(buf, "%s = -%s", rA, b); break;
	case OP_ADC: case OP_SBC:
		sprintf(buf, "%s %s %s, carry", rA, alu_sym[op], b); break;
	default:      sprintf(buf, "%s %s %s", rA, alu_sym[op], b); break;
	}
}

void unsp_format(const unsp_insn *d, char *buf, unsp_labeler lab, void *ctx)
{
	char a[48];
	static const char *const ind_s[4] = { "", "--", "++", "" };

	switch (d->kind) {
	case K_INVALID:
		sprintf(buf, ".DW 0x%04X", d->w[0]);
		break;
	case K_ALU:
	case K_EXT:
		fmt_data(d, buf, lab, ctx);
		break;
	case K_BRANCH:
		fmt_addr(a, sizeof a, d->target, 1, lab, ctx);
		sprintf(buf, "%s %s", unsp_condname[d->op], a);
		break;
	case K_PUSH:
	case K_POP: {
		int lo, hi;
		if (d->ext) { hi = d->rA; lo = d->rA - d->count + 1;
			if (d->kind == K_POP) { lo = d->rA + 1; hi = d->rA + d->count; } }
		else if (d->kind == K_PUSH) { hi = d->rA; lo = d->rA - d->count + 1; }
		else { lo = d->rA + 1; hi = d->rA + d->count; }
		/* RETF/RETI pop from the stack; the same pops through another
		   register (e.g. 0x9A93, POP SR, PC FROM [R3]) are far jumps
		   through a {SR, PC} descriptor and print as plain POPs */
		if (!d->ext && d->kind == K_POP && lo == R_SR && hi == R_PC && d->rB == R_SP) {
			strcpy(buf, "RETF"); break;
		}
		if (!d->ext && d->kind == K_POP && d->rA == R_BP && d->count == 3 && d->rB == R_SP) {
			strcpy(buf, "RETI"); break;
		}
		if (lo < 0) lo = 0;
		if (hi > 15) hi = 15;
		if (lo == hi)
			sprintf(buf, "%s %s %s [%s]", d->kind == K_PUSH ? "PUSH" : "POP",
				unsp_regname[lo], d->kind == K_PUSH ? "TO" : "FROM",
				unsp_regname[d->rB]);
		else
			sprintf(buf, "%s %s, %s %s [%s]", d->kind == K_PUSH ? "PUSH" : "POP",
				unsp_regname[lo], unsp_regname[hi],
				d->kind == K_PUSH ? "TO" : "FROM", unsp_regname[d->rB]);
		break;
	}
	case K_MUL:
		/* signed x signed is the default form and takes no suffix */
		sprintf(buf, "MR = %s * %s%s%s", unsp_regname[d->rA], unsp_regname[d->rB],
			d->sub == MUL_SS ? "" : ", ", d->sub == MUL_SS ? "" : mul_name[d->sub]);
		break;
	case K_MULS:
		sprintf(buf, "MR = [%s] * [%s], %s, %d", unsp_regname[d->rA],
			unsp_regname[d->rB], mul_name[d->sub], d->count);
		break;
	case K_CALL:
		fmt_addr(a, sizeof a, d->target, 1, lab, ctx);
		sprintf(buf, "CALL %s", a);
		break;
	case K_GOTO:
		fmt_addr(a, sizeof a, d->target, 1, lab, ctx);
		sprintf(buf, "GOTO %s", a);
		break;
	case K_GOTO_MR: strcpy(buf, "GOTO MR"); break;
	case K_CALL_MR: strcpy(buf, "CALL MR"); break;
	case K_DS_IMM:  sprintf(buf, "DS = 0x%02X", d->imm); break;
	case K_DS_ACC:
		if (d->sub) sprintf(buf, "DS = %s", unsp_regname[d->rB]);
		else        sprintf(buf, "%s = DS", unsp_regname[d->rB]);
		break;
	case K_FR_ACC:
		if (d->sub) sprintf(buf, "FR = %s", unsp_regname[d->rB]);
		else        sprintf(buf, "%s = FR", unsp_regname[d->rB]);
		break;
	case K_FLAGSET: {
		static const char *const ints[4] = { "INT OFF", "INT IRQ", "INT FIQ", "INT FIQ,IRQ" };
		static const char *const names[7] = { "", "FIR_MOV", "FRACTION", "IRQ", "SECBANK", "FIQ", "IRQNEST" };
		if (d->sub == FS_INT) strcpy(buf, ints[d->arg]);
		else sprintf(buf, "%s %s", names[d->sub], d->arg ? "ON" : "OFF");
		break;
	}
	case K_BREAK: strcpy(buf, "BREAK"); break;
	case K_DIVS:  strcpy(buf, "DIVS MR, R2"); break;
	case K_DIVQ:  strcpy(buf, "DIVQ MR, R2"); break;
	case K_EXP:   strcpy(buf, "R2 = EXP R4"); break;
	case K_NOP:   strcpy(buf, "NOP"); break;
	case K_BITOP_RR:
		sprintf(buf, "%s %s, %s", bit_name[d->sub], unsp_regname[d->rA], unsp_regname[d->rB]);
		break;
	case K_BITOP_RI:
		sprintf(buf, "%s %s, %u", bit_name[d->sub], unsp_regname[d->rA], d->imm);
		break;
	case K_BITOP_MR:
		sprintf(buf, "%s %s[%s], %s", bit_name[d->sub], d->ds ? "D:" : "",
			unsp_regname[d->rA], unsp_regname[d->rB]);
		break;
	case K_BITOP_MI:
		sprintf(buf, "%s %s[%s], %u", bit_name[d->sub], d->ds ? "D:" : "",
			unsp_regname[d->rA], d->imm);
		break;
	case K_BITOP_AI:
		fmt_addr(a, sizeof a, d->imm, 0, lab, ctx);
		sprintf(buf, "%s %s[%s], %d", bit_name[d->sub], d->ds ? "D:" : "", a, d->arg);
		break;
	case K_SHIFT16:
		if (d->sub == LSFT_ASROR || d->sub == LSFT_LSLOR || d->sub == LSFT_LSROR)
			sprintf(buf, "MR |= %s %s %s", unsp_regname[d->rA],
				lsft_name[d->sub] , unsp_regname[d->rB]);
		else
			sprintf(buf, "%s = %s %s %s", unsp_regname[d->rA], unsp_regname[d->rA],
				lsft_name[d->sub], unsp_regname[d->rB]);
		/* strip the "OR" suffix in the MR |= form */
		{
			char *p = strstr(buf, "OR ");
			if (p && strncmp(buf, "MR |=", 5) == 0) memmove(p, p + 2, strlen(p + 2) + 1);
		}
		break;
	}
	(void)ind_s;
}

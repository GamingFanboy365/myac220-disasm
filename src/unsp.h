/*
 * unsp.h - instruction decoder for the GeneralPlus / Sunplus u'nSP CPU.
 *
 * Written from scratch for this project; released under CC0 1.0 (see
 * LICENSE).  Encodings follow GeneralPlus' public "u'nSP Instruction
 * Set Summary" (V1.1) and "unSP Programmer's Guide" (V1.0), and were
 * checked against the code in the My Arcade Go Gamer Portable ROM.
 * See docs/unsp-isa.md for the notes behind each decision.
 *
 * The same decoder drives both the disassembler and the emulator so
 * that the two can never disagree about what a word means.
 */
#ifndef UNSP_H
#define UNSP_H

#include <stdint.h>

/* register numbers in 3-bit operand fields; 8..15 are the ISA 2.0
   extended registers R8..R15 */
enum { R_SP = 0, R_R1, R_R2, R_R3, R_R4, R_BP, R_SR, R_PC };

/* status register (R6) */
#define SR_CS_MASK  0x003f
#define SR_C        0x0040
#define SR_S        0x0080
#define SR_Z        0x0100
#define SR_N        0x0200
#define SR_DS_SHIFT 10

/* flag register FR (ISA 1.2+) */
#define FR_PRI_MASK 0x000f
#define FR_INE      0x0010
#define FR_IRQ      0x0020
#define FR_FIQ      0x0040
#define FR_SB_SHIFT 7
#define FR_SB_MASK  0x0780
#define FR_FIR      0x0800
#define FR_FRA      0x1000
#define FR_BNK      0x2000
#define FR_AQ       0x4000

typedef enum {
	K_INVALID = 0,
	K_ALU,        /* data op with one of the addressing modes          */
	K_BRANCH,     /* Jcc / JMP, PC +/- imm6                            */
	K_PUSH,       /* push rH..rL to [rS]                               */
	K_POP,        /* pop rL..rH from [rS]; retf / reti are pops        */
	K_MUL,        /* mr = rA * rB {us,ss,uu}                           */
	K_MULS,       /* mr = [rA] * [rB] {us,ss,uu}, n  (multiply-acc)    */
	K_CALL,       /* call A22                                          */
	K_GOTO,       /* goto A22                                          */
	K_GOTO_MR,    /* goto mr                                           */
	K_CALL_MR,    /* call mr                                           */
	K_DS_IMM,     /* ds = imm6                                         */
	K_DS_ACC,     /* rB = ds / ds = rB    (sub = W)                    */
	K_FR_ACC,     /* rB = fr / fr = rB    (sub = W)                    */
	K_FLAGSET,    /* int / irq / fiq / fir_mov / fraction / secbank /
	                 irqnest                                           */
	K_BREAK,
	K_DIVS,
	K_DIVQ,
	K_EXP,
	K_NOP,
	K_BITOP_RR,   /* bitop rA, rB                                      */
	K_BITOP_RI,   /* bitop rA, imm4                                    */
	K_BITOP_MR,   /* bitop {D:}[rA], rB                                */
	K_BITOP_MI,   /* bitop {D:}[rA], imm4                              */
	K_BITOP_AI,   /* bitop {D:}[A16], imm4                             */
	K_SHIFT16,    /* rA = rA lsft rB (16-bit multi-bit shift)          */
	K_EXT,        /* 0xff80 prefixed ISA 2.0 instruction               */
} unsp_kind;

/* data operations (op0 field) */
enum {
	OP_ADD = 0, OP_ADC = 1, OP_SUB = 2, OP_SBC = 3, OP_CMP = 4,
	OP_NEG = 6, OP_XOR = 8, OP_LD = 9, OP_OR = 10, OP_AND = 11,
	OP_TEST = 12, OP_ST = 13
};

/* addressing modes for K_ALU (and for K_EXT data ops) */
typedef enum {
	M_BP6,      /* rA op= [BP+imm6]                             */
	M_IMM6,     /* rA op= imm6                                  */
	M_IND,      /* rA op= {D:}[rB@]                             */
	M_REG,      /* rA op= rB                                    */
	M_IMM16,    /* rA = rB op imm16                             */
	M_A16_R,    /* rA = rB op [A16]                             */
	M_A16_W,    /* [A16] = rA op rB                             */
	M_SFT,      /* rA op= rB {asr,lsl,lsr,rol,ror} n            */
	M_DIR6,     /* rA op= [A6]                                  */
} unsp_mode;

enum { IND_PLAIN = 0, IND_POSTDEC = 1, IND_POSTINC = 2, IND_PREINC = 3 };

/* barrel shift kinds in M_SFT (from the ISA summary's SFT field) */
enum { SFT_ASR = 1, SFT_LSL = 2, SFT_LSR = 3, SFT_ROL = 4, SFT_ROR = 5 };

/* 16-bit shifter kinds for K_SHIFT16 */
enum { LSFT_ASR = 0, LSFT_ASROR, LSFT_LSL, LSFT_LSLOR, LSFT_LSR,
       LSFT_LSROR, LSFT_ROL, LSFT_ROR };

/* bit operations */
enum { BIT_TSTB = 0, BIT_SETB, BIT_CLRB, BIT_INVB };

/* multiply signedness */
enum { MUL_UU = 0, MUL_US = 2, MUL_SS = 3 };

/* K_FLAGSET sub-operations (sub field) */
enum {
	FS_INT = 0,     /* arg = FIQ<<1 | IRQ */
	FS_FIRMOV,      /* arg = 1 -> on      */
	FS_FRACTION,    /* arg = 1 -> on      */
	FS_IRQ,         /* arg = 1 -> on      */
	FS_SECBANK,     /* arg = 1 -> on      */
	FS_FIQ,         /* arg = 1 -> on      */
	FS_IRQNEST,     /* arg = 1 -> on      */
};

typedef enum {
	F_NORMAL = 0,  /* falls through                         */
	F_BRANCH,      /* conditional: falls through + target   */
	F_JUMP,        /* unconditional to known target         */
	F_CALL,        /* call to known target, then returns    */
	F_RETURN,      /* retf / reti                           */
	F_INDIRECT,    /* pc written with a run-time value      */
	F_INDCALL,     /* call through a run-time value         */
	F_STOP,        /* invalid / break                       */
} unsp_flow;

typedef struct {
	uint16_t w[3];
	int len;            /* 1..3 words                                 */
	unsp_kind kind;
	int ext;            /* 1 if the 0xff80 prefix was present         */
	int op;             /* data operation (OP_xxx), cond for branches */
	int rA, rB;         /* register numbers, 0..15                    */
	unsp_mode mode;
	int ind;            /* IND_xxx for M_IND                          */
	int ds;             /* D: prefix                                  */
	int sft, nsft;      /* barrel shift kind / amount (1..4)          */
	int sub, arg;       /* misc                                       */
	int count;          /* push/pop register count, muls size         */
	uint16_t imm;       /* imm6 / imm16 / A6 / A16 / bit offset       */
	unsp_flow flow;
	uint32_t target;    /* 22-bit target for branch/jump/call         */
} unsp_insn;

/* decode the instruction at 22-bit word address pc.  w[0..2] are the
   word at pc and the two words after it. */
void unsp_decode(uint32_t pc, const uint16_t w[3], unsp_insn *d);

/* render as text.  buf must hold at least 96 chars.  lab may be NULL;
   otherwise it may return a symbol for an address (or NULL). */
typedef const char *(*unsp_labeler)(uint32_t addr, void *ctx);
void unsp_format(const unsp_insn *d, char *buf, unsp_labeler lab, void *ctx);

extern const char *const unsp_regname[16];
extern const char *const unsp_condname[16];

#endif

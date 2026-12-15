/*
 * cpu.h - u'nSP 2.0 interpreter.  CC0 1.0.
 */
#ifndef CPU_H
#define CPU_H

#include <stdint.h>
#include "unsp.h"

typedef struct cpu cpu_t;

struct cpu {
	uint16_t r[16];      /* SP R1 R2 R3 R4 BP SR PC R8..R15            */
	uint16_t fr;         /* flag register                              */
	uint16_t shadow[5];  /* second register bank for R1..R4 (1..4)     */
	int depth;           /* interrupt nesting depth (for RETI)         */
	/* per nesting level: bit 0 = FR was pushed, bit 1 = FIQ, bits 8+ =
	   FIQ/IRQ enable bits to restore when FR was not pushed */
	uint16_t frame_info[32];
	int in_fiq;
	/* shift buffer of each context: 0 = user, 1 = IRQ, 2 = FIQ.  The
	   live SB is the one in fr; the entry for the running context is
	   only brought up to date when the context changes. */
	uint16_t sb_ctx[3];
	uint64_t cycles;     /* CPU clock cycles since power-on (see cpu.c,
	                        "Cycle counts")                            */
	int halted;          /* stopped on an invalid opcode / break       */

	uint16_t irq_lines;  /* bit n = IRQn requested (level)             */
	int fiq_line;

	/* bus */
	void *ctx;
	uint16_t (*read)(void *ctx, uint32_t addr);
	void (*write)(void *ctx, uint32_t addr, uint16_t data);
	/* optional: wait cycles the bus adds to one access of addr (the
	   PM and DM terms of the unSP Programmer's Guide, Appendix D);
	   fetch = 1 for an instruction word, 0 for a data access */
	unsigned (*wait)(void *ctx, uint32_t addr, int fetch);
	/* decoded-instruction cache for code at 0x8000 and above (flash):
	   a speed-up only, with no effect on results.  The bus owner calls
	   cpu_code_changed() whenever what those addresses show can change
	   (bank switch, ROM load, state load); nodcache turns it off (for
	   read watchpoints, which must see every fetch). */
	uint32_t code_gen;
	int nodcache;
	/* idle-loop skipping in cpu_run_until (also a speed-up only):
	   fx counts the accesses that could have an effect outside the
	   CPU (every write, every read of I/O space); noskip turns the
	   skipping off */
	uint32_t fx;
	int noskip;
	/* the last CPU_HIST instruction addresses, for crash reports */
#define CPU_HIST 64
	uint32_t hist[CPU_HIST];
	unsigned hist_pos;

	/* pipeline state behind the stall rules (unSP Programmer's Guide
	   V1.0 §6.3); part of the machine state, saved with it */
	struct cpu_pipe {
		uint16_t wr[2];  /* registers the last / second-last instruction
		                    wrote in its execute stage (bit n = Rn)    */
		uint8_t memw;    /* last instruction wrote data memory         */
		uint8_t brnt;    /* last instruction was a branch not taken    */
		uint8_t flagw;   /* last instruction changed the flags         */
		uint8_t mac;     /* MUL/MULS result window, instructions left  */
		uint8_t bank;    /* register-bank change window, instr. left   */
		uint8_t nointr;  /* no interrupt before the next instruction   */
	} pipe;

	/* optional hook called before each instruction; return nonzero
	   to stop execution */
	int (*hook)(cpu_t *c, uint32_t pc, void *ctx);

	uint32_t last_pc;
	uint32_t unknown_ops;
};

void cpu_reset(cpu_t *c);
/* run until at least 'cycles' more have elapsed or the CPU halts */
void cpu_run(cpu_t *c, uint64_t cycles);
/* run until the cycle counter reaches 'end' or the CPU halts */
void cpu_run_until(cpu_t *c, uint64_t end);
/* execute exactly one instruction (or interrupt entry) */
int cpu_step(cpu_t *c);
void cpu_code_changed(cpu_t *c);

static inline uint32_t cpu_pc22(const cpu_t *c)
{
	return ((uint32_t)(c->r[R_SR] & SR_CS_MASK) << 16) | c->r[R_PC];
}

#endif

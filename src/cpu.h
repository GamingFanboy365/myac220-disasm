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
	uint64_t cycles;
	int halted;          /* stopped on an invalid opcode / break       */

	uint16_t irq_lines;  /* bit n = IRQn requested (level)             */
	int fiq_line;

	/* bus */
	void *ctx;
	uint16_t (*read)(void *ctx, uint32_t addr);
	void (*write)(void *ctx, uint32_t addr, uint16_t data);

	/* optional hook called before each instruction; return nonzero
	   to stop execution */
	int (*hook)(cpu_t *c, uint32_t pc, void *ctx);

	uint32_t last_pc;
	uint32_t unknown_ops;
};

void cpu_reset(cpu_t *c);
/* run until at least 'cycles' more have elapsed or the CPU halts */
void cpu_run(cpu_t *c, uint64_t cycles);
/* execute exactly one instruction (or interrupt entry) */
int cpu_step(cpu_t *c);

static inline uint32_t cpu_pc22(const cpu_t *c)
{
	return ((uint32_t)(c->r[R_SR] & SR_CS_MASK) << 16) | c->r[R_PC];
}

#endif

# u'nSP 2.0 instruction set: reference for this project

This page describes the CPU in the My Arcade Go Gamer Portable (GeneralPlus GPL16250 family, u'nSP
2.0 core). It covers registers, addressing, the encoding and behaviour of every instruction group,
cycle counts, interrupts, and how this project's decoder (`src/unsp.c`), interpreter (`src/cpu.c`)
and disassembler (`build/myac220dasm`) implement them. It ends with the places where `src/` and the
vendor documents disagree, and with counts of how often the ROM uses each group.

Clean-room note: written only from GeneralPlus' own documents, this project's code, and tests with
the user's own ROM. No other emulator's or disassembler's source was read. The vendor text is
paraphrased, not copied.

## 0. Markers and sources

Every statement carries one of these markers:

| Marker | Meaning |
|---|---|
| **(S p.N)** | Vendor: *u'nSP Instruction Set Summary*, page N |
| **(G p.N)** | Vendor: *unSP Programmer's Guide*, page N |
| **(code: file function)** | What this repository's code does |
| **(obs: ...)** | Seen in the ROM listings or in an emulator run (method in §14) |
| **(inferred)** | My own deduction; no document or test states it |
| **(unknown)** | No source found |

| Tag | Document | Where it comes from |
|---|---|---|
| **S** | GeneralPlus, *u'nSP Instruction Set Summary*, V1.1, 10 Nov 2009, 11 pages. Printed page number = PDF page number. | Ships with GeneralPlus' **unSP IDE**. The IDE ("unSP IDE - V4.1.1") is listed under *Tools* on GeneralPlus product pages, e.g. <https://www.generalplus.com/GPCE2064B-GBCM8-phLVotUcLN4524SVpnSNproduct_detail>. The download links on that page are script links ("#"), so no direct URL for the PDF could be checked in this session. This project used a local copy, the same one `docs/spu.md` cites as [U]. |
| **G** | GeneralPlus, *unSP Programmer's Guide*, V1.0, 26 Nov 2007, 191 pages. Printed page = PDF page. Ch. 2 is ISA 1.1, ch. 4 is ISA 1.2, ch. 6 is ISA 2.0 ("same as 1.2 plus the new instructions", G p.143). | Same source as S. |
| | Public copies of S and G (checked 2026-12-15: byte-identical to the local copies, SHA-256 `88fdfe3e…` for S and `d915574…` for G) | <https://github.com/GMMan/punitapichan-notes/blob/master/docs/arch/unSP%20Instruction%20Set%20Summary.pdf>, <https://github.com/GMMan/punitapichan-notes/blob/master/docs/arch/unSP%20Programmer's%20Guide.pdf> |
| **P** | GeneralPlus product page for the GPL16258VB, <https://www.generalplus.com/GPL16258VB-006aw-1LVcMHMLN368SVpnSNproduct_detail>. The search-result snippet says it embeds the "μ'nSP 2.0" with a 4 KB I-cache. The page body came back empty when fetched, so this is unverified. | Search result only |

Many tables in G are images. I read the ones used here from rendered pages: the barrel-shift
diagrams on p.81–85 and p.119–122, and the flag tables on p.113, p.122–123 and p.127.

**Which ISA level the ROM actually uses (obs).** The traced code uses ISA 1.2 features: `FR`
access, `EXP`, the 16-bit shifter, `MUL ..., uu`. It contains **no** ISA 2.0 extended instruction
(no `0xFF80` prefix) and never touches R8–R15 (§14). For this ROM, the 2.0-only parts matter for
timing and interrupt behaviour, not for decoding.

---

## 1. Registers

| # (3-bit field) | Name | Width | Notes |
|---|---|---|---|
| 0 | SP | 16 | Stack pointer. The stack lives in page 0 (0x0000–0xFFFF) (G p.24). PUSH writes and then decrements; POP increments and then reads (G p.68–69; code: cpu.c push/pop). |
| 1–4 | R1–R4 | 16 | General registers. **MR** is the 32-bit pair R4:R3 (R4 high). It is the target of multiplies and the 32-bit shifts (G p.24, p.63). |
| 5 | BP (R5) | 16 | Base pointer, used by the `[BP+imm6]` mode (G p.24). |
| 6 | SR | 16 | Status register, below (G p.30). |
| 7 | PC | 16 | Program counter. The low 16 bits of the address; the high 6 bits are CS in SR (G p.24). |
| — | FR | 16 | Flag register, ISA 1.2 and later (G p.26, p.30–31). Not reachable through the 3-bit register field, only with `FR = Rs` / `Rs = FR`. |
| — | SR1–SR4 | 16 | Second bank for R1–R4. Switched in by `SECBANK ON` or FR.BNK. SP, BP, SR, PC and FR are not banked (G p.24–25, p.29). |
| 8–15 | R8–R15 | 16 | ISA 2.0 extended registers. Only the `0xFF80`-prefixed instructions reach them (G p.29, p.158; S p.6–7). |

The guide gives the 2.0 total as 21 × 16-bit registers: R1–R4, SR1–SR4, BP, SP, SR, PC, FR,
R8–R15 (G p.15). The code keeps `r[16]` (SP..PC, R8..R15), `fr`, and `shadow[1..4]` for the
second bank (code: cpu.h struct cpu).

### SR (R6)

```
 15 14 13 12 11 10 | 9 | 8 | 7 | 6 | 5 4 3 2 1 0
        DS         | N | Z | S | C |     CS
```

(G p.25, p.30; code: unsp.h SR_*.) DS and CS are the top 6 bits of 22-bit data and code addresses.

- **N**: bit 15 of the result.
- **Z**: the result is zero.
- **C**: carry out of bit 15 (the "17th bit"). After subtract or compare, C = 1 means no borrow, because SUB is done as a + ~b + 1 (G p.60–61).
- **S**: the true sign of the result, as if computed with extra bits (the "18th bit") (G p.25). It differs from N when there is signed overflow. The guide's example: 0x7FFF + 0x7FFF gives N = 1, S = 0. Overflow is N ≠ S (G p.61).
- The code computes S as the sign of the operands' sign-extended sum (code: cpu.c alu). This matches the definition.

### FR

```
 15 | 14 | 13  | 12  | 11  | 10 9 8 7 | 6   | 5   | 4   | 3 2 1 0
 -  | AQ | BNK | FRA | FIR |    SB    | FIQ | IRQ | INE |   PRI
```

(G p.26, p.30–31; code: unsp.h FR_*)

| Field | Meaning (vendor) | Reset |
|---|---|---|
| AQ | Running sign bit for the DIVS/DIVQ non-restoring divide | 0 |
| BNK | 1 = second bank SR1–SR4 is active | 0 |
| FRA | Fraction mode: multiplies shift their result left by 1 | 0 |
| FIR | FIR data-move mode for MULS. **0 means ON** | 0 (on) |
| SB | 4-bit shift buffer / MULS guard bits | 0 |
| FIQ, IRQ | Interrupt enables | 0 |
| INE | IRQ nesting enable | 0 |
| PRI | Nesting priority threshold. While nesting is on, only IRQ *n* with *n* < PRI is accepted. On IRQ *n* entry, PRI becomes *n*. | 8 (all eight allowed) |

All rows are from G p.26 and p.31. The code resets FR to 0x0008, SR to 0 and PC to [0x00FFF7]
(code: cpu.c cpu_reset). SP is not set by reset in the code (unknown in the vendor docs). The ROM
sets it itself: the first instructions at the reset target 0x00F800 are `INT OFF` and then
`SP = 0x2FFF` (obs: emulator trace).

---

## 2. Memory, segments and addressing modes

- The address space is 22 bits: 4M words of 16 bits, in 64 pages of 64K words. Code addresses are CS:PC; data addresses are DS:offset or page 0 (G p.31). ISA 2.0 has separate instruction and data buses. By default both see the same 4M-word space (G p.15).
- **Auto-carry into CS/DS** (ISA 1.1 and later). Sequential execution carries from PC into CS (G p.24). `D:[Rs++]` with Rs = 0xFFFF increments DS and wraps Rs to 0 (G p.44). The code does both: CS:PC is incremented as one 22-bit value (code: cpu.c set_pc22), and the pointer carries into DS (code: cpu.c ind_addr). Pointer updates without `D:` wrap within the page.
- **2.0 pipeline quirk.** While the instruction at 0x1FFFF executes, SR still shows CS = 1 (on 1.2 it already shows 2) (G p.180, Table 8.1). The code advances CS:PC before executing, so it behaves like 1.2 here (code: cpu.c cpu_step). No ROM code depends on this as far as I know (unknown).
- **Page-0-only modes:** `[BP+imm6]`, `[A6]` and `[A16]` always address page 0. So do `[Rs]` forms without `D:`, and the stack (G p.67, p.70 Table 2.4; code: cpu.c exec_data).
- An `imm6` operand is zero-extended (G p.67).
- There is no byte data type on 2.0. Byte modes exist only on ISA 1.3 (G p.60, p.138).

| Mode | Vendor syntax | Effective operand | Source |
|---|---|---|---|
| Register (+ optional barrel shift) | `Rd op= Rs {SFT n}` | Rs, shifted 1–4 bits | G p.44, S p.5 |
| Immediate 6 | `Rd op= IM6` | zero-extended 6-bit value | G p.67 |
| Immediate 16 | `Rd = Rs op IM16` | second word | G p.70 |
| Direct 6 | `Rd op= [A6]` | page 0, 0x00–0x3F | G p.70 |
| Direct 16 | `Rd = Rs op [A16]` (W = 0), `[A16] = Rs op Rd` (W = 1) | page 0 | G p.108, S p.5, S p.9 |
| Indirect | `Rd op= {D:}[Rs@]`; @ = `Rs`, `Rs--`, `Rs++`, `++Rs` | DS:Rs with `D:`, else 0:Rs | G p.44, p.105; S p.9 |
| Displacement | `Rd op= [BP+IM6]` | page 0, BP + imm6 | G p.45 |
| Multiple indirect | `PUSH`/`POP ... [Rs]` | stack pointer Rs (any of R0–R7) | G p.45, p.68 |

---

## 3. Instruction word layout and decode map

One 16-bit word is split into these fields (S p.4–5; code: unsp.c unsp_decode):

```
 15..12   11..9   8..6   5..3   2..0
  op0      opA    op1    opN    opB
          (Rd)                  (Rs)
```

Decode order (code: unsp.c unsp_decode; each row is checked against S p.4–5):

| Condition | Group | Section |
|---|---|---|
| word == 0xFF80 | ISA 2.0 extended instruction; the real instruction follows in word 2 (S p.5, footnote y on p.10) | §10 |
| op0 ≠ 0xF, opA = 7, op1 ∈ {0,1} | Relative branch. op0 = condition, op1 = direction, bits 5..0 = distance | §5 |
| op0 = 0xF | Control, DS/FR access, flag set, MUL us/ss, MULS us/ss, CALL, GOTO, BITOP [A16] | §6–§9 |
| op0 = 0xE | Bit ops, 16-bit shifter, MUL uu, MULS uu | §7–§8 |
| op0 = 5 or 7 (and not a branch) | invalid: no ALU operation has these codes (S p.8) | — |
| otherwise | data (ALU) operation, op0 = operation, op1/opN = addressing mode | §4 |

Because of this order, `Rd = PC` is impossible with `[BP+imm6]` and `imm6`. Those encodings are
the branches. The vendor says the same thing: "Rd: R0–R6 only" for those modes (G p.173, notes
j–k).

---

## 4. Data (ALU) operations

### 4.1 Operations and flags

| op0 | Name | 2-operand form (A op= B) | 3-operand form (A = B op C) | N | Z | S | C |
|---|---|---|---|---|---|---|---|
| 0 | ADD | `A += B` | `A = B + C` | ● | ● | ● | ● |
| 1 | ADC | `A += B, Carry` | `A = B + C, Carry` | ● | ● | ● | ● |
| 2 | SUB | `A -= B` | `A = B - C` | ● | ● | ● | ● |
| 3 | SBC | `A -= B, Carry` (A + ~B + C) | `A = B - C, Carry` | ● | ● | ● | ● |
| 4 | CMP | `CMP A, B` (result dropped) | `CMP B, C` | ● | ● | ● | ● |
| 6 | NEG | `A = -B` | `A = -C` | ● | ● | – | – |
| 8 | XOR | `A ^= B` | `A = B ^ C` | ● | ● | – | – |
| 9 | LOAD | `A = B` | `A = C` | ● | ● | – | – |
| 10 | OR | `A \|= B` | `A = B \| C` | ● | ● | – | – |
| 11 | AND | `A &= B` | `A = B & C` | ● | ● | – | – |
| 12 | TEST | `TEST A, B` (AND, result dropped) | `TEST B, C` | ● | ● | – | – |
| 13 | STORE | `B = A` | `C = B` | – | – | – | – |

- Source: S p.8 and p.10; G p.60–61 (Table 1.9). The code matches every row (code: cpu.c alu).
- In the 2-operand forms, A is Rd and B is the mode's operand (S p.7, note p).
- In the 3-operand forms (S p.9, note v):
  - `Rd = Rs op IMM16`: A = Rd, B = Rs, C = IMM16.
  - `Rd = Rs op [A16]` (W = 0): A = Rd, B = Rs, C = [A16].
  - `[A16] = Rd op Rs` (W = 1): A = [A16], **B = Rs, C = Rd**. So with W = 1, SUB computes `[A16] = Rs − Rd`. The code does the same (code: cpu.c exec_data M_A16_W) and prints `[A] = Rs - Rd` (code: unsp.c fmt_data). Example from the ROM: `2719 1805` is printed as `[0x1805] = R1 - R3` (obs).
- **Destination PC:** the vendor says the flags are left unchanged when Rd is PC, and such an instruction takes the longer cycle count (G p.61, p.67, p.70). The code updates the flags anyway. See §13, item D3.

### 4.2 Addressing-mode encodings

The table lists op1 (bits 8..6) and opN (bits 5..3), with bits 2..0 = Rs unless noted
(S p.4–5; G p.136–137; code: unsp.c decode_alu). Cycle counts are for ISA 2.0 (G p.172–173,
Table 6.3) when Rd ≠ PC. Writing PC adds 2 (G p.173, note p). "1/2" means read form / store form,
as explained in the notes. The disassembler syntax column shows what `myac220dasm` prints
(code: unsp.c fmt_operand/fmt_data). Examples marked with an address are from the ROM listings
(obs).

| op1 | opN | Mode | Words | Cycles (2.0) | myac220dasm syntax |
|---|---|---|---|---|---|
| 0 | bits 5..0 = imm6 | `[BP+imm6]` | 1 | 2 read, 1 store (note j) | `R1 = [BP+54]`, `[BP+16] = R3`. The offset is printed in **decimal**. |
| 1 | imm6 | `imm6` (STORE invalid) | 1 | 1 | `R1 += 0x01`, `CMP R1, 0x00`, `R1 = -0x27` |
| 2 | N | PUSH/POP (op0 = 0xD/0x9 only) | 1 | see §6 | §6 |
| 3 | D,@ (bit 5 = D, bits 4..3 = @: 00 `Rs`, 01 `Rs--`, 10 `Rs++`, 11 `++Rs`) | `{D:}[Rs@]` | 1 | 2, or 3 with `++Rs` (note n) | `R2 = D:[R1++]`, `[SP--] = R3` (`D6C8`), `R1 += [R2]` |
| 4 | 0 | register `Rs` | 1 | 1 | `R1 += R2`, `PC = R1` (`9F01`) |
| 4 | 1 | `imm16` in word 2 (STORE invalid) | 2 | 2 | `R1 = R2 + 0x1234`, `R1 = 0x7300`, `CMP R1, 0xFFFF`, `R1 = SR & 0xFFC0` |
| 4 | 2 | `[A16]` read, W = 0 | 2 | 2 | `R1 = R2 + [0x1827]`, `R1 = [0x7063]` |
| 4 | 3 | `[A16]` write, W = 1 | 2 | 2 | `[0x7A80] = R1` (`D319 7A80`), `[0x1601] = R1 + R2` |
| 4 | 4–7 | `Rs ASR n`, n = (opN & 3) + 1 | 1 | 1 | `R1 = R2 ASR 2` |
| 5 | 0–3 / 4–7 | `Rs LSL n` / `Rs LSR n` | 1 | 1 | `R1 = R1 LSL 4` (`9359`) |
| 6 | 0–3 / 4–7 | `Rs ROL n` / `Rs ROR n` | 1 | 1 | `R1 = R1 ROR 4` (`93B9`) |
| 7 | bits 5..0 = A6 | `[A6]` | 1 | 1 | `R1 = [0x3F]` |

Notes:

- The vendor writes the register mode as `1 SFT SFC` in bits 8..3. SFT = 000 is "no shift", and its SFC values 01–11 are taken by the imm16 and A16 modes (S p.5, p.10 notes w–x). The decoder's op1/opN split is the same encoding.
- **ADC and SBC** print with a `, carry` suffix: `R4 += R4, carry` (`1904`), `R3 -= [BP--], carry` (code: unsp.c fmt_data; obs).
- **STORE** prints as `B = A`: `[BP+8] = R3`, `D:[R4++] = PC`. **NEG** prints `R1 = -R2`; **LOAD** prints `R1 = [0x2044]`.
- **Store to [A16] with W = 1.** The vendor syntax is `[A16] = Rd` (G p.68). Every one of the ROM's 38,935 `ST [A16]` (W = 1) words has Rd = Rs, so the ROM cannot show which field the hardware stores (obs). The code stores Rd (code: cpu.c exec_data).
- **LOAD with W = 1** (`[A16] = Rd`, with N and Z set) prints exactly like STORE. It never occurs in the ROM (obs).
- **STORE with W = 0** (op1 = 4, opN = 2): see §13, item E2.
- **Near jump.** `LOAD PC, imm16` (`9F0F nnnn`) jumps inside the current CS. The disassembler follows it as a jump, but prints the target as a number, not a label: `PC = 0xF33F` (code: unsp.c decode_alu, fmt_operand).
- **`[Rd]` used as both destination and pointer** (for example `R1 = [R1++]`): the vendor documents do not say what happens (unknown). The code updates the pointer first and then writes the loaded value over it (code: cpu.c exec_data).

### 4.3 Barrel shifter (the `Rs SFT n` operand)

The shifted operand goes through a 20-bit path made of Rs (16 bits) and the 4-bit shift buffer SB
in FR. SB is changed even when the ALU operation itself drops its result (CMP, TEST). The table
shows the result for n = 3, with S3..S0 = SB before the shift (G p.81–85 and p.119–122 diagrams):

| SFT | Result word | New SB |
|---|---|---|
| ASR | sign, sign, sign, B15..B3 | B2 B1 B0 S3 |
| LSL | B12..B0, 0 0 0 | S0 B15 B14 B13 |
| LSR | 0 0 0, B15..B3 | B2 B1 B0 S3 |
| ROL | B12..B0, S3 S2 S1 | S0 B15 B14 B13 |
| ROR | S2 S1 S0, B15..B3 | B2 B1 B0 S3 |

- Only ROL and ROR take bits *from* SB into the result.
- The carry flag is **not** affected by the shift itself, only by the ALU operation (G p.70, p.81).
- The LSL diagram on G p.82 (ISA 1.1 chapter) is a copy of the LSR one. The 1.2 chapter (G p.120) has the correct picture shown above.
- The code matches the table for all five kinds (code: cpu.c barrel).
- **ROM evidence for LSL.** The SPU beat handler saves SB with `R1 = 0; R1 = R1 ROR 4` and restores it with `R1 = R1 LSL 4` (0x08467C/0x084832). This only works if LSL moves the bits it shifts out into SB, so the ROM supports the p.120 diagram (obs).
- **One SB per context.** The vendor says FIQ code, IRQ code and user code each have their own SB, and that SB is undefined after a multiply or FIR operation (G p.70, p.150). The code keeps one SB per context since 2026-12-14 (§13, item D1).

---

## 5. Relative branches

```
 15..12  11 10 9  8  7  6   5..0
  cond    1  1  1  0  0  D   IM6        target = PC_next + IM6 (D=0) or − IM6 (D=1)
```

(S p.4, notes q–r on p.8–9; G p.62, p.86–87, p.131–132.) The range is ±63 words, and on 1.1+ it
is computed on the full CS:PC (G p.44). The code computes the target from the 22-bit address
(code: unsp.c unsp_decode). Cycles (2.0): 1 if not taken, 4 if taken (G p.173, note l).

| cond | myac220dasm | Other vendor names | Taken when | ROM uses (§14) |
|---|---|---|---|---|
| 0 | `JCC` | JB, JNAE | C = 0 | 1,971 |
| 1 | `JCS` | JNB, JAE | C = 1 | 657 |
| 2 | `JSC` | JGE, JNL | S = 0 | 4,364 |
| 3 | `JSS` | JNGE, JL | S = 1 | 4,190 |
| 4 | `JNE` | JNZ | Z = 0 | 23,900 |
| 5 | `JE` | JZ | Z = 1 | 16,003 |
| 6 | `JPL` | | N = 0 | 2,268 |
| 7 | `JMI` | | N = 1 | **0** |
| 8 | `JBE` | JNA | not (Z = 0 and C = 1) | 2,160 |
| 9 | `JA` | JNBE | Z = 0 and C = 1 | 1,946 |
| 10 | `JLE` | JNG | not (Z = 0 and S = 0) | 14,657 |
| 11 | `JG` | JNLE | Z = 0 and S = 0 | 10,221 |
| 12 | `JVC` | | N = S | **0** |
| 13 | `JVS` | | N ≠ S | 8 |
| 14 | `JMP` | | always | 62,585 |
| 15 | — | (op0 = 0xF is a different group) | — | — |

Names are from S p.8–9; the conditions in the code match (code: cpu.c cpu_step K_BRANCH; names:
unsp.c unsp_condname).

`EE00` is "JMP +0". On ISA 1.1 that was the NOP (G p.91). The ROM contains such words, for
example right after a `JMP` at 0x03970A (obs).

---

## 6. Stack: PUSH, POP, RETF, RETI

```
 15..12     11..9   8 7 6   5..3   2..0
 1101 PUSH   Rd     0 1 0    N      Rs     pushes Rd, Rd−1, …, Rd−N+1   (N = 1..7)
 1001 POP    Rd     0 1 0    N      Rs     pops   Rd+1, …, Rd+N
```

- Encoding and syntax: S p.5; G p.68–69, p.136–137.
- PUSH writes the highest register first, at [Rs], then decrements Rs (G p.68; code: cpu.c K_PUSH).
- POP increments Rs, reads, and repeats from the lowest register up (G p.69; code: cpu.c K_POP).
- **The POP register field.** The vendor tables say the field holds RH for both PUSH and POP (S p.5, note t). But the same tables give `RETF = 0x9A90` and `RETI = 0x9A98` (S p.4; G p.137). Those have field = BP (5) and N = 2 or 3, and pop SR, PC. So for the base POP, the field is **RL − 1**. The code uses that rule (code: unsp.c decode_alu).
- **POP flags** (G p.69): if SR is not among the popped registers, N and Z come from the last register popped. If SR is popped, all flags change, "but N and Z are finally set from the last register". The code uses the first rule. When SR is popped it keeps the popped SR as it is (code: cpu.c K_POP). See §13, item D4.
- **Cycles (2.0):** PUSH N + 1, POP N + 2, a POP that loads PC N + 4 (G p.173, note m).

| Form | Encoding example | myac220dasm |
|---|---|---|
| `PUSH R1, BP to [SP]` | `DAA8` | `PUSH R1, BP TO [SP]` |
| `PUSH BP to [SP]` | `DA88` | `PUSH BP TO [SP]` |
| `POP R1, BP from [SP]` | `90A8` | `POP R1, BP FROM [SP]` |
| `POP R3, R4 from [R4]` | `9494` | `POP R3, R4 FROM [R4]` |
| `RETF` (POP SR, PC) | `9A90` | `RETF` |
| `RETI` | `9A98` | `RETI` |

(code: unsp.c unsp_format K_PUSH/K_POP; obs for the examples)

- **RETF** pops SR, then PC. It is the way back from `CALL`. 6 cycles (G p.88, p.131, p.172).
- **RETI** pops SR, then PC. If the routine being left is an IRQ taken with IRQ nesting on, it also pops FR. It then clears the CPU's internal "servicing" state for BREAK/FIQ/IRQ. 6 cycles, or 7 when FR is popped (G p.131, p.172 note i, p.189). The code keeps one hidden record per nesting level to know whether FR was pushed (code: cpu.c K_POP RETI, take_interrupt).
- **Stack frame of a C function** (G p.86): after `CALL` and `PUSH BP to [SP]; BP = SP + 1`, the old BP is at [BP+0], SR at [BP+1], the return PC at [BP+2] and the first argument at [BP+3]. The ROM's compiled code uses this layout everywhere (obs: e.g. `R1 = [BP+54]` at 0x033AC2).

---

## 7. Control transfer: CALL, GOTO, BREAK

| Instruction | Encoding | Words | Cycles (2.0) | Operation | myac220dasm |
|---|---|---|---|---|---|
| `CALL A22` | `1111 --0 001 hhhhhh` + low 16 bits | 2 | 3 | Push PC (of the next instruction), push SR, then CS = A22[21:16], PC = A22[15:0] | `CALL sub_084653` or `CALL 0x0A79AC` |
| `GOTO A22` (JMPF) | `1111 111 010 hhhhhh` + low 16 | 2 | 3 | CS:PC = A22 | `GOTO loc_...` |
| `GOTO MR` (JMPR) | `1111 111 011 ------` | 1 | 2 | CS:PC = R4[5:0]:R3 | `GOTO MR` |
| `CALL MR` (CALLR) | `1111 ---1 01 1--001` | 1 | 4 | Push PC, SR; CS:PC = R4[5:0]:R3 | `CALL MR` |
| `BREAK` | `1111 ---1 01 1--000` | 1 | 4 | Software interrupt: push PC and SR, then jump through vector 0x00FFF5 | `BREAK` |
| `PC = imm16` (LOAD) | `9F0F nnnn` | 2 | 2 + 2 | Jump inside the current CS | `PC = 0x482D` |

- Sources: S p.4; G p.85–88, p.130, p.133, p.170–172; code: unsp.c decode_f, cpu.c cpu_step.
- The order "PC pushed first, then SR" makes RETF pop SR first. Two ROM idioms depend on this order:
  - The frame IRQ handler makes an indirect far call by pushing a return PC and SR, then the target's PC and SR, and executing `RETF` (0x008019–0x008023).
  - The beat IRQ pushes `0x467A` and an SR with CS = 8 and executes `RETI` to "return" into a deferred handler at 0x08467A (0x084662–0x084669).
  
  Both behave correctly under the code's order (obs).
- `CALL MR`, `GOTO MR` and `BREAK` never occur in the ROM, and `GOTO A22` occurs 291 times (§14). The vectors for BREAK, FIQ, IRQ0–3 and IRQ6–7 all point to a single `RETI` at 0x00F869 (obs: vector words at 0xFFF5–0xFFFF).

---

## 8. Multiply, divide, exponent, 16-bit shifter, bit operations (ISA 1.2+)

### 8.1 MUL and MULS

```
 15 14 13  12   11..9  8    7 6 5 4 3   2..0
  1  1  1  SRs   Rd    SRd  0 0 0 0 1    Rs     MR = Rd * Rs        (MUL)
  1  1  1  SRs   Rd    SRd  1 [ size ]   Rs     MR = [Rd] * [Rs], N (MULS, size 0 = 16)
```

(S p.4, notes k–l on p.7; G p.114–115, p.137, p.171 notes e–f)

- SRd = 1 makes Rd signed; SRs = 1 makes Rs signed. The supported pairs are:
  - `uu`: 00, op0 = 0xE
  - `us`: SRs = 1, SRd = 0, so Rd is unsigned and Rs is signed
  - `ss`: 11, the default when no suffix is written

  A "su" form is assembled as `us` with the registers swapped (G p.114).
- MUL changes no flags (G p.113). In FRACTION mode the product is shifted left by 1 (G p.114).
- MUL takes 1 cycle (G p.171). Rd must be R0–R6 (G p.171).
- The code matches (code: cpu.c do_mul; decode: unsp.c decode_e/decode_f).
- **MULS** multiplies and accumulates N pairs from [Rd] and [Rs] into a 36-bit accumulator. Both pointers advance, and the 4 guard bits end in SB (G p.114, p.148). If FIR_MOV is on and N > 1, the Rd data is also moved forward by one word. S is set if the final result overflowed (G p.114). Cycles are N + 2 to 3N, depending on FIR_MOV and on whether the instruction and data buses conflict (G p.171 note f).
- The code accumulates and stores the guard bits in SB, but does not set S and does not do the FIR move (code: cpu.c do_muls). MULS never occurs in the ROM.

| Form | ROM example | myac220dasm prints |
|---|---|---|
| ss | `F30A` | `MR = R1 * R2` (no suffix, the vendor's default form; fixed, §13 E1). |
| us | `F20A` | `MR = R1 * R2, us` |
| uu | (E-group) | `MR = R1 * R2, uu` |
| MULS | — | `MR = [R1] * [R2], us, 4`. The ss form shows the same bug (`, ss4`). |

### 8.2 DIVS, DIVQ, EXP

| Instruction | Encoding | Cycles (2.0) | Operation | myac220dasm |
|---|---|---|---|---|
| `DIVS MR, R2` | `1111 ---1 01 1--010` | 1 | First step of a signed non-restoring divide: works out the quotient sign into AQ | `DIVS MR, R2` |
| `DIVQ MR, R2` | `1111 ---1 01 1--011` | 1 | One quotient bit per execution. The 32-bit dividend is in MR, the divisor in R2; AQ must be cleared first; after 16 steps (or DIVS + 15) the quotient is in R3 | `DIVQ MR, R2` |
| `R2 = EXP R4` | `1111 ---1 01 1--100` | 1 | R2 = number of redundant sign bits in R4. The guide's examples: 0xF770 gives 3, 0x004F gives 8 | `R2 = EXP R4` |

- Sources: S p.4; G p.125–128, p.172.
- The guide's own example programs set up the dividend for an integer divide by shifting it left one bit, using `R4 = R4 LSL R1; MR |= R3 LSL R1` (G p.125–127). It also documents error cases for negative divisors and divisors above 0x7FFF (G p.126).
- **DIVS/DIVQ in the code** (code: cpu.c do_divs/do_divq): the guide gives no bit-level algorithm, so the code is a textbook non-restoring step (inferred, unverified). The ROM never uses DIVS or DIVQ, so it cannot check them.
- **EXP:** no flags change (G p.127). The code matches, and gives 15 for 0x0000 and 0xFFFF (code: cpu.c K_EXP). The ROM's callers compare the result with 15 (`R2 = EXP R4; CMP R2, 0x0F` at 0x0A67E0), which fits (obs).

### 8.3 16-bit shifter

```
 15..12  11..9  8 7   6..4   3   2..0
  1110    Rd    1 0   LSFT   1    Rs        shift count = Rs[4:0] (ROL/ROR: Rs[3:0])
```

(S p.4, note o on p.7; G p.122–123, p.171 note h)

| LSFT | Vendor | myac220dasm | Operation (G p.123) | Cycles |
|---|---|---|---|---|
| 000 | `Rd = Rd ASR Rs` | `R4 = R4 ASR R2` | arithmetic shift right | 1 |
| 001 | `MR \|= Rd ASR Rs` | `MR \|= R4 ASR R2` | 32-bit step (high word) | 2 |
| 010 | `Rd = Rd LSL Rs` | `R4 = R4 LSL R2` (`E92A`) | logical shift left | 1 |
| 011 | `MR \|= Rd LSL Rs` | `MR \|= R3 LSL R2` (`E73A`) | 32-bit step (low word) | 2 |
| 100 | `Rd = Rd LSR Rs` | `R3 = R3 LSR R2` | logical shift right | 1 |
| 101 | `MR \|= Rd LSR Rs` | `MR \|= R4 LSR R2` | 32-bit step (high word) | 2 |
| 110 | `Rd = Rd ROL Rs` | `R1 = R1 ROL R2` | rotate through carry; the bit shifted out goes to C | 1 |
| 111 | `Rd = Rd ROR Rs` | `R1 = R1 ROR R2` | rotate through carry | 1 |

- **32-bit shifts.** A 32-bit shift is two instructions: shift one half normally, then use the `MR |=` form on the other half. The result lands in MR, ORed with what R4/R3 already held (G p.123).
- The guide does not say which half of MR is *assigned* and which is *ORed*. The code (code: cpu.c do_shift16) does this:
  - `LSLOR`: R3 = low half of (Rd << n), and R4 |= the bits that came out of the top.
  - `ASROR`/`LSROR`: R4 = high half, and R3 |= the bits that came out of the bottom.
- **ROM evidence.** The ROM's 32-bit shift helpers need exactly this reading (0x0A79A7–0x0A79BC: `R4 = R4 LSL R2; MR |= R3 LSL R2; R1 = R3; R2 = R4; RETF`, and the same with LSR/ASR). So does a "were any bits shifted out?" test that clears R3 before `MR |= R4 LSR R2` (0x0A7960–0x0A7965) (obs). A plain `MR |= {0,Rd} << n` would corrupt the half that holds Rd.
- **Flags:** the vendor's table marks only C as changed (G p.122). The code sets N and Z for every LSFT kind and C only for ROL/ROR (§13, D2).

### 8.4 Bit operations

| Form | Encoding | Cycles | myac220dasm |
|---|---|---|---|
| `BITOP Rd, Rs` | `1110 Rd 000 bb0 Rs` | 1 | `TSTB R1, R2` |
| `BITOP Rd, offset` | `1110 Rd 001 bb oooo` | 1 | `SETB R2, 3` |
| `BITOP {D:}[Rd], Rs` | `1110 Rd 10D bb0 Rs` | 1+mem | `CLRB [R1], R3` |
| `BITOP {D:}[Rd], offset` | `1110 Rd 11D bb oooo` | 1+mem | `INVB D:[R2], 4` |
| `BITOP {D:}[A16], offset` | `1111 -D1 001 bb oooo` + A16 | 2 | `SETB D:[0x7016], 8` |

- Encodings: S p.4; G p.123–124, p.161, p.171. bb: 00 TSTB, 01 SETB, 10 CLRB, 11 INVB (S p.7).
- The bit number is Rs[3:0] or the 4-bit offset (G p.124).
- Only Z changes: Z = 1 if the bit was 0 **before** the operation (G p.123–124). The code matches (code: cpu.c bitop).
- With `D:` the address is DS:Rd or DS:A16; without it the access is in page 0 (G p.124, p.161).
- **The ROM uses no bit operations at all** (§14).

---

## 9. DS/FR access and mode switches

| Instruction | Encoding | Cycles | Notes | myac220dasm |
|---|---|---|---|---|
| `DS = IM6` | `1111 111 000 iiiiii` | 1 | | `DS = 0x00` |
| `DS = Rs` / `Rs = DS` | `1111 --- 000 10W Rs` | 1 | W = 1 writes DS. Only Rs[5:0] is used; reading DS zero-extends (G p.129) | `DS = R1`, `R3 = DS` |
| `FR = Rs` / `Rs = FR` | `1111 --- 000 11W Rs` | 1 | Writing BNK this way also switches the register bank (inferred from G p.135, p.177 stall 6; code: cpu.c set_bank) | `FR = R2` (`F03A`), `R1 = FR` (`F031`) |
| `INT OFF / IRQ / FIQ / FIQ,IRQ` | `1111 ---1 01 0000 F I` | 1 | Sets both enables at once | `INT OFF` (`F140`) |
| `FIR_MOV ON/OFF` | `… 0 0 0 1 0 x` | 1 | x = 0 means ON (FR.FIR = 0) | `FIR_MOV ON` |
| `FRACTION ON/OFF` | `… 0 0 0 1 1 x` | 1 | | `FRACTION ON` |
| `IRQ ON/OFF` | `… 0 0 1 0 0 x` | 1 | | `IRQ ON` (`F149`) |
| `SECBANK ON/OFF` | `… 0 0 1 0 1 x` | 1 | Switches R1–R4 with SR1–SR4 | `SECBANK ON` |
| `FIQ ON/OFF` | `… 0 0 1 1 x 0` | 1 | | `FIQ OFF` (`F14C`) |
| `IRQNEST ON/OFF` | `… 0 0 1 1 x 1` | 1 | | `IRQNEST ON` |
| `NOP` | `1111 ---1 01 1--101` | 1 | ISA 1.2+ has a real NOP (G p.136). In 1.1 it was a JMP to the next word (G p.91) | `NOP` (`F165`) |

- Sources: S p.4–6; G p.128–129, p.133–137, p.171–172. In the encodings, "…" stands for `1111 ---1 01` (bits 15–6).
- Code: unsp.c decode_f (FS_* table), cpu.c K_FLAGSET. The code maps every row the same way as S p.4–6.

ROM usage (§14):

- `INT OFF` occurs once per bank (reset).
- `IRQ ON/OFF` and `FIQ ON/OFF` pairs protect critical sections.
- `DS = Rs` occurs 129 times. `FR` is read and written once each, in the beat handler.
- FIR_MOV, FRACTION, SECBANK and IRQNEST are never used. So in this ROM FRA, FIR and BNK keep their reset values and INE is always 0 (obs).

---

## 10. ISA 2.0 extended instructions (prefix 0xFF80)

Word 1 is `0xFF80`. Word 2 has the layout below, and word 3 holds imm16/A16 where needed
(S p.5; G p.158–161, p.173; code: unsp.c decode_ext). Register fields:

- **Ra/Rb** are 4-bit (R0–R15). Ra = bits 11..9 plus bit 8 as the top bit.
- **Rx/Ry** are 3-bit and mean R8–R15 (S p.6–7).

| Type | Word 2 (bits 15..0) | Words | Cycles | Example (vendor syntax) |
|---|---|---|---|---|
| Ext register | `op Ra[2:0] Ra3 0000 Rb` | 2 | 2 | `R2 += R8` |
| Ext PUSH/POP | `W size Rx 0 00 10 Rb`; W = 1 push, W = 0 pop | 2 | N+2 / N+3 | `PUSH R8, R12 to [SP]` |
| Ext IMM16 | `op Ra[2:0] Ra3 0100 Rb` + imm16 | 3 | 3 | `R9 = R4 + 0x5678` |
| Ext A16 | `op Ra[2:0] Ra3 011W Rb` + A16 | 3 | 3 | `R10 = R1 + [0x7016]`, `[0x2480] = R12` |
| Ext DS-indirect | `op Rx 010 D @@ Ry` | 2 | 3 / 4 with `++Ry` | `R8 += D:[R10++]` |
| Ext Base+Disp6 | `op Rx 011 imm6` | 2 | 3 read / 2 store | `R8 += [BP+3]` |
| Ext IM6 | `op Rx 110 imm6` | 2 | 2 | `R9 += 0x08` |
| Ext A6 | `op Rx 111 A6` | 2 | 2 | `R15 = [0x20]` |

- The operations and flags are the same as in §4. The disassembler prints the same syntax as for base data operations, with names R8–R15 (code: unsp.c fmt_data).
- **Ext POP register numbering.** S p.5 says the field holds RH, and G p.161 has the example `POP R12, R15 from [SP]`. The code treats the ext POP field like the base POP (field = RL − 1). §13, D9 explains why that cannot be right and what it risks.
- None of these instructions occurs in the ROM, so the ROM cannot settle these questions (obs).

### Other ISA 2.0 differences that matter to an emulator

| Topic | Vendor statement |
|---|---|
| Binary compatibility | Binary-compatible with 1.2 (G p.15) |
| Pipeline | 4-stage (fetch, decode, memory read, execute/write) (G p.23). Average CPI 2 against 5 for 1.2 (S p.11) |
| Speed of DSP units | 1-cycle MAC, 1-cycle shifter, DIVS/DIVQ 1 cycle each (S p.11; G p.16) |
| Instruction/data buses | Separate. MULS fetches its two operands from both buses, and a conflict doubles its time (G p.148, p.171) |
| Stalls | 12 stall cases add cycles, e.g. a read right after a memory write, a read right after a branch, or a register used as an address right after it was written (G p.174–178) |
| Interrupt sampling | Interrupts are not checked at Direct16 (`[A16]`) read or write instructions, nor at `RETI`. This guards read-modify-write semaphores and guarantees at least one instruction runs after a RETI (G p.180) |
| CS at a page edge | See §2 (G p.180) |

---

## 11. Interrupts

| Vector (TEST pins = 00) | Source | ROM's handler (obs) |
|---|---|---|
| 0x00FFF5 | BREAK | 0x00F869 (`RETI` only) |
| 0x00FFF6 | FIQ | 0x00F869 |
| 0x00FFF7 | RESET | 0x00F800 |
| 0x00FFF8–0x00FFFB | IRQ0–IRQ3 | 0x00F869 |
| 0x00FFFC | IRQ4 | 0x0080C6 (SPU beat, `CALL spu_beat_irq; RETI`) |
| 0x00FFFD | IRQ5 | 0x00800B (frame IRQ) |
| 0x00FFFE–0x00FFFF | IRQ6–IRQ7 | 0x00F869 |

- Vector addresses: G p.55, Table 1.8. Other TEST pin settings move the table to 0xFFE5 or 0x7FF5/0x7FE5 (G p.55). The ROM's vectors at 0xFFF5 hold valid entry points, and execution starts at 0x00F800 (obs: emulator trace).
- The vectors are 16-bit, so handlers start in page 0. On entry CS = 0 (code: cpu.c take_interrupt).
- **Priority:** RESET > BREAK > FIQ > IRQ0 > … > IRQ7 (G p.54). The code picks the lowest-numbered pending IRQ, and FIQ before any IRQ (code: cpu.c take_interrupt).

**Entry** (G p.55):

- For an IRQ with IRQ nesting on, the CPU pushes PC, SR and FR. For every other case it pushes only PC and SR.
- With nesting on, PRI becomes the IRQ's number.
- With nesting off, while an IRQ routine runs only RESET, BREAK and FIQ can interrupt it (G p.54).
- Entry takes 4 cycles from accepting the request to fetching the handler's first instruction, 5 when FR is pushed as well (nested IRQ), and the response time is at most 50 cycles (the longest instruction, MULS) (G p.56–59, timing diagrams 1.42–1.45).
- ISA 2.0 checks for interrupts at the decode stage of every instruction except Direct16 reads/writes (`[A16]`) and `RETI`, "for semaphore implementation" and so that at least one instruction runs after leaving a handler (G p.180).

What the code does on entry (code: cpu.c take_interrupt):

- It pushes FR only for an IRQ with INE = 1, then PC, then SR, and charges 4 cycles (5 with FR) plus the wait cycles of the stack writes and the vector read (§12).
- It takes no interrupt directly after an `[A16]` instruction or a `RETI` (cpu_t.pipe.nointr). ASSUMPTION about which side of the instruction is meant: "not checked at the decode of X" is read as "no interrupt between X and the next instruction", the only reading under which the two stated purposes (an `[A16]` read-modify-write pair is not split; one instruction runs after RETI) both hold.
- To model the "servicing" state it **clears FR.IRQ** on IRQ entry, and **FIQ and IRQ** on FIQ entry. It restores them at RETI from the hidden per-level record. This is an assumption: the 2.0 text does not say that the enable bits change (§13, D6).

**Exit:** `RETI` (§6). The ROM never turns IRQ nesting on, so FR is never pushed by hardware
(obs: §14 table). The beat IRQ's handling depends on this:

1. `spu_beat_irq` builds its own two-word PC/SR frame and executes `RETI` into a deferred handler.
2. That handler later `RETF`s back to the vector stub at 0x0080C8.
3. The stub's `RETI` returns to the interrupted code.

(obs, 0x084653–0x084836; see the cpu.c comment at take_interrupt)

---

## 12. Cycle counts (ISA 2.0)

The vendor counts (G p.170–173, Table 6.3) assume no wait states. Writing PC costs 2 more
cycles to refill the pipeline (G p.173, note p). Wait states come on top (Appendix D, G
p.189–191: each instruction word fetched adds PM, each data access adds DM), and so do stalls
(G p.174–178). The code follows all three (code: cpu.c base_cycles, stall_cycles, rd/wr,
cpu_step); the machine supplies PM and DM (code: soc.c bus_wait, see docs/hardware.md "Timing").

| Group | Cycles | ROM uses (§14) |
|---|---|---|
| ALU `imm6`, `Rs`, `Rs SFT n`, `[A6]` | 1 | 835,534 |
| ALU `[BP+imm6]` | 2 read, 1 store (note j) | 169,400 |
| ALU `imm16`, `[A16]` | 2 | 530,906 |
| ALU `{D:}[Rs@]` | 2, or 3 for a read with `++Rs` (note n) | 519,804 |
| ALU writing PC | the above + 2 (note p): `PC = imm16` 4, `PC = Rs` 3 | 71,936 |
| Ext (0xFF80) forms | base + 1 (register 2, IM6/A6 2, IMM16/A16 3, indirect 3/4, BP 3 read / 2 store) | 0 |
| Jcc | 1 not taken, 4 taken (note l); JMP is always taken | 144,930 |
| CALL A22, GOTO A22 | 3 | 67,703 |
| GOTO MR | 2 | 0 |
| CALL MR, BREAK | 4 | 0 |
| RETF | 6 (a POP of SR, PC: N + 4) | 12,581 |
| RETI | 6, or 7 when FR is restored (note i) | 40 |
| PUSH / POP | N + 1 / N + 2; a POP that loads PC N + 4 (note m); ext +1 | 34,477 |
| MUL | 1 (note e) | 25,892 |
| DIVS, DIVQ, EXP, NOP, DS = IM6, DS/FR access, mode switches, register and `[Rd]` bit ops | 1 | ~370 |
| 16-bit shifter | 1; the `MR \|=` forms 2 (note h) | 100 |
| BITOP `[A16]` | 2 | 0 |
| MULS | no bus conflict: N + 2 (FIR_MOV off) / 2N + 1 (on); conflict: 2N + 2 / 3N (note f) | 0 |
| Interrupt entry | 4, or 5 when FR is pushed (G p.56–59) | — |

Appendix D's 2.0 formulas agree with Table 6.3 for every row except RETF and RETI, where it gives
2 + PM + 2·DM (G p.189). The code uses the table (6), which also matches the POP rule of note m
(N + 4 with PC). For CALL A22 and GOTO A22 the table's 3 is taken as the whole cost: note p's
"+2 for writing PC" is applied to data operations only, since the control-flow rows list their
own totals (Jcc's 4 already includes the refill) (ASSUMPTION).

**Wait states** (code: cpu.c rd/wr and the fetch in cpu_step; soc.c bus_wait): every data access
adds the bus's wait cycles (DM), and every instruction word fetched adds them too (PM). Only the
words the instruction really has are charged (the decoder's look-ahead is free).

**Stalls** (G §6.3, code: cpu.c stall_cycles). The code keeps a small pipeline record
(cpu_t.pipe, saved in savestates as chunk `CPUP`) and adds:

| # | Vendor rule (G p.174–178) | Code |
|---|---|---|
| 1 | data read right after a data write | +1 |
| 2 | data read right after a branch | +1, only when the branch was not taken (ASSUMPTION) |
| 3 | `GOTO MR`/`CALL MR` right after R3/R4 were written; MULS whose Rs was written up to two instructions before | +1 |
| 4 | a register used as a data address right after it was written | +1 |
| 5 | R3/R4 read as an operand after MUL/MULS (the example stalls the 2nd instruction after) | +1 once, for the 1st or 2nd instruction after (ASSUMPTION: the 1st stalls too) |
| 6 | R1–R4 read in the two instructions after a bank change | +1 once |
| 7 | 16-bit shifter input/count written just before; ROL/ROR right after a flag change | +1 |
| 8 | `[++Rs]`, POP, `[BP+IM6]` whose register was written just before | +1 (same as rule 4) |
| 9 | MULS with FIR_MOV | inside the MULS count (note f) |
| 10–12 | data bus / instruction bus not ready, bus fight | the wait states above |

ASSUMPTIONS in the stall model: rules 1, 2, 4 and 8 all hold the data-address stage, so one
instruction pays at most one cycle for them together; "written" means an execute-stage result (ALU
destination, loaded register, MUL result, popped register), not a pointer update done by the
address unit (`Rs++`, the SP of PUSH/POP/CALL); stalls of different kinds add up. The vendor gives
one example per rule and no table, so these are the narrowest readings of the examples.

Where the old counts came from: before 2026-12-15 the code charged 2 + (instruction length) per
instruction, +2 for a taken branch and +10 per interrupt entry. These numbers were in the first
version of the interpreter (commit 996936b) with no source given; they are not in G or S. That was
3 cycles for a 1-word instruction against the vendor's 1 (§13, D7).

**Effect on the ROM** (obs, menu and 20 catalog games, 600 frames each, see docs/hardware.md
"Timing"): the idle loop of `wait_frames` runs at 2.8 cycles per instruction (flash-free `[A16]`
reads, a taken branch and a `PC = imm16` per pass); the busy code of a game frame averages 1.9–2.3
(3.3–3.4 before), close to the vendor's "average CPI 2" for ISA 2.0 (G p.181). The emulator now
executes about 575,000 instructions per frame instead of 400,000. No game's frame work stops
fitting in a frame.

---

## 13. Where the vendor documents and `src/` disagree

### Behaviour (`src/cpu.c`)

**D1. One shift buffer for all contexts (fixed 2026-12-14).**
- Vendor: FIQ, IRQ and user code each have their own SB (G p.70, p.150).
- Code before the fix: one SB inside `fr`, shared by everything (code: cpu.c barrel/get_sb/set_sb).
- Code now: `cpu_t.sb_ctx[3]` holds the user, IRQ and FIQ SBs. Interrupt entry parks the interrupted context's SB and loads the handler context's; RETI does the reverse. The SB field in `fr` is always the running context's. Nested IRQs share the one IRQ SB, and on a RETI that pops FR the context's SB wins over the popped FR's SB field (an assumption; the vendor documents don't say). Savestates went to version 2 to carry the three SBs (code: cpu.c sb_context, take_interrupt, K_POP).
- ROM:
  - Main-line code carries bits from one shift to the next through SB, e.g. `R4 = R4 ROR 4` … `R3 = R3 ROR 4` around a `MUL` at 0x0844D5–0x0844DA, and the same at 0x084EAA.
  - The IRQ5 frame handler calls game code that uses barrel shifts, and does not save SB.
  - The one routine that does save and restore SB, `spu_beat_handler` (0x08467A), runs *after* a `RETI`, that is in the user context, where SB really is shared.

  This pattern fits the vendor model (obs).
- **Verdict:** the ROM supports the vendor, and the code now follows it. Frames and audio of the menu and eight games (catalog 9, 23, 25, 29, 71, 120, 429, 435) over 3,000 frames each were identical before and after the fix, which fits the bug having been rare.

**D2. Flags of the 16-bit shifter.**
- Vendor: only C changes (G p.122); ROL/ROR put the bit shifted out into C (G p.123).
- Code: sets N and Z for all eight kinds, and C only for ROL/ROR (code: cpu.c do_shift16).
- ROM: every one of the 100 static uses is followed by an instruction that sets the flags again, or by RETF. Sometimes another 16-bit shift comes first (obs). No visible effect.
- **Verdict:** follow the vendor. The ROM cannot tell the two apart.

**D3. ALU operation with Rd = PC.**
- Vendor: flags are not changed (G p.61, p.67).
- Code: changes them (code: cpu.c alu via exec_data).
- ROM: 70,336 `PC = imm16` and 1,600 `PC = Rs`, all LOAD. No `PC = imm16` target starts with a conditional branch (obs).
- **Verdict:** no visible effect. Follow the vendor.

**D4. POP when SR is among the popped registers.**
- Vendor: N and Z are finally taken from the last popped register (G p.69). Read literally, RETF would set N and Z from the return address.
- Code: the popped SR stands unchanged.
- ROM: none of the 67,412 `CALL`s is followed directly by a conditional branch, and every `POP SR` is followed by an instruction that sets flags (obs).
- **Verdict:** unresolved, no ROM impact.

**D5. Interrupt sampling (fixed 2026-12-15).**
- Vendor (2.0): not at `[A16]` read/write instructions and not at RETI (G p.180).
- Code before the fix: checked before every instruction.
- Code now: no interrupt directly after an `[A16]` instruction or a RETI (code: cpu.c pipe_after, cpu_step; the reading of "at" is an ASSUMPTION, §11).
- ROM: uses `[A16]` read-modify-write on IRQ status registers, e.g. `R1 = [0x7063]; [0x7063] = R1` at 0x0080C0, and the RETI-into-handler trick in §11 (obs).

**D6. Interrupt enable bits during a handler.**
- Vendor: with nesting off, an IRQ routine is masked against other IRQs by an internal servicing state that RETI clears (G p.54, p.131). The 2.0 text does not say FR.IRQ or FR.FIQ change. (The ISA 1.3 text does say IRQ_ENABLE is cleared, G p.51–52.)
- Code: clears the enable bits on entry and restores them at RETI (code: cpu.c take_interrupt).
- Differences show up only if a handler reads FR or executes `IRQ ON`. In a 300-frame run of catalog game 34 (367 interrupt entries), no handler executed `IRQ ON` and no interrupt nested (obs).
- **Verdict:** an unconfirmed ASSUMPTION; no ROM effect seen.

**D7. Cycle counts (fixed 2026-12-15).** The code charged 2 + length per instruction. It now
charges the vendor table, wait states and stalls (§12). The frame budget in `src/soc.c` was not
tuned to the old counts: it is CPU_HZ / 60 from the PLL setting the ROM writes (docs/hardware.md
"Timing").

**D8. MULS details.**
- Vendor: S is set on overflow, and FIR_MOV moves data (G p.114).
- Code: neither (code: cpu.c do_muls).
- The ROM never uses MULS.

**D9. Ext POP register field.**
- Vendor: the field holds RH (S p.5; example `POP R12, R15`, G p.161).
- Code: treats it as RL − 1 (pops field+1 … field+N) (code: unsp.c decode_ext, cpu.c K_POP).
- Under the code's rule, `POP R8, …` cannot be encoded at all, since R7 is not in the 3-bit R8–R15 field. A field of R15 with N ≥ 1 would make cpu.c write `c->r[16]` and beyond, past the end of `r[16]` into `fr`.
- The base-POP table in S p.5 also says "RH", but it is contradicted by the RETF/RETI encodings in the same document. So the vendor table is not reliable on this point.
- The ROM has no ext instructions. **Verdict:** unverified. The array bound is now guarded (2026-12-14): words for registers past R15 are still popped (SP moves) but dropped, and a PUSH of a register outside R0–R15 pushes 0.

**D10. DIVS/DIVQ algorithm.** The vendor documents use only (G p.125–126). The code's step
functions are an inference and have never been run against ROM code. Unverified.

No disagreement was found in: the encodings of every group listed in §3–§10; the ALU flag table;
branch conditions; barrel shift results (§4.3); MUL signedness; EXP; bit operations; the
`[A16] = Rs op Rd` operand order; PUSH/POP order; CALL/RETF frame layout; the vector table.

### Disassembler (`src/unsp.c` unsp_format / fmt_data)

**E1. ss multiplies printed with a broken suffix (fixed 2026-12-14).**
- `MR = Rd * Rs` with ss printed `MR = R1 * R2ss` (25,848 lines across the 8 listings), and
  MULS ss would have printed `, ss8`.
- Vendor syntax: no suffix, or `, ss` (G p.114).
- Now: ss multiplies print no suffix; MULS always prints `, ss, N` / `, us, N` / `, uu, N`.

**E2. STORE to `[A16]` with W = 0** (op1 = 4, opN = 2).
- Vendor: the stored value is Rs (S p.9–10: STORE is `C = B` with B = Rs).
- Code: stores Rs (code: cpu.c exec_data, marked ASSUMPTION).
- Disassembler: prints `[A16] = Rd`.
- Never used in the ROM.

**E3. LOAD with W = 1** (`[A16] = Rd`, flags set) prints exactly like STORE. Never used in the
ROM.

**E4. Cosmetic.**
- The near jump `PC = imm16` prints a bare number instead of the label the traversal created.
- `[BP+n]` offsets are decimal while every other immediate is hex.

---

## 14. How often the ROM uses each group

**Method.** Instructions were counted from `build/myac220dasm ROM -b N -s symbols/bankN.sym -o
FILE` for N = 0…7. Each listed instruction was re-decoded with `unsp_decode` by a scratch counting
tool (not committed). Points to keep in mind:

- Only code that the recursive traversal reached is counted, so untraced code is missing.
- Each bank has its own copy of the 0x8000–0x1FFFF window, so code common to all banks (boot, IRQ stubs, libraries) is counted once per bank. That is why, for example, RETI shows 5 in every bank.

| Group | b0 | b1 | b2 | b3 | b4 | b5 | b6 | b7 | total |
|---|--:|--:|--:|--:|--:|--:|--:|--:|--:|
| Data ops, all modes (incl. `PC = ...`) | 320,470 | 431,173 | 237,189 | 386,619 | 284,122 | 290,297 | 53,256 | 52,518 | 2,055,644 |
| · mode `[BP+imm6]` | 30,372 | 38,625 | 15,500 | 30,146 | 23,380 | 24,741 | 3,693 | 2,943 | 169,400 |
| · mode `imm6` | 54,346 | 65,071 | 39,369 | 51,784 | 46,746 | 37,947 | 9,876 | 10,929 | 316,068 |
| · mode `{D:}[Rs@]` | 79,503 | 111,023 | 58,031 | 101,666 | 70,038 | 73,611 | 13,229 | 12,703 | 519,804 |
| · mode `Rs` | 66,037 | 103,954 | 55,898 | 98,299 | 69,584 | 79,841 | 13,550 | 10,120 | 497,283 |
| · mode `Rs SFT n` (barrel) | 3,786 | 5,381 | 2,937 | 3,229 | 2,264 | 3,661 | 404 | 521 | 22,183 |
| · mode `imm16` | 62,016 | 82,092 | 46,497 | 82,383 | 53,171 | 59,096 | 9,400 | 11,035 | 405,690 |
| · mode `[A16]` read (W=0) | 14,944 | 16,635 | 10,832 | 12,205 | 11,155 | 7,236 | 1,765 | 2,010 | 76,782 |
| · mode `[A16]` write (W=1) | 9,466 | 8,392 | 8,125 | 6,907 | 7,784 | 4,164 | 1,339 | 2,257 | 48,434 |
| · mode `[A6]` | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | **0** |
| Conditional branches (Jcc) | 14,287 | 16,921 | 10,457 | 14,384 | 11,867 | 10,016 | 2,128 | 2,285 | 82,345 |
| JMP (short) | 10,616 | 12,926 | 8,239 | 10,620 | 9,381 | 7,163 | 1,711 | 1,929 | 62,585 |
| CALL A22 | 13,253 | 12,383 | 8,981 | 10,263 | 9,348 | 7,332 | 2,221 | 3,631 | 67,412 |
| GOTO A22 | 53 | 42 | 24 | 40 | 53 | 53 | 20 | 6 | 291 |
| CALL MR / GOTO MR | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | **0** |
| RETF | 1,984 | 2,639 | 1,677 | 1,736 | 2,094 | 1,222 | 571 | 658 | 12,581 |
| RETI | 5 | 5 | 5 | 5 | 5 | 5 | 5 | 5 | 40 |
| PUSH (base) | 5,171 | 3,899 | 2,322 | 3,491 | 2,657 | 2,453 | 797 | 837 | 21,627 |
| POP (base, not RETF/RETI) | 2,076 | 2,667 | 1,702 | 1,761 | 2,120 | 1,249 | 596 | 679 | 12,850 |
| MUL ss | 3,904 | 5,413 | 2,530 | 5,301 | 4,381 | 3,990 | 126 | 203 | 25,848 |
| MUL us | 15 | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 22 |
| MUL uu | 5 | 5 | 1 | 1 | 5 | 5 | 0 | 0 | 22 |
| MULS (any) | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | **0** |
| 16-bit shifter | 15 | 15 | 13 | 13 | 15 | 15 | 7 | 7 | 100 |
| EXP | 12 | 12 | 7 | 7 | 16 | 16 | 3 | 1 | 74 |
| DIVS / DIVQ | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | **0** |
| NOP | 10 | 7 | 5 | 5 | 5 | 5 | 5 | 5 | 47 |
| BREAK | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | **0** |
| DS = imm6 | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 8 |
| DS = Rs / Rs = DS | 32 | 15 | 15 | 15 | 15 | 15 | 15 | 15 | 137 |
| FR = Rs / Rs = FR | 2 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 2 |
| INT OFF/IRQ/FIQ/FIQ,IRQ | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 8 |
| IRQ ON/OFF | 9 | 7 | 7 | 7 | 7 | 7 | 7 | 7 | 58 |
| FIQ ON/OFF | 6 | 4 | 4 | 4 | 4 | 4 | 4 | 4 | 34 |
| FIR_MOV, FRACTION, SECBANK, IRQNEST | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | **0** |
| Bit ops (TSTB/SETB/CLRB/INVB, all forms) | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | **0** |
| ISA 2.0 extended (0xFF80) | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | **0** |
| **All instructions** | 371,927 | 488,136 | 273,181 | 434,275 | 326,098 | 323,850 | 61,475 | 62,793 | 2,341,735 |

### More detail (8-bank totals)

**Data operations by op:**

| Op | Count |
|---|--:|
| LOAD | 1,170,458 |
| ADD | 414,375 |
| STORE | 349,174 |
| CMP | 77,490 |
| SUB | 21,709 |
| NEG | 10,317 |
| AND | 6,840 |
| OR | 2,586 |
| ADC | 1,315 |
| SBC | 691 |
| XOR | 352 |
| TEST | 337 |

**Writes to PC:** `PC = imm16` 70,336; `PC = Rs` 1,600. No other ALU operation writes PC.

**`D:` prefix:** rare. Only 72 `LD D:[Rs++]`, 97 `LD D:[Rs]` and 8 `ST D:[Rs++]`. All other
indirect accesses are in page 0.

**Barrel shift kinds with LOAD:**

| Kind | Count |
|---|--:|
| LSL | 11,708 |
| ASR | 6,166 |
| LSR | 3,903 |
| ROR | 158 |
| ROL | 70 |

A few more appear with ADD, OR and TEST.

**16-bit shifter:**

| Kind | Count |
|---|--:|
| LSR | 34 |
| LSL | 20 |
| LSROR | 20 |
| LSLOR | 12 |
| ASR | 8 |
| ASROR | 6 |
| ROL / ROR | 0 |

**Push/pop through a pointer other than SP:** `POP R3, R4 FROM [R4]` and `POP R1, R2 FROM
[R2]`, 32 in total. The compiler uses them as a 2-word load: it sets the pointer to address − 1
first, e.g. 0x09EC0D–0x09EC0F.

**Never used anywhere:** JMI, JVC, `[A6]`, MULS, DIVS, DIVQ, BREAK, CALL MR, GOTO MR,
FIR_MOV, FRACTION, SECBANK, IRQNEST, all bit operations, all 0xFF80 extended instructions (so
R8–R15 too), and STORE/LOAD forms whose `[A16]` direction is ambiguous (E2/E3).

### Executed at run time (obs: emulator traces)

An instruction trace (`myac220emu -x`) was summarised for two runs: the menu (60 frames) and
catalog game 34 (300 frames). Instructions seen executing include:

- `NOP` (12,028 in the menu)
- `IRQ ON/OFF` and `FIQ ON/OFF`
- `RETI` (one per interrupt: 60 in the menu, 367 in game 34)
- `DS = Rs`, `Rs = DS`, `D:[Rs++] = Rs`
- `R2 = EXP R4` (5,186 in game 34)
- 16-bit `ASR`/`LSL`/`LSR` and all three `MR |=` forms
- `Rs = FR` / `FR = Rs` (67 each, in the beat handler)
- barrel `ROL`/`ROR`
- `PC = Rs` and `GOTO A22`

Neither run hit an invalid opcode, and neither had a nested interrupt.

---

## 15. Other idioms worth knowing when reading the listings (obs)

- **32-bit add and subtract** are done with ADC/SBC pairs, often walking a pointer: `R1 += [Rs++]` then `R2 += [Rs--], carry`. The counts of `ADD [Rs++]` and `ADC [Rs--]` are equal (247 each), as are `SUB [Rs++]` and `SBC [Rs--]` (488 each). There is no single 32-bit ALU instruction in any ISA version (S p.4–5).
- **Indirect far call through RETF** at 0x008019. Push a return address and SR, then the target's PC and SR, then `RETF`.
- **Entering a handler with RETI** at 0x084662: push an address and an SR value, then `RETI` (§11).
- **`R1 = SR & 0xFFC0`** builds an SR value with CS = 0 for those frames.
- **`EE00`** ("JMP +0") and `F165` (`NOP`) appear as padding after unconditional jumps. The traversal leaves them as `.DW`.

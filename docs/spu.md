# GPL16250-family SPU (sound): implementation spec (clean-room, from vendor docs)

Status: spec from vendor docs, implemented in `src/spu.c` (see §7 for what the emulator does and what is assumed).

**Markers.** Every statement is marked:
- **DOCUMENTED [x p.N]**: stated in vendor document [x] at that page or section.
- **OBSERVED**: seen in this ROM's code (bank 0 disassembly) or in an emulator I/O trace.
- **INFERRED**: my deduction, not stated anywhere.
- **UNKNOWN**: no source found.

Register descriptions are in my own words. No emulator source code (MAME `spg2xx_audio.cpp`,
`generalplus_gpl16250*.cpp`, etc.) and no wiki that restates emulator code was read. Two
community pages that came up in searches were skipped for that reason: a GitHub "unsp/spu/overview.md"
by a MAME developer, and a VTech wiki SPU page.

---

## 1. Sources

| Tag | Document | What it covers |
|-----|----------|----------------|
| **[G]** | GeneralPlus, *GPL32900A Programming Guide*, Preliminary V0.1, Dec. 21 2010 (file `GPL32900AV01_pro.pdf`; the same document `docs/ppu.md` cites as [G]). Printed page N = PDF page N. No public URL could be re-verified in this session (`generalplus.com/rmf/GPL32900AV01_pro.pdf` returns 404). | **Ch. 29 "SPU Introduction", p.538–611**: the 32-channel SPU of the same generation. Register list (p.542–548), attribute/phase SRAM (p.549–550, 585–609), control flags, beat counter, envelope, compressor, pitch bend, LFO/DVB/DAM, tone modes including ADPCM36, programming tips and flow (p.610–611). The text itself uses the 16-bit addresses 0x7B81, 0x7B84, 0x7B85, 0x7B8E, 0x7B9A and 0x7C03/0x7C05 (p.540, 551, 556), so the chapter was written with the 16-bit register file in mind. **Main source.** |
| **[H]** | GeneralPlus `GPL951_Body.h`, "header file … for GPL951XXUA and GPL951XXUB Series", V0.4 (the local copy `docs/ppu.md` cites as [H]). Public copy of the assembler version of the same vendor header, V1.4: <https://github.com/GMMan/unsp-monitor/blob/master/GPL951_body.inc> (lines 1466–1516: SPU, line 49: `P_SPU_Base = 0x7B80`, line 543: beat IRQ flag). | 16-bit names and addresses for the **16-channel** SPU of the GPL951: `P_SPU_Ctr*` at 0x7B80–0x7B9F, `P_SPU_Ch*` at 0x7C00 (+0x80) and 0x7E00 (+0x280). Also `P_BankSwitch` = 0x7810, `P_Audio_Ctrl_Base` = 0x78F0, beat IRQ = IRQ4 (`C_BEAT_IRQ4`). |
| **[S]** | Sunplus, *SPG290 Programming Guide* v0.5 (title page 2005/10/1; page footers say v0.2, Aug 25 2005), ch. 12 "Sound Process Unit – SPU", p.112–148. <https://ds0.me/ds/spg290.pdf> | Older 24-channel version of the same SPU with 32-bit byte addresses (registers 0xD000, attribute SRAM 0xC000, phase SRAM 0xC800). Same fields as [G], plus the 8-bit-PCM byte-order example (p.137) and the frame-rate derivation 54 MHz / (32 ch × 6 T) = 281.25 kHz (p.145). Its compressor text (p.125 VolSel table, p.126–129 compressor) is a fuller copy of [G] p.573–577 and has the consistent version of the VolSel/threshold table (§2.8). Used to confirm [G] and to fill gaps. Its text still uses the old SPG2xx port names (30x0H…, 3101H, 3405H). |
| **[P]** | GeneralPlus product page for GPL95100UB/UB1. <https://www.generalplus.com/GPL95100UBUB1-QAzCG-phLVkBJ3LN4721SVpnSNproduct_detail> | "16-channel sound process unit (SPU)", "16 hardware PCM/ADPCM channels", two 16-bit DACs. Confirms [H] describes a 16-channel part, so the 32-channel layout comes from [G]. |
| **[U]** | Sunplus/GeneralPlus *unSP Programmer's Guide* V1.0, Nov. 26 2007 (local copy used for the CPU work), PDF p.173, note (i) under the instruction-cycle table. | "RETI: IRQ interrupts with IRQNEST ON must restore FR from stack". Matters for the beat IRQ (see §6.3). |
| **[D]** | GeneralPlus datasheets that list ADPCM36 as an SPU format: GPL95100UA ("Each channel of SPU supports PCM8/ PCM16/ ADPCM36", page 12 of the alldatasheet copy, <https://www.alldatasheet.com/html-pdf/1146009/GENERALPLUS/GPL95100UA/10265/12/GPL95100UA.html>) and GP326813A ("Each channel of SPU can support PCM8/ PCM16/ ADPCM36 and a dynamic volume compressor is also embedded to enlarge the overall volume", <https://www.alldatasheet.com/html-pdf/1146274/GENERALPLUS/GP326813A/9398/11/GP326813A.html>). Seen as search-result text only; the pages refused direct fetching (HTTP 403). | That ADPCM36 is a real SPU format of this family. Neither gives its layout. |
| **[I]** | Interactive Multimedia Association, IMA/DVI ADPCM recommended practice (scanned): <https://www.cs.columbia.edu/~hgs/audio/dvi/IMA_ADPCM.pdf>. Step and index tables as given at <https://wiki.multimedia.cx/index.php/IMA_ADPCM> (a codec wiki, not emulator-derived). | The 4-bit ADPCM algorithm. **Not a GeneralPlus document.** It is used only because the ROM's data matches it (§2.7, OBSERVED). |

No vendor document found:
- The SPU's own **ADPCM** and **ADPCM36** decode algorithms. [G] and [S] name them but do not
  define them. §2.7 gives what the ROM shows.
  - Searched (Dec. 2026): GeneralPlus/Sunplus ADPCM36, SACM, SPU application notes, the GPL951,
    GPL95100, GP326813A, GPL162006A and GPL32900A documents. Only datasheet feature lists [D] and the
    register/tone-mode pages of [G]/[S] mention ADPCM36. The local *GPL162002A/162003A Programming
    Guide* (V1.0, Dec. 2006) has no SPU at all (its ch. 10 is a DAC). A GPLB3x programming guide copy
    (<https://dmitry.gr/images/pixter-GPLB3x_ProgrammingGuide.pdf>) is a 10-page image-only excerpt
    without an SPU chapter.
  - Not read, by rule: emulator sources and third-party decoders that the searches showed
    implementing ADPCM36 (a GitHub GeneralPlus emulator crediting "ADPCM36 predictor research", and
    a game reverse-engineering repository describing a GeneralPlus "DRM" ADPCM36 container).
- A **GPL16250 datasheet or programming guide**. A fan wiki says GPL162xx datasheets were removed
  from GeneralPlus' site. A search snippet lists a GPF32001A ("u'nSP 2.0 … 32 channels SPU"), but
  that product page returned an empty body, so it is unverified and not used.
- The **DAC / audio output** path of the GPL16250. [H] has a GPL951 audio block at 0x78F0. This ROM
  writes 0xB000 to 0x78F0 once (pc 0A532D; [H] names: CHA_En | DACB_En | bit 15). Whether that
  applies to this chip is UNKNOWN.

---

## 2. SPU address map for this chip family

### 2.0 Mapping rule
- [G] gives SPU offsets 0x0E00–0x0EFC (registers), 0x0F00–0x0F1C (DVB), 0x1000–0x17FC (attribute
  SRAM) and 0x1800–0x1FFC (phase SRAM), with 32-bit spacing (DOCUMENTED [G] p.539, 545–550).
  **16-bit word address = 0x7800 + offset/4.** This gives 0x7B80 / 0x7BC0 / 0x7C00 / 0x7E00.
  - DOCUMENTED [H] for 0x7B80 (`P_SPU_Base`), 0x7C00 (`+0x80`) and 0x7E00 (`+0x280`).
  - [G] itself quotes 0x7B85, 0x7B8E and 0x7B9A for fields at 0x0E14, 0x0E38 and 0x0E68
    (p.551, 556), which fits the rule.
  - OBSERVED: the ROM uses every one of these ranges (§3).
- [S] (24 channels) puts the channel 16–23 register bank at +0x400 bytes. On the 32-channel parts it
  is at 0x0E80, which maps to **0x7BA0** (DOCUMENTED [G] p.547; OBSERVED: the ROM writes 0x7B80 and
  0x7BA0 together, and adds 0x20 to the register pointer for channels ≥ 16 at 0850E8, 084459, 085131).
- **Channels: 32** (DOCUMENTED [G] p.538; OBSERVED: the init loop at 08523C–085256 clears 32
  attribute and 32 phase blocks, and the driver keeps its channel count in RAM 0x1EA4 = 0x20).
- Per-channel stride: 16 words in both SRAMs (0x40 bytes in [G]).
  - Channel x attribute block: **0x7C00 + 16·x** (0x7C00–0x7DFF).
  - Channel x phase block: **0x7E00 + 16·x** (0x7E00–0x7FFF).

### 2.1 Global registers, channels 0–15 (0x7B80–0x7B9F). [H] names; fields DOCUMENTED [G] p.545–546, 551–580

| Addr | [H] name | Bits / meaning |
|------|----------|----------------|
| 7B80 | P_SPU_CtrChEn | ChEn[15:0]: channel enable. Writing 0 to a bit sets that channel's stop status ([S] p.121). A channel disabled this way stops at the next tone-colour zero crossing ([G] p.610). |
| 7B81 | CtrMainVol | Vol[6:0], master volume after the mixer ([G] p.555). |
| 7B82 | CtrChFiqEn | per-channel FIQ enable. |
| 7B83 | CtrChFiqSts | per-channel FIQ status, write 1 to clear. [G] p.561: set when the channel reaches an **end code**. [S] p.121 says "at the channel sample rate"; the two disagree. |
| 7B84 | CtrBeatBase | BeatBaseCnt[10:0]. |
| 7B85 | CtrBeatCnt | 15 BIE (beat IRQ enable; writing 0 clears the beat IRQ), 14 BIS (read: beat IRQ pending = **IRQ4**), 13:0 BeatCnt ([G] p.556–557). |
| 7B86–7B89 | CtrEnvClkSel0–3 | 4 bits per channel: ch0 = 7B86[3:0], ch1 = [7:4] … ch15 = 7B89[15:12] ([G] p.565–566). |
| 7B8A | CtrEnvRampDown | write 1: start the fast ramp-down of EDD to 0 (uses RampDownClk and RampDownOffset) ([G] p.571). |
| 7B8B | CtrChStopSts | read 1 = stopped; **write 1 = clear the stop status** ([G] p.554). |
| 7B8C | CtrChZeroCrossEn | 1 = EDD changes only at tone-colour zero crossings ([S] p.124). |
| 7B8D | CtrFlag | 15 Saturate (W1C; set when the output clips, [G] p.551, [S] p.126), 13 ENDAM (global amplitude-modulation enable), 11 CompEn, 10 NoHigh (1 = high-quality interpolation off), 9 NoInt (1 = interpolation off), 7:6 VolSel (single-channel share: 00 = 1/32, 01 = 1/8, 10 = 1/2, 11 = 1), 5 FOF (overflow flag, W1C), 3 Init (write 1 = initialise the channel accumulators) ([G] p.551–552). |
| 7B8E | CtrDummy (= compressor) | 15 Peak (1 = peak, 0 = RMS), 14:8 Threshold (01–7F; compression starts at level Threshold/0x80), 7:6 AttScale (×1/×4/×16/×64), 5:4 RelScale (same), 3 DisZC, 2:0 Ratio (0 = 1/2 … 6 = 1/8, 7 = limiter) ([G] p.576; [S] p.126–129). See §2.8. |
| 7B8F | CtrChSts | read 1 = channel busy (playing) ([G] p.554). |
| 7B90 / 7B91 | CtrWaveInL/R | software-channel samples mixed into the output ([G] p.557). |
| 7B92 / 7B93 | CtrWaveOutL/R | final 16-bit mixer output, readable ([G] p.557–558). |
| 7B94 | CtrChRepeatEn | envelope repeat enable ([G] p.566). |
| 7B95 | CtrChEnvMode | **0 = automatic envelope, 1 = manual** ([G] p.565). [S] p.131 states the opposite; the ROM's use agrees with [G] (§3, OBSERVED). |
| 7B96 | CtrChToneRelease | write 1: finish the current loop, then play the release part to its end. Cleared when the channel stops ([G] p.558). |
| 7B97 | CtrChEnvIrqSts | envelope IRQ status, W1C. Set when IrqEn = 1 and EAoffset = IrqFireAddress ([G] p.567). |
| 7B98 | CtrChPitchBendEn | enables pitch bend toward TargetPhase ([G] p.562). |
| 7B99 | – | none in [G]. [S] p.118 has Phase_Soft here (software-channel phase). UNKNOWN. |
| 7B9A | CtrAttRelTime | 15:8 AttackTime, 7:0 ReleaseTime for the compressor. Real time = value × scale × ≈1.5 ms ([G] p.574, 577; [S] p.127–128: "14-bits wide"). See §2.8. |
| 7B9B–7B9E | – | none in [G]. [S] has a digital EQ here. UNKNOWN. |
| 7B9F | CtrWaveBankAddr | BankAddr[8:0], "wave table's bank address" ([G] p.546). See §2.6. |

### 2.2 Global registers, channels 16–31 (0x7BA0–0x7BBF) and DVB (0x7BC0–0x7BC7). DOCUMENTED [G] p.543–544, 547–548

| Addr | [G] name | Meaning |
|------|----------|---------|
| 7BA0 | P_SPU_CH_EN_HI | ChEn[31:16] |
| 7BA2 / 7BA3 | CH_FIQ_EN_HI / CH_FIQ_STATUS_HI | as 7B82/7B83 |
| 7BA5 | POST_WAVE_CONTROL | 15 PWEN, 14 PWDS (÷6 down-sample), 12 PWCK (288 kHz post-wave clock), 11 PWIE, 10 PWIS (IRQ4), 7 PWSE, 6 PWSIL, 0 PWFOV ([G] p.577). Not used by this ROM. |
| 7BA6–7BA9 | ENV_CLK_CH16_19 … CH28_31 | as 7B86–7B89 |
| 7BAA | ENV_RAMP_DOWN_HI | as 7B8A |
| 7BAB | CH_STOP_STATUS_HI | as 7B8B |
| 7BAC | CH_ZC_ENABLE_HI | as 7B8C |
| 7BAF | CH_STATUS_HI | as 7B8F |
| 7BB0 | Time Code (hhmm) | read-only ID ([G] p.547) |
| 7BB1 | Date Code (MMDD) | read-only ID ([G] p.547). The ROM compares it with 0x0614 (§3). |
| 7BB2 / 7BB3 | POST_WAVE_OUT_L/R | post-processing output port |
| 7BB4–7BB8 | REPEAT_EN_HI, ENV_MODE_HI, TONE_RELEASE_HI, IRQ_STATUS_HI, PITCH_BEND_EN_HI | as 7B94–7B98 |
| 7BBD | – | not in [G]. The ROM sets bit 15 here just before reading 7BB1. UNKNOWN (INFERRED: maybe an unlock for the ID registers). |
| 7BC0–7BC7 | P_SPU_DVB0–7 | 4 bits per channel: depth of the frequency vibration (0 = off, 1..F = ±0.20 % … ±2.93 %) ([G] p.580–584). |

### 2.3 Attribute SRAM, channel x at 0x7C00 + 16·x. Bit layout DOCUMENTED [G] p.549, 587–602 ([S] p.133 agrees)

| +off | [H] name | Bits |
|------|----------|------|
| +0 | ChWaveAddr | Waddr[15:0]: start address of the wave (tone colour) |
| +1 | ChMode | 15 ADPCM, 14 16M (ToneColor16: 1 = 16-bit), 13:12 ToneMode, 11:6 LoopAddr[21:16], 5:0 Waddr[21:16] |
| +2 | ChLoopAddr | LoopAddr[15:0] |
| +3 | ChPan | 14:8 Pan[6:0], 6:0 ChVolume (velocity)[6:0] |
| +4 | ChEnvelop0 | 15 "Repeat Period" (meaning undocumented), 14:8 EnvTarget, 7 EnvSign (1 = decreasing), 6:0 EnvInc |
| +5 | ChEnvelopData | 15:8 EnvCnt, 6:0 EDD (current envelope level). EDD reaching 0 stops the channel. |
| +6 | ChEnvelop1 | 15:9 RpCnt, 8 Rpt (repeat), 7:0 EnvLoad (reload value for EnvCnt) |
| +7 | ChEnvelopSeg | 15:7 IrqFireAddress[8:0], 6 IrqEn, 5:0 Eaddr[21:16] |
| +8 | ChEnvelopOffset | Eaddr[15:0]: envelope table address |
| +9 | ChWaveData0 | WDD0 / "WDD1": previous sample. Must be 0x8000 for ADPCM36 ([G] p.591). |
| +A | ChEnvelopLoop | 15:9 RampDownOffset (EDD decrement per ramp-down step), 8:0 EAoffset (envelope repeat offset) |
| +B | ChWaveData1 | WDD: current sample. 8-bit data sits in bits 15:8 ([G] p.592). In S/W tone mode the CPU writes it. |
| +C | – | – |
| +D | ChAdpcmSel | 15 ADPCM36 (0 = original ADPCM, 1 = ADPCM36), PointNum[4:0] = number of points in the first ADPCM36 frame minus 1. [G] p.593 prints the field as "[14:9]" for a 5-bit value. OBSERVED value 0xBE00 implies **bits 13:9**. |
| +E | (WLAddrH) | 11:6 LoopAddr[27:22], 5:0 Waddr[27:22] ([G] p.591). Not in [H]. |
| +F | (EAddrH) | 5:0 Eaddr[27:22] ([G] p.601). Not in [H]. |

ToneMode ([G] p.587–588):
- 00 = S/W: the CPU supplies WDD.
- 01 = H/W auto-end: play until the end code, then stop.
- 10 = H/W auto-repeat: on the end code, jump to LoopAddr. With ADPCM36, the loop area is ADPCM36.
- 11 = H/W auto-repeat 1: as 10, but with ADPCM36 the loop area is PCM (8- or 16-bit, chosen by 16M).

End codes are 0xFF (8-bit) and 0xFFFF (16-bit and ADPCM words).

Plain ADPCM ([G] p.587):
- Only auto-end and auto-repeat work.
- On the 0xFFFF end code the hardware clears the ADPCM bit. Everything after the first region,
  including the loop area, is then PCM in the format set by 16M.

### 2.4 Phase SRAM, channel x at 0x7E00 + 16·x. DOCUMENTED [G] p.550, 602–609; names [H]

| +off | [H] name | Bits |
|------|----------|------|
| +0 | ChPhaseHi | 2:0 Phase[18:16]; 12:3 LFO Counter1 (internal; clear it when using DVB/DAM) |
| +1 | ChPhaseAccumHi | 2:0 PhaseAcc[18:16]; 12:3 LFO Counter2 |
| +2 | ChTargetPhaseHi | 2:0 TargetPhase[18:16]; 12:3 LFO Setting. LFO frequency = 281.25 kHz / (2048·(setting+1)). |
| +3 | ChRampDownClk | 2:0 RampDownClk (000 = one step per 0.738 ms … 110/111 = 1.513 s); 12:8 DAM (amplitude-modulation depth) |
| +4 | ChPhase | Phase[15:0] |
| +5 | ChPhaseAccum | PhaseAcc[15:0]. [G] recommends initialising it to 0x7FFFF for the lowest start latency. |
| +6 | ChTargetPhase | TargetPhase[15:0] |
| +7 | ChPhaseControl | 15:13 PhaseTimeStep (000 = one step per 0.114 ms … 111 = 14.549 ms), 12 Sign (1 = decrease), 11:0 PhaseOffset (pitch-bend step) |
| +8..+F | – | unused |

### 2.5 Pitch, timing, output rate
- **Frame rate (sample-processing rate) = 281.25 kHz.** DOCUMENTED [G] p.538, 556, 603.
  - [S] p.145 derives it as 54 MHz / (32 ch × 6 clocks).
  - **Phase = Fs · 2^19 / 281 250.** Each frame, PhaseAcc += Phase. INFERRED: a new sample is
    fetched each time PhaseAcc passes 2^19, so 0x80000 means one sample per frame.
  - OBSERVED: the SFX code at 0844D6 computes Phase = Fs × 477 / 256, i.e. 2^19 / 281 375. That agrees
    with 281.25 kHz to 0.05 %.
  - The maximum service rate is about 2500 k sample fetches/s in total. FOF is set if it is exceeded
    ([G] p.552).
- **Beat counter** ([G] p.556–557):
  - The beat base count is decremented every 4 frames and reloaded from BeatBaseCnt when it reaches 0.
  - Each such reload decrements BeatCnt.
  - When BeatCnt reaches 0, BIS is set and IRQ4 is raised if BIE = 1.
  - Period = BeatBaseCnt × BeatCnt × 4 / 281 250 s.
  - OBSERVED: the ROM sets BeatBaseCnt = 0x160, a tick of ≈5.01 ms, and writes each MIDI event's
    delta time to BeatCnt.
  - [G] p.556 draws the IRQ as the condition "BeatCnt == 0" and does not say what writing BeatCnt = 0
    with BIE = 1 does. OBSERVED (code): the music driver does exactly that and then waits for the
    next beat IRQ, on a song loop (bank 0 0x0847E4 / bank 6 0x02434D: R1 = 0, then
    0x7B85 = R1 | 0xC000) and on resume (`spu_music_resume`, bank 0 0x084A13: 0x7B85 = 0xC000).
    INFERRED: with BIE = 1 and BeatCnt = 0, BIS is set at the next base-count reload (one tick later).
    See §7.
- **Envelope clock** ([G] p.564): EnvClkSel = n (0..11) means EnvCnt counts once per 4·2^(n+2)
  frames (setting 3 ≈ 2.2 kHz). Settings 12–15 behave like 11.
  - Each EnvCnt underflow: EDD ± EnvInc, clamped at the target, and EnvCnt reloads from EnvLoad.
    So the step period is (EnvLoad+1) clock ticks ([G] p.595 example).
  - When EDD reaches EnvTarget, automatic mode loads the next Envelope0/Envelope1 pair from the table
    at Eaddr. If Rpt = 1, a loop-control word follows; the hardware repeats from EAoffset RpCnt times
    ([G] p.595–597).
- **Pitch bend** (PitchBendEn = 1): every PhaseTimeStep, Phase moves by ±PhaseOffset until it reaches
  TargetPhase ([G] p.605).
- **Mixing** ([G] p.540, 594; [S] p.115, 138):
  - Each channel: WDD × EDD, then multiplied by PanL and PanR.
    - Pan < 64: PanL = 0x7F·Vol, PanR = 2·Pan·Vol.
    - Pan ≥ 64: PanL = 2·(127−Pan)·Vol, PanR = 0x7F·Vol.
  - Sum all channels plus WaveIn, scale by VolSel, run the compressor, then multiply by MainVol.
  - VolSel gives a single channel 1/32, 1/8, 1/2 or 1 of full scale (×1, ×4, ×16, ×32) ([G] p.552;
    [S] p.125, which adds 1/16 … 2 and 1/8 … 4 for its 16- and 8-channel modes).
  - With VolSel = 00 the sum of 32 full-scale channels cannot overflow ([G] p.555).
- **Interpolation**: with NoInt = 0, samples are smoothed when Phase < 0x10000. NoHigh = 0 adds
  "phase-jitter" compensation ([G] p.551–552). The exact filters are UNKNOWN. INFERRED: linear
  interpolation between WDD0 (previous) and WDD using the PhaseAcc fraction is a reasonable model.
- **DAC rate**: UNKNOWN for the GPL16250. [G] p.577 has a 288 kHz post-wave clock with an optional
  ÷6 (48 kHz) for the DMA output. INFERRED plan: run at 281.25 kHz and resample to the host rate.
  Mono or stereo speaker: UNKNOWN; mixing L+R is safe.

### 2.6 Sample addresses (above 64 K words)
- Wave, loop and envelope addresses are **word addresses**: 22 bits in the attribute block, plus
  bits 27:22 in +E/+F on [G]-generation parts. The SPU is not limited to 64 K banks (DOCUMENTED [G]
  p.538, 549).
- BankAddr (7B9F) adds bits above that. [G] does not say exactly how.
  - OBSERVED: the ROM writes 7B9F = (first word of its sound-library table) >> 6 (0852AB–0852B0).
  - That table word is a segment number (address bits 31:16), so BankAddr carries address bits ≥ 22.
  - The ROM never writes attribute +E/+F (its init clears only +0..+B).
  - INFERRED working formula: `addr = (BankAddr << 22) | (Waddr[27:22] << 22) | Waddr[21:0]`. The two
    forms agree whenever one of the two high fields is 0, which is the only case this ROM produces.
    In every observed run BankAddr was 0.
- OBSERVED: the SPU address is the CPU's flat data address. The driver reads a sample's 20-word header
  through `DS:offset` and then writes the same segment (masked to 6 bits) and offset + 0x14 as Waddr
  (084461–084469).
  - In the emulator's mapping, word address A is flash word A − 0x20000 of the current 8 M-word flash
    bank (`soc_ppu_read`).
  - This was checked: the decoded ADPCM attack of one instrument continues exactly into its PCM loop
    (§2.7).
- **0x7810 is not an SPU register.**
  - [H] names it `P_BankSwitch`.
  - OBSERVED pattern (e.g. 084219–08422D, 0853AE–0853E0): for a segment ≥ 0x20 the code writes
    0x7810 = seg >> 5, uses DS = 0x20 | (seg & 0x1F), and afterwards restores 0x7810.
  - INFERRED: it pages the CPU's 0x200000–0x3FFFFF data window. The SPU, which takes 22-bit addresses
    and BankAddr, does not use it. The sound code touches it only to read sample headers and tables.
  - The current emulator ignores 0x7810. A separate task should check this.

### 2.7 Sample formats
- **8-bit PCM**: unsigned, 0x80 = zero, 0xFF = end code, so data cannot be 0xFF.
  - Two samples per word, **low byte first** (DOCUMENTED [S] p.137 example: word 0x9080 plays 0x80
    then 0x90; [G] p.588 has the same table).
  - Loop addresses are word addresses. INFERRED: a loop always starts on a word boundary.
- **16-bit PCM**: one sample per word, offset binary (0x8000 = zero, INFERRED from the "middle level
  0x8000" init values, [G] p.610). 0xFFFF = end code.
- **ADPCM (original, ADPCM36 = 0)**: [G]/[S] say only "4-bit ADPCM". [S] p.143: "original algorithm
  in SPF32/SPF16/SPG200/SPG230, ≈32 kbyte/s". **No vendor definition found.**
  - OBSERVED and verified in a scratch test: the data decodes as **standard IMA ADPCM** ([I]): 89-entry
    step table, index table {−1,−1,−1,−1,2,4,6,8}, diff = step>>3 + bits, sign in bit 3, predictor
    clamped to 16 bits.
    - Four codes per word, **low nibble first**.
    - Initial predictor = (word at start address) − 0x8000. The driver starts Waddr one word later and
      puts that first word into WDD0 and WDD.
    - Initial step index = 0.
    - The ADPCM part ends at a 0xFFFF word.
  - Test: one MIDI instrument (ADPCM attack, 8-bit PCM loop). The last 601 decoded samples match the
    601-sample PCM loop with a mean error of 1.0 LSB (8-bit) and a maximum of 6. Decoding high nibble
    first does not match.
  - INFERRED: the hardware works this way (initial predictor taken from WDD, index reset at channel
    start).
- **ADPCM36** (ADPCM36 = 1): a frame format with a "Final" flag per frame ([G] p.588–589). The frame
  layout and decoding are **UNKNOWN** (no document, §1). What is documented: ChAdpcmSel bit 15 and
  PointNum (points in the first frame), WDD0 must be 0x8000 ([G] p.591–593, [S] p.142), ToneMode 10
  loops ADPCM36 frames, ToneMode 11 needs a 0xFFFF after the attack's final frame and loops PCM
  ([G] p.588–589).
  - **This ROM never plays ADPCM36** (OBSERVED):
    - The only code that sets ChAdpcmSel ≠ 0 is `R2 = 0xBE00; [BP+13] = R2` in the driver's sample
      set-up, taken only when sample-header word 16 has both 0x40 (ADPCM) and 0x80 (ADPCM36): bank 0
      0x084482 (sfx), 0x084B70 (note), 0x084E2C (drum), and one sfx copy per other bank (bank 1
      0x0A9BEE, 2 0x03F00F, 3 0x09E086, 4 0x076583, 5 0x076AD8, 6 0x023FEB, 7 0x020304). No other
      code writes 0xBE00, and nothing else in the listings addresses ChAdpcmSel directly.
    - A scan of the whole 128 MiB image for the "SPF2ALP\0" sample-header magic finds 2165 headers
      (the 1352 sfx + 581 instrument + 232 drum samples of docs/assets.md). Flags: 0x05 ×936,
      0x14 ×82, 0x15 ×429, 0x44 ×499, 0x45 ×219; **none has 0x80**.
    - A run of the menu and all 220 catalog entries (`MYAC_SPU_TRACE=2`, 1500 frames each, start
      pressed at frames 200 and 400 and button 0x100 held from 600 to 900) logged 81 937 channel
      starts. Every one had ChAdpcmSel = 0x0000, and no non-zero write to any ChAdpcmSel was logged.
      (Two puzzle games, catalog 437 and 440, started no channel in that time.) The same runs
      wrote 0x7B8D = 0x08C8, 0x7B8E = 0x823D and 0x7B9A = 0x02FF in every game and no other value.
  - So the format cannot be derived from this ROM's data either. `src/spu.c` does not guess: a
    channel started with ADPCM and ADPCM36 set stops at once (as if it held only an end code) and
    logs a line, instead of decoding the frames as plain ADPCM. `tools/dump_assets.py` likewise
    lists such a sample without a WAV.

### 2.8 Compressor (0x7B8D bit 11, 0x7B8E, 0x7B9A)

What the documents fix ([G] p.573–577; [S] p.125–129, the fuller text):
- **Place in the chain.** The compressor "detects the output level *before* the main volume's
  multiplier, and it will control the main volume dynamically". Block diagram: channel accumulator
  → wave data of all channels → main-volume multiplier; the compressor takes the user's volume and
  hands a "new volume" to the multiplier ([G] p.573, [S] p.127).
- **Level scale.** "Suppose the maximum value of wave data of all channels is 1"; compression starts
  when the peak or RMS of that data exceeds Threshold/0x80. Threshold 0x01–0x7F, 0x00 "not allowed"
  ([G] p.573, 576; [S] p.127).
- **What "1" is.** [S] p.129 gives the recommended settings per VolSel: ×4: compress 0x10 (1/8),
  limit 0x20 (1/4); ×16: 0x04 (1/32) / 0x08 (1/16); ×32: 0x02 (1/64) / 0x04 (1/32), with ratio 1/2
  (compress) or 1/∞ (limit). In every row the limit threshold is 1/gain and the compress threshold
  1/(2·gain), i.e. exactly (half) the level at which that VolSel gain saturates the output. So the
  detector level is the channel sum **before VolSel**, with 1 = 32 full-scale channels (each channel
  at most 1/32). INFERRED, but the only reading under which the table works.
  - [G] p.575 has the same table with the VolSel labels 01 = ×2, 10 = ×4, 11 = ×16 and an extra
    ×2 row (0x20 / 0x40). That contradicts [G]'s own register table (p.552: 1/32, 1/8, 1/2, 1 =
    ×1, ×4, ×16, ×32), which [S] p.125 agrees with. The emulator uses the register table.
- **Peak / RMS** (bit 15): detect the peak or the RMS value of the output wave data ([S] p.126–127).
- **Ratio** (bits 2:0): above the threshold the output level rises by 1/2, 1/3 … 1/8 of the input
  level, 7 = 1/∞ (limiter) ([G] p.575 graph, p.577 table; [S] p.128–129).
- **Attack / release** (0x7B9A 15:8 / 7:0, scales 0x7B8E 7:6 / 5:4 = ×1, ×4, ×16, ×64): "how fast
  the compressor responds" to a level above (attack) or below (release) the threshold. Real time 1
  ≈ 1.5 ms, 100 ≈ 150 ms; 14 bits wide ([G] p.574–577, [S] p.127–128).
- **DisZC** (bit 3): 0 = a volume change waits for a zero crossing (recommended), 1 = immediate,
  "glitch sound might happen" ([G] p.576, [S] p.128).
- **Saturate** (0x7B8D bit 15): set when the output is clipped, cleared by writing 1 ([G] p.551,
  [S] p.126).

Not documented (ASSUMPTIONS in `src/spu.c`, `compress_frame`):
- Detector ballistics: a one-pole follower at the 281.25 kHz frame rate whose time constant is the
  "real" attack or release time (value × scale × 1.5 ms); attack while the input is above the
  follower, release otherwise; time 0 = no smoothing.
- RMS: the same follower on the square, then the square root.
- Stereo: the detector takes the larger of |L| and |R|; one gain for both sides. With DisZC = 0 the
  gain is updated when either side changes sign or is 0.
- The gain is a real number; [G]'s "new volume" may be a 7-bit value like MainVol.
- Threshold 0 turns compression off.

This ROM (every bank, `spu_init`; OBSERVED code at bank 0 0x085270–0x085276 and the same three
constants in banks 1–7, e.g. bank 6 0x024DD7): 0x7B8D = 0x08C8 (CompEn, VolSel ×32), 0x7B8E =
0x823D (peak, threshold 2 = 1/64, AttScale ×1, RelScale ×64, DisZC, ratio 1/7), 0x7B9A = 0x02FF
(attack 2 × 1 × 1.5 ms = 3 ms, release 255 × 64 × 1.5 ms ≈ 24.5 s). That is [S]'s "compress"
recommendation for ×32 (threshold 0x02) with a steeper ratio. With ×32 one full-scale channel
saturates; the compressor starts at half of that and lets about four full-scale channels through
before clipping (out = 1/64 + (in − 1/64)/7 reaches 1/32 at in = 1/8).

---

## 3. SPU registers touched by this ROM

Sources: the first-access I/O trace from the build in the repo (`-f 900 -t -i C:200:200:206`), and a
scratch build (not committed) that logs every SPU write and raises a beat IRQ. Raising the beat IRQ
also needed the RETI fix in §6.3. All PCs are bank 0. "init" = sub_085235 (SPU init, called from
09E496). "sfx" = sub_084438 / sub_0841EB (one-shot sound start). "midi" = 084B3F–084CC7 and
084E0B–084EBF (note-on in the beat handler). "stop" = sub_0850A2.

| Addr | R/W | PCs | Values seen | Meaning (source) |
|------|-----|-----|-------------|------------------|
| 7810 | R/W | 084219…, 0852A5 etc. | page number | CPU bank switch around far reads, not SPU (§2.6) |
| 7B80 | W | 08525A (init: 0), 085293 (init: FFFF), 085162 (stop: FFFF), 0850EF (stop: ChSts & ~mask), 085155–08515A (stop, slow path) | 0000, FFFF | ChEn. The driver keeps all channels enabled and starts or stops them with the stop status (§4) |
| 7B81 | W | 08525D | 007F | MainVol = max |
| 7B82 | W | 08525E | 0000 | FIQ off (the FIQ vector is a default handler) |
| 7B84 | W | 08525F, 08495F, 0853FE | 0000, 0160 | BeatBaseCnt (≈5.01 ms tick) |
| 7B85 | R/W | R: 0841EE, 084659 (IRQ4); W: 085260, 084965 (song start C030), 084660 (IRQ: value & 7FFF), 08482F (next event C0nn), 0841F3/08423B (save, mask bits 15:14 during SFX start, restore), 0849DF / 084A2D (4000), 084A13 (C000) | 0000, 4000, C0nn, 40nn | Beat counter: BIE, BIS, delta time |
| 7B86–7B89 | W | 085263–085268 | 3333 | EnvClk = 3 (≈2.2 kHz) for ch 0–15 |
| 7B8A | R/W | 08516E (note-off: OR pending mask), 0850D8–0850DB, 08512A–08512D (stop) | bit masks | EnvRampDown = note-off / release |
| 7B8B | W | 084232 (sfx start), 08471C (midi: accumulated note-on mask) | 0001, 0040, 3FC0 … | **Write 1 clears the stop status, which starts the channel** |
| 7B8C | W | 08526A | 0000 | zero-cross gating off |
| 7B8D | W | 085270 | 08C8 | CompEn, VolSel = 3 (×1), Init. Interpolation on (NoInt = NoHigh = 0) |
| 7B8E | W | 085273 | 823D | Peak, Threshold 02, AttScale 0, RelScale 3 (×64), DisZC, Ratio 5 (1/7) |
| 7B8F | R | 0850CA, 08511E (stop), 084F86 (free-channel search) | – | ChSts: **must be emulated**; the driver picks idle channels from it |
| 7B94 | W | 085279 | FFFF | envelope repeat enabled, ch 0–15 |
| 7B95 | R/W | 08527B (init 0), 08445E–084460 (sfx: set bit), 084B3D–084B3F and 084E0B (midi: clear bit) | 0000, 0001 | EnvMode: SFX = manual (1, fixed EDD = 0x7F), MIDI = auto (0, envelope table). Agrees with [G] p.565, not [S] |
| 7B96 / 7BB6 | W | 085140 (stop, slow path) | channel mask | ToneRelease (in code; not reached in traces) |
| 7B98 | W | 08527C | 0000 | pitch bend off |
| 7B9A | W | 085276 | 02FF | Attack 2, Release 0xFF |
| 7B9F | W | 0852B0 | 0000 | BankAddr (= library segment >> 6) |
| 7BA0 | W | 08527F, 085295, 085164 | 0000, FFFF | ChEn[31:16] |
| 7BA2 | W | 085280 | 0000 | FIQ off, ch 16–31 |
| 7BA6–7BA9 | W | 085283–085288 | 3333 | EnvClk, ch 16–31 |
| 7BAA | R/W | 085172–085175, 0850D2–0850D5, 085124–085127 | masks | EnvRampDown hi |
| 7BAB | W | 084236, 084720 | masks | ChStopSts hi |
| 7BAC | W | 08528A | 0000 | zero cross hi |
| 7BAF | R | 0850C4, 085118, 084F99 | – | ChSts hi |
| 7BB1 | R | 0844F5 | (emulator: 0000) | **Date code**. Compared with 0x0614 ("June 14"); the result (0x7C14 or 0) is returned and then discarded by the caller of sub_085235 |
| 7BB4 / 7BB5 / 7BB8 | W | 08528D / 08528F / 085290 | FFFF / 0000 / 0000 | RepeatEn / EnvMode / PitchBendEn hi |
| 7BBD | R/W | 0844EF / 0844F2 | read, then OR 8000 | UNKNOWN (§2.2) |
| 7C00+16x +0..+B | W | init 08523C–085247 (all 0); sfx 084469–0844CF; midi 084B4B–084BFC, 084E14–084EA4 | – | attribute block (+0 Waddr, +1 Mode, +2 Loop, +3 Pan/Vol, +4..+8 envelope, +9 WDD0, +A RampDownOffset, +B WDD) |
| 7C00+16x +D | W | 08446C, 084484, 084B4D, 084B72, 084E16 | 0000, BE00 | ADPCM select (BE00 = ADPCM36, 32-point first frame) |
| 7E00+16x +0..+7 | W | init 08524A–085250 (all except +4); sfx 0844DF–0844EA; midi 084CB6–084CC7, 084EB4–084EBF | – | PhaseHi, PhaseAccHi, TargetPhaseHi, RampDownClk, Phase, PhaseAcc, TargetPhase, PhaseControl |

Other observations on the channel-start sequences (OBSERVED):
- **Mode values seen:**
  - 0xA016 / 0xA596: ADPCM, auto-repeat. The loop part is 8-bit PCM.
  - 0x9018 / 0x9019: ADPCM, auto-end.
  - 0x12CB: 8-bit PCM, auto-end.
  - Code paths also exist for 16-bit PCM (bit 14) and for ADPCM36 with ToneMode 11 (0x3000; 084B73).
- **SFX start:** Env0 = Env1 = 0, Eaddr = 0, EnvData = 0x007F (EDD = 0x7F) in manual mode. LoopAddr
  equals Waddr in auto-end mode.
- **MIDI note-on:**
  - Envelope address points at a table of Env0/Env1 word pairs. The driver also preloads the first
    pair into +4/+6, with EnvData = 0 and the EnvMode bit = 0 (auto).
  - The table is a staircase of (target, step, hold) pairs; contents not reproduced here.
  - +A = 0x0600 or 0x0400 (RampDownOffset 3 or 2); phase +3 RampDownClk = 0..2.
  - INFERRED: the next envelope fetch reads Eaddr + 2, because the pair at Eaddr is already loaded.
    Exactly how the hardware advances through the table is UNKNOWN.
- **PhaseHi from the SFX path:** the value often has garbage in bits 15:12 (0xA000, 0xD000) from the
  shift sequence at 0844D4–0844DC. The hardware must use only bits 2:0 as Phase[18:16]. Bit 12 lands
  in LFO Counter1, which matters only if DVB/DAM is used.
- **Never touched:** 7B83, 7B90–7B93, 7B97, 7BA5, 7BB2/7BB3, 7BC0–7BC7 (DVB), attribute +C/+E/+F.
  INFERRED reset values: 0.

---

## 4. Channel life cycle as this ROM uses it (INFERRED from [G] p.553–554, 610–611 plus OBSERVED driver)

1. **Init**
   - ChEn = 0, which sets every stop status.
   - Clear all attribute and phase blocks.
   - Write the globals, then ChEn = 0xFFFF in both banks.
   - With every stop bit set, nothing plays.
2. **Start**
   - Write the attribute block and the phase block.
   - Then write 1 to that channel's bit in 7B8B/7BAB (clear the stop status).
   - The channel now has ChEn = 1 and stop = 0: it loads Waddr, sets ChSts = 1 and plays.
   - Emulator rule: a channel starts on the write that makes (ChEn & ~StopSts) go 0→1 for its bit,
     whether that write is to ChEn or to StopSts.
3. **Run**: each 281.25 kHz frame, PhaseAcc += Phase (with pitch bend applied). On overflow, fetch
   the next sample or code; handle the end code (auto-end: stop; auto-repeat: jump to LoopAddr;
   ADPCM: clear the ADPCM bit at the first end code). The envelope clock runs.
4. **Stop**: ChSts → 0 when any of these happens ([G] p.610):
   - ChEn = 0 (takes effect at the next zero crossing);
   - EDD reaches 0 (also after an EnvRampDown);
   - an end code in auto-end mode;
   - (INFERRED) ToneRelease finishes.
   On stop:
   - set the stop status and clear ToneRelease (DOCUMENTED [G] p.558);
   - INFERRED: also clear EnvRampDown, because the driver never clears it before reusing a channel.
     This applies to every kind of stop, including ChEn = 0. The driver's voice steal
     (0x0850D8–0x0850EF in bank 0) sets a busy channel's RampDown bit, then clears its ChEn bit,
     and restarts it for the next note. Until 2026-12-16 the emulator cleared RampDown only on the
     other stops, so a stolen channel's new note began in ramp-down with EDD = 0 and stopped at
     once. That dropped up to 40 % of music notes: 248 of 636 on the menu, 271 of 691 in Diamond
     Forest, over 1,800 frames. After the fix the user confirmed on a Linux Mint 20 desktop that the
     music sounds complete.
   - INFERRED: EDD = 0 at the start of an automatic envelope must not stop the channel. The MIDI path
     starts with EDD = 0 and an attack step.
5. **Beat**: BIS set → IRQ4 (vector 0xFFFC → 0x80C6 → sub_084653). The handler:
   - writes 0x7B85 = value & 0x7FFF (clears the IRQ);
   - hands over to deferred code at 08467A by RETI;
   - that code later writes 0xC000 | next delta time.

---

## 5. Unknowns and open questions

1. **ADPCM36** frame layout and decoder: no vendor source found (§1). Not needed for this ROM: no
   sample uses it and no game starts an ADPCM36 channel (§2.7).
2. **Original ADPCM**: algorithm matched to IMA by data (§2.7), not documented. Still to confirm:
   - step-index start value when a loop re-enters ADPCM (only ADPCM36 loops can);
   - behaviour at a clamped predictor.
3. **BankAddr / +E / +F combination**, and whether any game writes 7B9F ≠ 0 (launch each game with
   `-g` and log 7B9F).
4. **Exact gain arithmetic**: bit widths of WDD × EDD × Pan × VolSel × MainVol, and the FOF
   behaviour. The compressor's documented parts are implemented (§2.8); its detector ballistics,
   RMS window, stereo detection and gain resolution are not documented (ASSUMPTIONS in §2.8).
5. **Interpolation** filter (NoInt / NoHigh). Linear is a guess.
6. **Envelope automatic-mode details**:
   - table pointer advance (whether the hardware keeps an internal offset or updates Eaddr);
   - the meaning of Envelope0 bit 15 "Repeat Period";
   - the interaction of EAoffset with IrqFireAddress;
   - whether EDD = 0 at start stops a channel.
7. **Stop-status semantics**: whether StopSts is set at a natural end (assumed), and whether
   EnvRampDown auto-clears (assumed).
8. **ChFIQSts** trigger: end code ([G]) or every sample ([S]). Unused by this ROM; FIQ is not used.
9. **0x7BBD** and the expected value of 0x7BB0/0x7BB1 on real hardware (the ROM expects date code
   0x0614; the result is unused).
10. **DAC / output stage** of the GPL16250 (0x78F0 = 0xB000 write; sample rate; mono or stereo).
11. **0x7810** paging (CPU side). Needed for the CPU to read sample headers in segments ≥ 0x20.

---

## 6. Implementation plan for `src/spu.c` (structure only)

### 6.1 State
- `spu_t` inside `soc_t`. Registers live in the existing `s->io[]` array (0x7B80–0x7FFF), so reads
  and writes keep working. The SPU adds hidden per-channel state:
  - playing flag;
  - ADPCM predictor and step index;
  - nibble/byte position within the current word;
  - "in loop/PCM region" flag;
  - envelope table pointer;
  - beat base counter, envelope-clock and pitch-bend divider counters;
  - LFO counters (only if DVB/DAM is ever used).

### 6.2 I/O hooks (in `io_read` / `io_write`)
- 7B8B/7BAB, 7B83/7BA3, 7B97/7BB7, and Saturate/FOF in 7B8D: write-1-to-clear.
- 7B80/7BA0: a 1→0 bit sets StopSts. A transition to (ChEn & ~StopSts) = 1 starts the channel.
  Same check on StopSts writes.
- 7B85: bit 14 read-only (BIS); writing bit 15 = 0 clears the IRQ; call `update_irqs`.
- 7B8F/7BAF: return the playing flags.
- 7B8D bit 3 (Init): reset the accumulators.
- 7BB1: return 0x0614 (OBSERVED expectation); 7BB0: some time code.
- Attribute and phase blocks: plain RAM; the hardware updates +5 (EnvData), +9/+B (WDD) and
  +4/+6 (auto envelope) as it plays.

### 6.3 Timing and interrupts
- Advance the SPU in `soc_run_frame` per scanline: CPU_HZ/FPS/LINES cycles (one line = 1/(60·263) s ≈ 17.8 SPU frames)
  at 281 250 Hz. Use a fractional accumulator.
- Beat counter: every 4 SPU frames → base counter; on BeatCnt reaching 0, set BIS. In
  `update_irqs`: IRQ4 line = BIE && BIS (also PWIE && PWIS if post-wave is ever used).
- **CPU issue found while testing (not SPU):** the beat handler (084662–084669) pushes a PC and SR
  and executes RETI to continue at 08467A with IRQs enabled.
  - [U] says FR is saved and restored only for IRQs taken with IRQ nesting on.
  - `cpu.c` always pushes FR on an IRQ and pops it on RETI when depth > 0, so the emulator crashes
    (invalid opcode) right after the first beat IRQ.
  - A scratch build that pushes and pops FR only when FR_INE is set ran the music for 1500 frames.
  - Fix this in `cpu.c` before enabling IRQ4.

### 6.4 Per-frame channel step (for each playing channel)
1. Pitch bend toward TargetPhase (if enabled), then PhaseAcc += Phase.
2. On each 2^19 overflow, fetch the next unit from `soc_ppu_read`-style flat memory at the 28-bit
   address (+ BankAddr):
   - 8-bit: low byte, then high byte;
   - 16-bit: one word;
   - ADPCM: 4 nibbles, low nibble first, IMA step.
   Then handle end codes per ToneMode and the ADPCM→PCM switch. Move WDD to WDD0.
3. Envelope: in auto mode, an EnvClk divider → EnvCnt → EDD step → table fetch. Also apply the
   ramp-down (RampDownClk, RampDownOffset). Stop when EDD = 0.
4. Output = interpolate(WDD0, WDD, frac) × EDD; then PanL/PanR (§2.5).

### 6.5 Mix and output
- Sum the channels plus WaveIn, scale by VolSel and MainVol (a first version may skip the
  compressor), clip, and store WaveOutL/R.
- Decimate 281.25 kHz to 48 kHz into a ring buffer. A `-a out.wav` option in `main_emu.c` can dump
  it; no audio device is needed.
- Test against the §2.7 oracle (ADPCM attack continues into the PCM loop) and with a register-write
  log like the scratch one.

---

## 7. Emulator status (`src/spu.c`)

The plan in §6 is implemented. What runs, and what is still a guess:

| Part | Status |
|------|--------|
| Register file, stop/start rule (§4), ChSts/StopSts reads | done |
| Beat counter and IRQ4 | done. The menu music plays: 266 channel starts in the first 15 s of the title screen. BeatCnt = 0 written with BIE = 1 raises the IRQ at the next base-count reload (ASSUMPTION, see below) |
| 8-bit PCM, 16-bit PCM, plain ADPCM (IMA, §2.7), auto-end and auto-repeat, ADPCM→PCM loop switch | done |
| Automatic envelope (EnvClk, EnvCnt/EnvLoad, table fetch) | done. Table advance and repeat word are ASSUMPTIONS (§5 item 6) |
| Ramp-down (note-off) | done, with the [G] p.598 step periods: 13·4^(n+2) frames, 110 and 111 both 13·8192·4 |
| Pitch bend | done, untested (the ROM never enables it) |
| Pan, volume, VolSel, MainVol | done, as in §2.5 |
| Compressor | done per §2.8: detector on the channel sum before VolSel (1 = 32 full-scale channels), peak or RMS, threshold, ratio and limiter, attack/release times, zero-cross wait, run at the 281.25 kHz frame rate; Saturate flag set on clipping. Detector ballistics, RMS window, stereo detector and gain resolution are ASSUMPTIONS. Verification below |
| Interpolation | linear between WDD0 and WDD (ASSUMPTION) |
| Output | box-filter decimation from 281.25 kHz to 48 kHz stereo. `myac220emu ROM -a out.wav` writes it |
| ADPCM36 | not decodable (no document); such a channel stops at once and is logged. Unused by this ROM (§2.7) |
| DVB/DAM (LFO), envelope IRQ, FIQ, post-wave | not done (unused by the runs checked so far) |
| 0x7810 P_BankSwitch | not done (§2.6) |

**Compressor verification** (observed; WAVs written to a scratch directory, never to the repo):
- Synthetic test (WaveIn only, VolSel ×1, threshold 2 = 1/64, input level 1/32): peak ratio 1/2
  settles at gain 0.750 (static curve 0.75), limiter at 0.500 (0.5), RMS on a sine at 0.858 (static
  0.854 for the true RMS); with DisZC = 0 and a DC input the gain holds until a zero crossing.
- Every game enables the compressor with the same three values (§2.8), so **every game's audio
  changed**. 20 s runs (`-f 1200`, start pressed), peak / RMS in dBFS, before → after:
  menu −22.5 / −40.7 → −9.0 / −27.3; Tennis (10) −3.0 / −40.4 → −1.0 / −25.6; catalog 64 (bank 1)
  −16.0 / −34.8 → −4.7 / −19.8; 233 (bank 2) −11.2 / −27.0 → −0.0 / −16.4; City Battle 292
  −14.7 / −32.9 → −0.1 / −18.4; Ice Hockey 29 −2.0 / −40.1 → −0.9 / −26.1; Racing 25 −11.4 / −27.1 →
  0.0 / −16.9 (10 clipped samples); 424 (bank 5) −22.7 / −40.1 → −9.7 / −27.1; Crazy Moto 252
  −9.5 / −25.9 → 0.0 / −16.0 (42 clipped samples, 0.002 %); 451 (bank 7) −7.4 / −38.4 → −1.9 / −23.7.
  The silent 100 ms blocks are the same before and after in every run (e.g. 2/200, menu 10/200,
  Tennis 95/200). The old model compared the threshold with the output after VolSel ×32, i.e. it
  compressed everything above 1/64 of full scale; the new one starts at 1/2 of full scale (§2.8),
  hence +10 to +15 dB. During Crazy Moto's music the gain settles at 0.43–0.56.
- Without the compressor (MYAC_PATCH of the 0x08C8 constant to 0x00C8 in bank 0 and bank 6) the
  new build's WAVs are byte-identical to the old build's: the change is confined to the compressor.
  Crazy Moto then clips 10895 samples in 15 s, which is what the compressor is there to prevent.
- Savestates: `-S st@600` in a 1200-frame run and `-L st -f 600` give a WAV identical to the last
  10 s of the full run (menu and Crazy Moto). State version 3 (compressor state is now double
  precision, plus the applied gain and the zero-cross signs).

`MYAC_SPU_TRACE=1` logs channel starts and stops with their wave, loop and envelope addresses and
ChAdpcmSel;
`MYAC_SPU_TRACE=2` also logs every SPU register write.

The WAV file is extracted from your own dump. Keep it out of the repository (`.gitignore`
already excludes `*.wav`).

**Sound dropout after a song loops (fixed).** Before the change above the emulator kept BeatCnt at 0
until it was rewritten, so the beat IRQ never came again once the driver wrote 0x7B85 = 0xC000.
- OBSERVED (`MYAC_SPU_TRACE=2`, Crazy Moto, `-c 252 -i C:200:200:204`): the last writes before the
  silence were 0x7B85 = 0xC019, 0xC00E, then 0xC000 at 0x024398 (bank 6), frame 2321. A break at
  0x02434D (the song-loop branch of the deferred beat handler 0x0241E3: loop flag 0x0200 of RAM
  0x1EF8 set, song pointer 0x1EF9/0x1EFA copied back to 0x1EFB/0x1EFC, R1 = 0) hit at frame 2322.
  The handler at 0x024396 then writes R1 | 0xC000, i.e. BeatCnt = 0 with BIE = 1.
- In a non-looping song the same code instead sets 0x1FD8 = 0xFFFF and writes a delta of 0x64
  (bank 6 0x024358–0x02435C), so a delta of 0 is only used to restart a looping song (code).
- After the change (`src/spu.c`, `spu_run`, beat counter): Crazy Moto 252 keeps 160–195 channel
  starts per 300 frames to frame 4000 (before: 0 from frame 2400); City Battle 292 and Racing 25
  keep 70–180 per 300 frames to frame 3600 (observed).
- Ice Hockey (29) is a different case, not this bug: it never calls `spu_music_start` (bank 3
  0x09E51E; a break there is never hit in 2000 frames, while City Battle, the same program 0x32,
  hits it at frame 1) and leaves BeatBaseCnt at 0. Its only steady sound is one 8-bit PCM clip
  (wave 0x122951, about 2.9 s at Phase 0x503E) restarted by software each time it ends; the clip
  spans only byte values 112–138 (about ±16 of 128), so it is very quiet (observed). INFERRED: crowd
  ambience by design.


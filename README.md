# myac220-disasm

A clean-room disassembly and in-house emulator for the **My Arcade Go Gamer
Portable (Family Sport 220-in-1)**, a GeneralPlus GPL16250-family (u'nSP 2.0)
handheld.

Everything in this repository is original work released under **CC0 1.0**
(see `LICENSE`).  No code from MAME or any other emulator is used.  Hardware
behaviour is taken from GeneralPlus' public documentation and from studying
the ROM itself.

**No ROM data is included.**  Supply your own dump
(`myarcadegogamerportable.bin`, 134,217,728 bytes,
SHA1 `e99007ccc45a268267b4ea0efaf22e3117f5a6bd`).

**Nothing extracted from the ROM is committed either**: no graphics, audio,
screenshots or text dumps. The tools here extract assets from *your own*
dump on your own machine. Wiki pages describe assets by flash address and
in words only. Some assets appear to be taken from other companies' games;
those stay out of the repository like everything else in the ROM.

<!-- progress:start -->
## Progress

**Overall: 29%** `[######--------------]`

| Area | Weight | Done | What is measured |
|------|-------:|-----:|------------------|
| Disassembly | 40% | 0.5% | routines found by `myac220dasm` in all 8 banks that have a name in `symbols/bankN.sym` (11 / 2415 routines named) |
| Emulator | 30% | 56% | checklist in [PROGRESS.md](PROGRESS.md#emulator-weight-30) (10 / 18 items) |
| Documentation and tools | 30% | 41% | checklist in [PROGRESS.md](PROGRESS.md#documentation-and-tools-weight-30) (4.5 / 11 items) |

Measured with `tools/progress.py` on 2026-12-05; run it yourself with your own ROM dump (`tools/progress.py --rom ROM`).
<!-- progress:end -->

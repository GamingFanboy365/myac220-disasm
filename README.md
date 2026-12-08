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

**Overall: 63%** `[#############-------]`

| Area | Weight | Done | What is measured |
|------|-------:|-----:|------------------|
| Disassembly | 40% | 37% | routines found by `myac220dasm` in all 8 banks that have a name in `symbols/bankN.sym` (4646 / 12638 routines named) |
| Emulator | 30% | 75% | checklist in [PROGRESS.md](PROGRESS.md#emulator-weight-30) (13.5 / 18 items) |
| Documentation and tools | 30% | 86% | checklist in [PROGRESS.md](PROGRESS.md#documentation-and-tools-weight-30) (9.5 / 11 items) |

Measured with `tools/progress.py` on 2026-12-08; run it yourself with your own ROM dump (`tools/progress.py --rom ROM`).
<!-- progress:end -->

## Usage

```
make
build/myac220emu ROM -f 600 -o frames/          # boot to the menu, PNG every 60 frames
build/myac220emu ROM -c 34 -f 900 -o frames/    # start catalog game 34 directly
build/myac220emu ROM -a out.wav -f 900          # also record the sound
build/myac220emu ROM -H harvest/ -f 3000        # harvest sprites, layers and meta-sprites
tools/dump_assets.py --rom ROM --out ~/myac220-out/assets  # static dump: PNG, WAV, CSV, manifest (docs/assets.md)
tools/find_unused.py --rom ROM --out ~/myac220-out/unused.txt  # candidates for unused content (wiki/unused-content-games.md)
build/myac220dasm ROM -b 0 -o bank0.asm         # disassemble a bank
```

Catalog numbers for every game are in [docs/game-list.md](docs/game-list.md). The full option list
is at the top of `src/main_emu.c`. Keep everything these commands write outside the repository.

Start here: [docs/menu.md](docs/menu.md) (how games are listed and launched),
[docs/ppu.md](docs/ppu.md), [docs/spu.md](docs/spu.md), [docs/hardware.md](docs/hardware.md), and
[the menu's unused content](wiki/menu/unused-content.md) (five hidden games and a test mode).
Every game has a wiki article: [wiki/README.md](wiki/README.md) indexes all 220 menu titles
and the five hidden games.

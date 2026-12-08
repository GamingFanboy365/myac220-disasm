# Super Porter (SUPER PORTER)

Markers used below: *(observed)* = seen in `myac220emu` with the user's own dump; *(code)* = read
from the disassembly, with CPU addresses in the bank named; *(inferred)* = a conclusion not
checked directly.

## Overview

| | |
|---|---|
| Catalog number | 225 |
| Program ID | 0x41 |
| Flash bank | 4 |
| Menu path | Mini Game → RELAX, entry 14 of 25 ([docs/game-list.md](../../docs/game-list.md#mini-game--relax)) |
| Start it | `myac220emu ROM -c 225` |

A crate-stacking game: overhead cranes drop wooden crates into a yard, and a porter boy walks and
climbs on the piles. Program 0x41 also runs [Cake Party](215-cake-party.md),
[Good Fisherman](218-good-fisherman.md), [Open Gold Box](221-open-gold-box.md),
[Gas Station](226-gas-station.md), [Cake Store](232-cake-store.md), the hidden
[Gold Miner](217-gold-miner.md) and other Mini Games.

Code entry points *(code, bank 4)*: case 225 of the program's main switch, at 0x08E423, calls
**`superporter_main` (0x057F32)**, then the frame wait with argument 2 (call at 0x08E42C).

## Gameplay

*(observed)*

- HUD in a wooden panel at the right: a gear, **LEVEL 1**, **GOAL 1000**, **SCORE 0**, and an
  alarm clock with **TIME 400** counting down (about one count per 62 frames).
- The yard is ten crates wide, in front of a candy-land house with a giant lollipop. Two or three
  claw cranes run along a rail at the top and drop orange crates one at a time; they land on the
  piles.
- The porter (a boy in a blue cap and overalls) stands on top of the piles. He walked left and
  right and climbed up on to the next crate *(observed)*; whether he can push crates was not
  determined.
- The piles grew all the time. No row was cleared (SCORE stayed 0).
- In both the scripted run and the run with no input, the game ended at the same moment and went
  back to the main menu (log: frame 2 232 in both; no game-over text was caught at the 125-frame
  dump interval). Since input made no difference, the end was probably a pile reaching the top
  *(inferred)*.

## Controls

| Button | Action |
|--------|--------|
| Left / Right | walk; step up on to a crate *(observed)* |
| A, B, Up, Down | effect not determined |
| Back (port C bit 11) | pause box with resume / exit; exit returns to the main menu (frame 1 078) *(observed)* |

## Screens and modes

Play → (yard full) → main menu *(observed)*.

## Graphics

*(observed)* A painted candy-house backdrop, chain borders and a steel rail at the top, orange
slatted crates, a small porter sprite, and a wooden HUD panel with red/yellow lettering.

## Sound

*(observed with `MYAC_SPU_TRACE=1`)* About 165–215 sample starts per 500 frames during play.

## Unused content

None found.

## Notes for ports

- Frame wait argument 2 *(code)*.
- The run's length does not depend on input when the player does nothing useful: exit at frame
  2 232 either way *(observed)*.

### Code map

*(code, bank 4)*

| Routine or RAM | Address | Role |
|---|---|---|
| `superporter_main` / `superporter_init` | 0x057F32 / 0x057EBD | per-frame handler / set-up on entry (music 0x0A) |
| `superporter_setup_level` | 0x05788E | level variables; level table by an 8-way switch |
| `superporter_draw_level_screen` | 0x0579C6 | playfield and HUD |
| `superporter_handle_input` | 0x057DAE | A, B (0x057AE2 / 0x057AA1); Left/Right walk |
| [0x1600] | RAM | state |
| [0x165D] / [0x1677] | RAM | level table / walking direction (−2 / +2) |

## Open questions

- How crates are removed (full rows? pushing?), what scores, and whether the porter can be
  crushed by a falling crate. (The level set-up has eight cases, so there are probably 8 levels
  *(inferred from `superporter_setup_level` 0x05788E)*.)

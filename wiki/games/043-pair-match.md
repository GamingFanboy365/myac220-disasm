# Pair Match (PAIR MATCH)

Markers used below: *(observed)* = seen in `myac220emu` with the user's own dump; *(code)* = read
from the disassembly, with CPU addresses in the bank named; *(inferred)* = a conclusion not
checked directly.

## Overview

| | |
|---|---|
| Catalog number | 43 |
| Program ID | 0x11 |
| Flash bank | 1 |
| Menu path | Mini Game → RELAX, entry 5 of 25 ([docs/game-list.md](../../docs/game-list.md#mini-game--relax)) |
| Start it | `myac220emu ROM -c 43` |

Despite its name, a swap-and-match board game: neighbouring pieces are swapped to line up three of
a kind, which then disappear. This is the mechanic of PopCap's Bejeweled (checked with a web
search: [Wikipedia, "Bejeweled (video game)"](https://en.wikipedia.org/wiki/Bejeweled_(video_game)));
no link between the two was checked. Program 0x11 also runs [Gather Eggs](052-gather-eggs.md),
[Brick Blaster](050-brick-blaster.md), [Forest Adventure](251-forest-adventure.md),
[Paper Planes](261-paper-planes.md) and other Mini Games.

Code entry points *(code, bank 1)*: case 43 of the program's main switch, at 0x0C3A82, calls
**`pairmatch_main` (0x0C973C)**, then the frame wait with argument 2 (call at 0x0C3A8B).

## Gameplay

*(observed)*

- "LEVEL 01" over an empty 8 × 8 grid, then the board fills with pieces: silver coins, gold
  coins, grey rocks, clay pots, pickaxes/hammers, stacked logs and orange leaves (seven kinds).
- A block of squares in the middle of the board has a lighter grey background; these squares
  stayed light after matches over them, so they may be squares to be cleared, or just decoration
  *(not determined)*.
- HUD on the left: **LEVEL 01**, **LIVES 03**, **SCORE 00000**, and a magnifier labelled **HINT**
  with a count (× 3). A **TIME** bar runs along the bottom of the board.
- A red dashed square cursor moves over the board. Matches scored **30** each in the scripted
  run (0 → 30 → 60 → 90); matched pieces vanish in a sparkle and the pieces above fall in.
- The HINT count fell 3 → 2 → 1 → 0 during the run.
- LIVES stayed 03 and the TIME bar did not run out in 3 000 frames.

## Controls

| Button | Action |
|--------|--------|
| D-pad | move the cursor *(observed)* |
| A | select a piece / swap with the neighbour *(inferred: the matches followed A and D-pad presses; the exact sequence was not isolated)* |
| B | use a hint *(inferred: the count fell while B was among the keys pressed)* |
| Back (port C bit 11) | pause box with resume / exit; exit returns to the main menu (frame 1 078) *(observed)* |

## Screens and modes

LEVEL 01 → play *(observed)*. Level clear, time-out and loss of a life were not reached.

## Graphics

*(observed)* A wooden frame around a dark green 8 × 8 grid, with a forest scene behind; the HUD
labels sit on wooden signs at the left.

## Sound

*(observed with `MYAC_SPU_TRACE=1`)* 7–11 distinct waves: a short music loop *(inferred)*. With
the emulator build that fixes the song-loop timing, a 2 700-frame run with no input started 19–32
samples per 300 frames from start to end, with no gap *(observed)*. Earlier builds stopped all
sound partway through this game (an emulator bug, since fixed).

## Unused content

None found.

## Notes for ports

- Frame wait argument 2 *(code)*.

## Open questions

- What the level goal is (score, time, or clearing the light squares), and what costs a life.

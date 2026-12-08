# Color Bead Loops (COLOR BEAD LOOPS)

Markers used below: *(observed)* = seen in `myac220emu` with the user's own dump; *(code)* = read
from the disassembly, with CPU addresses in the bank named; *(inferred)* = a conclusion not
checked directly.

## Overview

| | |
|---|---|
| Catalog number | 87 |
| Program ID | 0x13 |
| Flash bank | 1 |
| Menu path | Mini Game → RELAX, entry 11 of 25 ([docs/game-list.md](../../docs/game-list.md#mini-game--relax)) |
| Start it | `myac220emu ROM -c 87` |

A marble-chain shooter: a chain of coloured beads winds along a spiral track towards a hole, and a
stone fish in the middle shoots beads into the chain to make groups of three or more of a colour
disappear. This is the mechanic of PopCap's Zuma (checked with a web search:
[Wikipedia, "Zuma (video game)"](https://en.wikipedia.org/wiki/Zuma_(video_game))); no link
between the two was checked. [Color Stone Loops](442-color-stone-loops.md) (program 0x52, bank 5)
has a similar name; whether they share anything was not checked. Program 0x13 also runs
[Soda Pop](088-soda-pop.md), [Follow Me](095-follow-me.md), [On Fire](096-on-fire.md),
[Magnet Boy](099-magnet-boy.md) and other Mini Games.

Code entry points *(code, bank 1)*: case 87 of the program's main switch, at 0x0C3C85, calls
**`colorbeadloops_main` (0x0B2E8C)**, then the frame wait with argument 2 (call at 0x0C3C8E).

## Gameplay

*(observed)*

- "LEVEL 1", then "GO!". HUD on stone tablets at the left: **SCORE 0**, **LIVES 4**, **LEVEL 1**,
  and a heart.
- The track is a groove spiralling in from the top right to a dark hole near the centre. A chain of
  red, purple, yellow and green beads rolls in along it. A few beads carry symbols (a "T", an
  arrow), probably special beads *(inferred)*.
- The pink stone fish in the middle turns to aim and holds the next bead in its mouth (and shows
  the one after on its back *(inferred)*). Shots that made groups scored **+30** and **+50**
  (shown at the spot; SCORE 0 → 390 in 3 000 frames).
- LIVES stayed 4 in 3 000 frames: the chain did not reach the hole. With no input the chain was
  close to the hole at frame 3 000 (it filled almost the whole spiral), so the chain is slow: about
  50 seconds to cross the track *(observed)*.

## Controls

| Button | Action |
|--------|--------|
| Left / Right | turn the fish *(observed)* |
| A | shoot the bead *(observed)* |
| B | probably swap the current and next bead *(inferred)* |
| Up / Down | not determined |
| Back (port C bit 11) | pause box with resume / exit; exit returns to the main menu (frame 1 078) *(observed)* |

## Screens and modes

LEVEL 1 → GO! → play *(observed)*. Level clear and losing a life were not reached.

## Graphics

*(observed)* A cracked stone floor with a carved spiral groove and a vine-wrapped stone border,
glossy beads, and a pink fish statue in the centre.

## Sound

*(observed with `MYAC_SPU_TRACE=1`)* Sample starts all through the scripted run.

## Unused content

None found.

## Notes for ports

- Frame wait argument 2 *(code)*.

### Code map

*(code, bank 1)* `colorbeadloops_main` (0x0B2E8C) is the per-frame handler;
`colorbeadloops_init` (0x0B232E) runs on entry (set-up routine 0x0B201A, 23 RAM words);
`colorbeadloops_draw_number` (0x07AF2E) draws the numbers. No game routines have been named yet.

## Open questions

- The special beads' effects, scoring for chains and combos, and the number of levels.

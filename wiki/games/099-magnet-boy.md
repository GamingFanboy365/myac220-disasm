# Magnet Boy (MAGNET BOY)

Markers used below: *(observed)* = seen in `myac220emu` with the user's own dump; *(code)* = read
from the disassembly, with CPU addresses in the bank named; *(inferred)* = a conclusion not
checked directly.

## Overview

| | |
|---|---|
| Catalog number | 99 |
| Program ID | 0x13 |
| Flash bank | 1 |
| Menu path | Mini Game → RELAX, entry 12 of 25 ([docs/game-list.md](../../docs/game-list.md#mini-game--relax)) |
| Start it | `myac220emu ROM -c 99` |

A platform game inside a castle: a small yellow spiky-haired character moves among stone blocks
and spinning coins. How the "magnet" works was not found. Program 0x13 also runs
[Soda Pop](088-soda-pop.md), [Follow Me](095-follow-me.md), [On Fire](096-on-fire.md),
[Color Bead Loops](087-color-bead-loops.md) and other Mini Games.

Code entry points *(code, bank 1)*: case 99 of the program's main switch, at 0x0C3D77, calls
**`magnetboy_main` (0x0CBE18)**, then the frame wait with argument 2 (call at 0x0C3D83).

## Gameplay

*(observed)*

- HUD: the character's head with **× 5** (lives) at top left and **SCORE 0000** at top right.
- The level is a castle interior: a dark blue brick wall with shields, rows of grey-blue and gold
  blocks (some with green edges) forming ledges, a large pink stone floor, a column of gold blocks
  going down through the floor, and spinning gold coins on both sides.
- The character stands on a ledge in the middle. In the scripted run it moved up and down a few
  blocks (the view scrolls vertically with it) and left and right a little, but always came back
  to about the same place. No coin was taken (SCORE 0000) and no life was lost.
- With no input nothing changed.

## Controls

| Button | Action |
|--------|--------|
| Left / Right | move *(observed, small steps)* |
| A, Up | the character rose (jump or magnet pull) *(observed; which key did it was not isolated)* |
| B, Down | not determined |
| Back (port C bit 11) | pause box with resume / exit; exit returns to the main menu (frame 1 078) *(observed)* |

## Screens and modes

Play only *(observed)*; no level banner, clear or game-over screen was seen.

## Graphics

*(observed)* Small-tile pixel art: pink stone blocks with darker speckles, gold blocks with green
outlines, iron girders at the top, and a chunky HUD font in pink and blue.

## Sound

*(observed with `MYAC_SPU_TRACE=1`)* About 70–115 sample starts per 500 frames through the
3 000-frame runs.

## Unused content

None found.

## Notes for ports

- Frame wait argument 2 *(code)*.

## Open questions

- The core mechanic (what the magnet attracts or repels, and which blocks are magnetic), the goal
  of a level, and what the gold column is.

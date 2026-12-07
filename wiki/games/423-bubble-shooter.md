# Bubble Shooter (BUBBLE SHOOTER)

Markers used below: *(observed)* = seen in `myac220emu` with the user's own dump; *(code)* = read
from the disassembly, with CPU addresses in the bank named; *(inferred)* = a conclusion not
checked directly.

## Overview

| | |
|---|---|
| Catalog number | 423 |
| Program ID | 0x51 |
| Flash bank | 5 |
| Menu path | Mini Game → RELAX, entry 20 of 25 ([docs/game-list.md](../../docs/game-list.md#mini-game--relax)) |
| Start it | `myac220emu ROM -c 423` |

A bubble-shooting puzzle: a launcher at the bottom fires coloured bubbles up into a cluster at
the top, and groups of one colour burst. This is the Puzzle Bobble formula (checked with a web
search: [Wikipedia, "Puzzle Bobble"](https://en.wikipedia.org/wiki/Puzzle_Bobble)); no link
between the two was checked. Bubble Destroyer (catalog 32, program 0x21) is a different game.
Program 0x51 also runs [Air Defense](420-air-defense.md), [Colorful Box](425-colorful-box.md)
and other Mini Games.

Code entry points *(code, bank 5)*: case 423 of the program's main switch, at 0x08FBB3, calls
**`bubbleshooter_main` (0x092BD6)**, then the frame wait with argument 2 (call at 0x08FBBC).

## Gameplay

*(observed)*

- "Level 1". HUD on wooden signs: **LEVEL 1** at top left, **SCORE** at top right.
- The playfield is a wooden board between two posts, with grass and sky around. Level 1's cluster
  is a heart-like shape of gold, purple and blue bubbles hanging from the top.
- The launcher at the bottom centre is a wheel with an arrow-shaped pointer that swings to aim; a
  small cannon at the left holds the **NEXT** bubble.
- Shots that matched burst their group with a sparkle; bubbles left hanging fell off (seen as
  white falling bubbles). SCORE went 0 → 7 → 10 → 13 → 15 in the first 600 frames: small per-group
  scores, perhaps one point per bubble *(inferred)*.
- A black round bomb with a lit fuse came up as a shot more than once (frames 1 250, 1 375, 1 500):
  a special bubble *(inferred)*.
- **B opens a "SELECT LEVEL" box** (seen every time B was pressed, e.g. frames 875, 2 500, 2 875)
  with a level number and an arrow; A in the box restarted at level 1 with the score reset.
  Only level 1 was offered in these runs; whether more levels unlock was not seen.

## Controls

| Button | Action |
|--------|--------|
| Left / Right | aim the launcher *(observed)* |
| A | fire *(observed)*; confirm in SELECT LEVEL *(observed)* |
| B | open SELECT LEVEL *(observed)* |
| Up / Down | not determined |
| Back (port C bit 11) | pause box with resume / exit; exit returns to the main menu (frame 1 078) *(observed)* |

## Screens and modes

Level 1 → play; B → SELECT LEVEL → Level 1 *(observed)*. Clearing a level and losing (bubbles
reaching the bottom) were not seen.

## Graphics

*(observed)* A wood-plank board with bamboo-like posts, leafy top border, glossy bubbles, a
brass launcher and cannon, signboard HUD.

## Sound

*(observed with `MYAC_SPU_TRACE=1`)* About 100–155 sample starts per 500 frames through the runs.
With no input at all, the game stays on the SELECT LEVEL box and starts no samples in 2 700 frames (fixed emulator build);
one A press at frame 100 brought 47–95 sample starts per 300 frames *(observed)*. So the level
select box is silent and the sound starts with play.

## Unused content

None found.

## Notes for ports

- Frame wait argument 2 *(code)*.

### Code map

*(code, bank 5)* Only the routines below are named so far; the game logic itself is not yet mapped.

| Routine or RAM | Address | Role |
|---|---|---|
| `bubbleshooter_main` | 0x092BD6 | per-frame handler |

## Open questions

- Scoring rule, the bomb's effect, whether the ceiling drops, and how many levels the selector
  can reach.

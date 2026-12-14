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

### Rules

*(code, bank 5, sixth pass)*

- **States.** [0x1601] 0 is the level-select box, 1 play. In play the phase [0x1602] is 1 the
  "Level N" banner, 3/4 aiming and shooting, 7 level end (clear, *inferred*), 8 level end (lost,
  *inferred*) (`bubbleshooter_level_end` 0x07F2E2).
- **Levels.** The level [0x1600] counts from 0; each level's layout comes from the tables at
  0xBC77/0xBCBA (`bubbleshooter_level_init` 0x0936C8). After a cleared level the next one starts;
  at level 15 the game exits through catalog 523 (catalog + 100) instead, so there are **16
  levels** (0–15) *(code; that 15 is the last is inferred from the exit)*.
- **Aiming.** Right/Left move the aim [0x160A] between 1 and 11 with key repeat; it starts at 6. A
  fires when no shot is flying, at angle aim × 15 degrees (`bubbleshooter_handle_input` 0x0937C0).
  The launcher picture's frame is the aim (`bubbleshooter_draw_launcher` 0x07F877).
- **Next bubble.** The next bubble is a colour still on the board, picked at random
  (`bubbleshooter_count_colours` 0x035EEE), or sometimes one of the special bubbles 0x19/0x1A
  (`bubbleshooter_pick_next_bubble` 0x035FD9). The specials are the bombs seen in play
  *(inferred)*.
- `bubbleshooter_read_keys` (0x092AB7) turns the first of Up, Down, Left, Right, A that is pressed
  into a Windows-style virtual-key code (0x26, 0x28, 0x25, 0x27, 0x41): the logic was apparently
  written for a PC keyboard *(inferred)*.

## Controls

| Button | Action |
|--------|--------|
| Left / Right | aim the launcher, 11 positions 15 degrees apart *(observed; code)* |
| A | fire *(observed)*; confirm in SELECT LEVEL *(observed)* |
| B | open SELECT LEVEL *(observed)* |
| Up / Down | read by the key routine but not used by the aiming code *(code)* |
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

*(code, bank 5)*

| Routine or RAM | Address | Role |
|---|---|---|
| `bubbleshooter_main` | 0x092BD6 | per-frame handler |
| `bubbleshooter_init` / `bubbleshooter_read_keys` | 0x0929F7 / 0x092AB7 | set-up; keys as virtual-key codes |
| `bubbleshooter_level_select` / `_draw_level_select` | 0x090E5A / 0x090AFD | state 0: SELECT LEVEL box |
| `bubbleshooter_play` / `bubbleshooter_level_init` | 0x0938EA / 0x0936C8 | state 1; grid from the level layout |
| `bubbleshooter_handle_input` | 0x0937C0 | aim 1–11, A fires |
| `bubbleshooter_play_step` / `bubbleshooter_load_shot` / `bubbleshooter_pick_next_bubble` | 0x03AAE9 / 0x035E93 / 0x035FD9 | shot and next bubble |
| `bubbleshooter_level_banner` / `bubbleshooter_level_end` | 0x07F1A3 / 0x07F2E2 | phases 1 and 7/8; exit after level 15 |
| `bubbleshooter_draw_bubbles` / `_draw_score` / `_draw_level_sign` | 0x07F89B / 0x07F51C / 0x07F42E | drawing |
| [0x1600] / [0x1601] / [0x1602] | RAM | level / state / play phase |
| [0x1604]/[0x1605] | RAM | score (32-bit) |
| [0x160A] | RAM | aim 1–11 |
| 0x1616 | RAM | bubble grid, rows of 9 cells |

## Open questions

- Scoring rule, the bomb's effect, whether the ceiling drops, and how far the selector can go
  (the game has 16 levels *(code)*).

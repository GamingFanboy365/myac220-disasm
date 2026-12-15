# Build Road (BUILD ROAD)

Markers used below: *(observed)* = seen in `myac220emu` with the user's own dump; *(code)* = read
from the disassembly, with CPU addresses in the bank named; *(inferred)* = a conclusion not
checked directly.

## Overview

| | |
|---|---|
| Catalog number | 72 |
| Program ID | 0x42 |
| Flash bank | 4 |
| Menu path | Mini Game → PUZZLE, entry 11 of 36 ([docs/game-list.md](../../docs/game-list.md#mini-game--puzzle)) |
| Start it | `myac220emu ROM -c 72` |

A path-building puzzle in a jungle: blocks drop one at a time from the top of the screen, and the
player steers them sideways so that they pile into a way up for a little girl who walks to and
fro on her own; a gift box sits on top of a brick staircase *(observed: falling blocks, steering,
walking girl; inferred: the girl must reach the gift)*. Program 0x42 also runs
[Swim](024-swim.md), [Puzzle Connection](077-puzzle-connection.md),
[Transmover](079-transmover.md), [Balloon Boy](070-balloon-boy.md),
[Crazy Fighter](071-crazy-fighter.md), [Jumping Boy](075-jumping-boy.md),
[Rescue Pets](078-rescue-pets.md), [Motorboat](076-motorboat.md), Castle Smasher and Escape The
Trap.

Code entry points *(code, bank 4)*:

- `main` case 72 at 0x08E28E calls **`buildroad_main` (0x091B43)**, then the battery icon
  routine, sets 0x1FEE and calls `wait_frames` with argument 2 (call at 0x08E297).
- The twin case 172 at 0x08E29C reads the return catalog from [0x215B] and calls
  `exit_to_catalog`.

## Gameplay

*(observed)*

- HUD: three girl-face icons at top left (lives *(inferred)*), **SCORE 0000** and **TIME 080**
  counting down at top right.
- The girl (blonde, blue dress) starts at bottom left and walks right and back again by herself.
  At the right a staircase of brown bricks rises to a red gift box with a gold bow. Up at the
  left a ledge of two X-marked crates holds a small red-capped figure; a green plant-like
  creature and a red flower creature stand at the left edge.
- A slice of cake lay on the ground; when the girl walked over it SCORE became **0200**.
  *(code, eleventh pass)* The 200 points show as a floating three-digit number above the girl and
  are added to SCORE when it ends (`buildroad_start_points_popup` 0x027902; the caller passes 200
  after clearing a board cell).
- Blocks (ice-blue, dark-blue with a disc, gold) fall slowly from the top one at a time. Holding
  Right moved a falling block to the right, and it landed on top of the staircase; the next block
  fell where it was steered.
- TIME fell from 080 (frame 200) to 060 (frame 1 199): about 50 frames per unit, a little faster
  than seconds. No game over or clear in 2 400 frames.

- *(Tenth pass, code.)* There are eight levels, each with its own starting board
  (`buildroad_load_board` 0x024ABE); the score is capped at 9 999 (`buildroad_draw_score`
  0x0604B6).
- *(Eleventh pass, code.)* When a cell of the falling piece is in the row just above the girl, she
  switches to action 0x0D (frames 0x11–0x13), with her previous action kept in [0x1AAA]
  (`buildroad_check_piece_over_girl` 0x027DF6, `buildroad_piece_over_girl` 0x027A90). What that
  pose looks like was not observed.

## Controls

| Button | Action |
|--------|--------|
| Left / Right | steer the falling block *(observed)* |
| A / B | turn the falling piece one way / the other *(code, `buildroad_player_input` 0x026871)*; no clear change was seen in play |
| Down | move the falling piece down *(code)* |
| Up | not read *(code)* |
| Back | the shared "paused" box *(observed)* |

## Screens and modes

Play starts at once *(observed)*. Level end, time-up and losing a life were not reached in play.
In code the girl walks along the connected road by herself (`buildroad_update_walker` 0x061383):
reaching the goal clears the level, a gap makes her fall. A fall or time up costs a life, and at
0 lives the game is over; after **8 levels** an all-clear message ends the game
(`buildroad_overlay` 0x0600F6) *(code, bank 4)*.

## Graphics

*(observed)* Lush cartoon jungle with giant trees and a waterfall, a cobbled green floor; glossy
block sprites; blue and red pixel HUD text.

## Sound

*(observed with `MYAC_SPU_TRACE=1`, 2 400 frames)* 111–131 sample starts per 300 frames, 17
distinct waves; none while the pause box was up. Its three most-started waves are the same as
[Transmover](079-transmover.md)'s *(observed)*.

## Unused content

None found by the dead-code/table scan ([tools/find_unused.py](../../tools/find_unused.py), 2026-12-08).

## Notes for ports

- 2-frame wait *(code)*. The TIME counter's rate (about 50 frames per unit, observed) is set by
  the game: one step every [0x1608] game frames (`buildroad_update_time` 0x024E4D) *(code)*.

### Code map

*(code, bank 4)*

| Routine or RAM | Address | Role |
|---|---|---|
| `buildroad_main` / `buildroad_init` | 0x091B43 / 0x091A39 | per-frame handler / set-up on entry (music 0x0A) |
| `buildroad_reset_level` / `buildroad_draw_level_screen` | 0x024A57 / 0x060000 | state 0: level variables, background, HUD |
| `buildroad_overlay` | 0x0600F6 | state 1: level, clear, fell, time up, game over, all clear |
| `buildroad_player_input` | 0x026871 | A/B turn the piece, Left/Right move, Down drops |
| `buildroad_fall_piece` / `buildroad_land_piece` | 0x026A77 / 0x026ACA | one row every 16 frames; land, next piece |
| `buildroad_update_walker` | 0x061383 | the girl walks the connected road: goal or fall |
| `buildroad_update_time` / `buildroad_draw_time` | 0x024E4D / 0x060433 | TIME, one step per [0x1608] frames |
| `buildroad_draw_hud` | 0x06199B | level and score |
| [0x1601] | RAM | state: 0 set-up, 1 overlay, 2 play |
| [0x1602] / [0x1606] / [0x1607] | RAM | level 0–7 / lives / time left |
| [0x160E] | RAM | overlay kind 0–5 |
| [0x1AC3] / [0x1AAB] | RAM | falling piece / the girl's action |
| `buildroad_load_board` / `buildroad_draw_score` | 0x024ABE / 0x0604B6 | eight starting boards / score up to 9 999 |
| `buildroad_start_points_popup` | 0x027902 | floating points number; added to the score at its end |
| `buildroad_check_piece_over_girl` / `buildroad_piece_over_girl` | 0x027DF6 / 0x027A90 | girl action 0x0D while the piece is just above her |

## Open questions

- What the creatures at the left do. (The girl walks by herself and A/B turn the piece *(code)*.)

# Block Construction (BLOCK CONSTRUCTION)

Markers used below: *(observed)* = seen in `myac220emu` with the user's own dump; *(code)* = read
from the disassembly, with CPU addresses in the bank named; *(inferred)* = a conclusion not
checked directly.

## Overview

| | |
|---|---|
| Catalog number | 240 |
| Program ID | 0x23 |
| Flash bank | 2 |
| Menu path | Mini Game → TABLE, entry 20 of 27 ([docs/game-list.md](../../docs/game-list.md#mini-game--table)) |
| Settings screen | none |
| Start the game directly | `myac220emu ROM -c 240` |

A wall-mending puzzle: bricks of several shapes ride a conveyor belt along the bottom, and the player
puts them into the gaps of a wall shape before time runs out *(observed; the placing is inferred and from
the Denver list)*.

Program 0x23 is shared with 10 other games: [Spring Mice](235-spring-mice.md), [Rope Skipping](236-rope-skipping.md), [Link Water Pipe](237-link-water-pipe.md), [Classic Tangram](238-classic-tangram.md), [Brain Age Test](239-brain-age-test.md), [Fruit Family](241-fruit-family.md), [Flag Match](242-flag-match.md), [Wonderful Pompon](244-wonderful-pompon.md), [Trampoline](253-trampoline.md), [Fishing](254-fishing.md). Games in one program share
its code and library routines *(code: one `main` dispatches all of them)*.

Code entry points *(code, bank 2)*:

- `main` case 240 at 0x080342 calls **`blockconstruction_main` (0x042BEE)**, then `menu_draw_battery`, sets
  0x1FEE (commit flags, [docs/memory-map.md](../../docs/memory-map.md)) and calls `wait_frames` (0x085C3C) with argument 2: game logic runs every second frame (30 times a second).
- The twin case 340 at 0x080350 runs no game; it reads the return catalog from [0x215B] and calls
  `exit_to_catalog` ([docs/menu.md](../../docs/menu.md)).
- On entry `blockconstruction_main` calls 0x0451E0 twice, `exit_overlay_allow`, and `sound_play_music` with tune 0x1A (0x042BFB–0x042C13). Each pass it increments [0x1600] and wraps it from 0x7D00 back to 1 (0x042C18–0x042C25).
- The routine at 0x042FDF draws `rand(40)`, reduces it to 0–9 by subtracting 10 (0x042FEC–0x043000) and uses it ×4 as an index into a table at 0xD31E, whose words go to 0x1604, 0x16A3 and 0x16A4 (0x043002–0x043020). This is probably the choice of the next brick *(inferred)*.

## Gameplay

*(observed)*

- At the start: "LEVEL 10", then "GET READY". HUD on a brick tower at the right: **Lv 10**, a clock
  **04:00** counting down, a magnifier with **5**, **Score 0000**.
- In the middle stands a wall outline filled with a grey chequer pattern, with a few small gaps. A crane
  claw runs along a rail at the top.
- Tetromino-like bricks (purple T, green bar, orange L, red square, blue pieces) enter the conveyor at the
  left and move right.
- A white glove cursor moves with the D-pad. In the scripted runs no brick was picked up or placed.
- Both the idle run and the scripted run started at level 10. The code explains it:
  `blockconstruction_main` (0x042BEE) calls `blockconstruction_reset` (0x0451E0) with level 1 (at
  0x042C01) and then at once again with level 10 (at 0x042C0A) *(code; observed with `MYAC_WATCH`:
  the level word [0x1673] was written 1 and then 0x0A in frame 0)*. Levels 1–9 are never played;
  see Unused content.
- The [Denver GMP-270C games overview](https://cdn-reichelt.de/documents/datenblatt/E910/DENVER_GMP-270_GAMES.pdf) (a PDF on cdn-reichelt.de for another handheld that carries the same game titles) says to drag bricks from the conveyor into the open spaces, that they can be rotated, that
  bricks not needed go into the bin for points, and that a wall built in one colour earns a bonus.
  In this game the bin **costs** a point instead (see Rules).

### Rules *(code, bank 2, eighth pass)*

- **Levels.** After a finished wall (sfx 0xC) the next level follows, up to level 17 (0x11); after
  level 17 the game returns to the menu (`blockconstruction_banners` 0x0440E0). Starting at level
  10, a game therefore has 8 walls.
- **Clock.** 4:00 per level, counted at 30 ticks a second (7 200 ticks); each of the last 10
  seconds plays sfx 0x30, and at 0:00 the time is up (sfx 0x31), which ends the game
  (`blockconstruction_score_and_clock` 0x044375, `blockconstruction_banners`).
- **Bin.** Every brick that falls into the bin takes **1 point** off the score, never below 0:
  both the bricks that run off the end of the conveyor (`blockconstruction_conveyor_bin` 0x044655)
  and the ones the player drops there (`blockconstruction_held_brick_bin` 0x044803). *(Observed:
  with the score poked to 5 at frame 300 and no input, it fell 4, 3, 2, 1, 0 at frames 1 223–1 889
  as bricks ran off the conveyor, written at 0x0447A5, and then stayed 0.)* This differs from the
  Denver text above.
- **Brick.** B rotates the held brick through the four turns of its shape (sfx 0x55)
  (`blockconstruction_press_b` 0x04391B, `blockconstruction_rotate_brick` 0x043A2B). The cursor
  moves 3, then 4, then 5 px a step the longer a direction is held
  (`blockconstruction_cursor_speed` 0x0451C0).
- **Magnifier.** Five per level. In magnifier mode, A on a wall cell fills it with the correct
  part of the level's pattern (sfx 0x54); B leaves the mode and gives the magnifier back
  (`blockconstruction_magnifier_fill` 0x044977, `blockconstruction_press_b`).
- **Colour bonus.** When the wall is complete, every connected region of one colour with more
  than 4 cells adds cells ÷ 4 to the score (sfx 0x57) (`blockconstruction_colour_bonus` 0x044B19).

## Controls

| Button | Action |
|--------|--------|
| D-pad | move the cursor *(observed)* |
| A | take/place a brick, per the Denver list; not achieved here |
| B | rotate the held brick; in magnifier mode, cancel and get the magnifier back *(code, 0x04391B)*; no effect seen with nothing held *(observed)* |
| Back (port C bit 11) | the shared "paused" box with resume / exit; Back at frame 800 opened it and A at 870 resumed play *(observed)* |

## Screens and modes

LEVEL 10 → GET READY → play *(observed)*. Finishing a wall and time-out were not reached.

## Graphics

*(observed)* A painted town with a rainbow behind a mechanical frame (chains, a cog, a conveyor of gears); glossy bricks.

## Sound

*(observed with `MYAC_SPU_TRACE=1`, `-c 240 -f 2400`, no input)* Sample starts per 300 frames: 46, 57, 46, 54, 58, 63, 56, 65;
16 distinct waves; most started: 0x151053, 0x14F495, 0x150DD1. The starts never stop, so the music keeps going through the run (no drop-out).

## Unused content

None found by the dead-code/table scan ([tools/find_unused.py](../../tools/find_unused.py), 2026-12-08). Levels 1–9 are never played because the game resets to level 10 right after level 1; with that second call patched to level 1 the game showed "Lv 01" and a different wall *(observed)*. See [unused content](../unused-content-games.md#block-construction-nine-walls-before-the-starting-level-bank-2).

## Notes for ports

- Logic every second frame (wait argument 2) *(code)*.

### Code map

*(code, bank 2)*

| Routine or RAM | Address | Role |
|---|---|---|
| `blockconstruction_main` | 0x042BEE | per-frame handler; resets to level 1, then level 10 |
| `blockconstruction_reset` | 0x0451E0 | (level, arg, score): conveyor, cursor, crane, 5 magnifiers, clock 4:00, wall pattern |
| `blockconstruction_banners` | 0x0440E0 | LEVEL banner; next level, or exit after level 17 or time up |
| `blockconstruction_score_and_clock` | 0x044375 | score digits; clock, warning and time up |
| `blockconstruction_conveyor_bin` / `blockconstruction_held_brick_bin` | 0x044655 / 0x044803 | brick into the bin, score − 1 |
| `blockconstruction_press_b` / `blockconstruction_rotate_brick` | 0x04391B / 0x043A2B | B: rotate, or leave magnifier mode |
| `blockconstruction_magnifier_fill` | 0x044977 | magnifier fills a wall cell |
| `blockconstruction_colour_bonus` | 0x044B19 | colour regions > 4 cells: + cells ÷ 4 |
| `blockconstruction_cursor_speed` | 0x0451C0 | cursor 3 / 4 / 5 px |
| [0x1673] / [0x1674] / [0x1681] | RAM | level / score / magnifiers left |
| 0x16C3 | RAM | wall grid, 12-px cells, 23 words a row |

## Open questions

- (Answered: the start at level 10 is a second reset call; the magnifier fills a cell correctly;
  B rotates a brick *(code)*.)

# Seven (SEVEN)

Markers used below: *(observed)* = seen in `myac220emu` with the user's own dump; *(code)* = read
from the disassembly, with CPU addresses in the bank named; *(inferred)* = a conclusion not
checked directly.

## Overview

| | |
|---|---|
| Catalog number | 280 |
| Program ID | 0x31 |
| Flash bank | 3 |
| Menu path | Mini Game → PUZZLE, entry 25 of 36 ([docs/game-list.md](../../docs/game-list.md#mini-game--puzzle)) |
| Start it | `myac220emu ROM -c 280` |

A number-block dropping puzzle on a seven-column board: numbered round blocks (1 to 5 seen) are
dropped one at a time into a column, some blocks vanish for points with chain bonuses, and new
rows push up from the bottom *(observed)*. The set-up recalls Drop7 (2009), where numbered discs
dropped into a 7 × 7 grid vanish when their number equals the count of discs in their row or
column (checked with a web search: [Wikipedia, "Drop7"](https://en.wikipedia.org/wiki/Drop7));
the clearing rule of this game was not confirmed, and no link between the two was checked.
Program 0x31 also runs [Silversphere](272-silversphere.md),
[Bomb Chain Unlimited](277-bomb-chain-unlimited.md), [Move Squares](281-move-squares.md),
[Puzzle Ball](287-puzzle-ball.md), [Hell Marksman](269-hell-marksman.md),
[Anti Gravity Robo](274-anti-gravity-robo.md), [IQ Cow](271-iq-cow.md),
[Water Rescue](273-water-rescue.md), [Piggy Golf](275-piggy-golf.md) and other Mini Games.

Code entry points *(code, bank 3)*:

- `main` case 280 at 0x0B3C39 calls **`seven_main` (0x00E77C)**, then the battery icon routine,
  sets 0x1FEE and calls `wait_frames` with argument 1 (call at 0x0B3C42).
- The twin case 380 at 0x0B3C47 reads the return catalog from [0x2161] (not [0x215B] as in banks
  1, 2, 4, 5 and 7) and calls `exit_to_catalog`.

## Gameplay

*(observed)*

- "LEVEL 1" banner over a 7-column board in a candy-machine frame. HUD at the right: a starburst
  with **LEVEL 01**, **SCORE 00000**, **Block Remaining 030/030**. At the left a clock icon over a
  tall green bar that slowly empties.
- Blocks: 1 purple, 2 pink, 3 yellow, 4 red, 5 blue (the 5 is drawn like an S). The next block
  waits in a row of seven slots along the top; Left/Right move it and its column is shaded; A
  drops it. Each drop seemed to take 1 from Block Remaining. *(code, bank 3)* Block Remaining
  [0x1604] is only written at level start (0x00EA82) and in `seven_resolve_board`, where it is
  reduced by a count and clamped at 0 (0x00F2BA/0x00F2C3); the code points to cleared blocks
  being subtracted rather than drops. The observation was not rechecked.
- Blocks vanished with floating **+10**, **+30** and **+50** marks; a star with **×2** or **×4**
  appeared during chains. Block Remaining had fallen to 004 by the end of the generic run.
- Full rows of new blocks rose from the bottom (with a gold line flash), pushing the stack up.
  When they rise was not determined in play; in code a row may be pushed up after a drop that
  clears nothing (`seven_resolve_board` 0x00EE91, `seven_push_row` 0x00F6DC) *(code, bank 3)*;
  the exact condition was not decoded.
- *(code)* The **green bar is the level time**: table 0xB044[level] × 60 frames, counted down
  while the player is placing or the board is resolving; a warning sound plays every 60 frames in
  the last 600. At 0 the game shows time up and then GAME OVER. A cleared block scores 10 × (chain
  step + 1) and is taken off Block Remaining; at **0 blocks remaining** the level is cleared. A
  block reaching the top row also ends the game. There are **8 levels** (each starts with
  level/3 + 1 random rows); after the eighth an all-clear banner shows and the game leaves to the
  menu.

## Controls

| Button | Action |
|--------|--------|
| Left / Right | move the next block over a column *(observed)* |
| A | drop the block *(observed)* |
| B, Up, Down | no clear effect *(observed)* |
| Back | the shared "paused" box *(observed)* |

## Screens and modes

LEVEL n → play *(observed)*. The end of the 30 blocks, game over and level 2 were not reached in
play; in code: LEVEL n → play → level clear (8 levels) → all clear; time up / top row reached →
GAME OVER → menu *(code)*.

## Graphics

*(observed)* Pink-and-purple candy theme: a gumball-machine frame, rounded gem-like number
blocks, a dotted white grid, yellow pipes along the top.

## Sound

*(observed with `MYAC_SPU_TRACE=1`, 2 400 frames)* 90–127 sample starts per 300 frames, 22
distinct waves; none while the pause box was up.

## Unused content

None found by the dead-code/table scan ([tools/find_unused.py](../../tools/find_unused.py), 2026-12-08).

## Notes for ports

- 1-frame wait *(code)*. Bank 3's twin case reads the return catalog from 0x2161 *(code)*.

### Code map

*(code, bank 3)*

| Routine or RAM | Address | Role |
|---|---|---|
| `seven_main` / `seven_init` | 0x00E77C / 0x00E7C7 | per-frame handler / set-up on entry (music 9) |
| `seven_update` | 0x00E838 | board, HUD, play-state switch, level timer |
| `seven_new_level` | 0x00EA66 | time and block count from tables 0xB044 / 0xB04C; starting rows |
| `seven_drop_input` | 0x00ED73 | state 0: Left/Right column, A drops |
| `seven_resolve_board` | 0x00EE91 | state 5: clears, falls, chain score, rising rows |
| `seven_push_row` / `seven_random_block` | 0x00F6DC / 0x00E9F6 | new bottom row / weighted random value |
| `seven_draw_board` / `seven_draw_hud` | 0x00ECE4 / 0x00EB60 | 7 × 7 board / bar, level, score, blocks |
| `seven_exit` | 0x00EB40 | leave to the menu |
| [0x1640] | RAM | play state (6 banner, 0 control, 5 resolve, 1 clear, 2 time up, 3 game over, 7 all clear) |
| [0x1600] | RAM | level 0–7 |
| [0x1601]:[0x1602] / [0x1603] / [0x1604] | RAM | score / time left in frames (green bar) / blocks remaining |
| 0x1605 / 0x1636 | RAM | 7 × 7 board (row 0 at the bottom) / per-row clear masks |
| [0x163D] / [0x163E] | RAM | next block / chain step |

## Open questions

- The exact clearing rule (the code adds 100 to cells in the row and column of a placed block and
  clears by value; not fully decoded). The green bar and 0 blocks remaining are settled above
  *(code)*.

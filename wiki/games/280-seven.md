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
  drops it. Each drop takes 1 from Block Remaining.
- Blocks vanished with floating **+10**, **+30** and **+50** marks; a star with **×2** or **×4**
  appeared during chains. Block Remaining had fallen to 004 by the end of the generic run.
- Full rows of new blocks rose from the bottom (with a gold line flash), pushing the stack up.
  When they rise (bar empty or a number of drops) was not determined.

## Controls

| Button | Action |
|--------|--------|
| Left / Right | move the next block over a column *(observed)* |
| A | drop the block *(observed)* |
| B, Up, Down | no clear effect *(observed)* |
| Back | the shared "paused" box *(observed)* |

## Screens and modes

LEVEL n → play *(observed)*. The end of the 30 blocks, game over and level 2 were not reached.

## Graphics

*(observed)* Pink-and-purple candy theme: a gumball-machine frame, rounded gem-like number
blocks, a dotted white grid, yellow pipes along the top.

## Sound

*(observed with `MYAC_SPU_TRACE=1`, 2 400 frames)* 90–127 sample starts per 300 frames, 22
distinct waves; none while the pause box was up.

## Unused content

None found; not searched.

## Notes for ports

- 1-frame wait *(code)*. Bank 3's twin case reads the return catalog from 0x2161 *(code)*.

## Open questions

- The exact clearing rule, the meaning of the green bar, and what happens at 0 blocks remaining.

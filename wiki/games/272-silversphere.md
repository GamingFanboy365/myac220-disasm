# Silversphere (SILVERSPHERE)

Markers used below: *(observed)* = seen in `myac220emu` with the user's own dump; *(code)* = read
from the disassembly, with CPU addresses in the bank named; *(inferred)* = a conclusion not
checked directly.

## Overview

| | |
|---|---|
| Catalog number | 272 |
| Program ID | 0x31 |
| Flash bank | 3 |
| Menu path | Mini Game → PUZZLE, entry 23 of 36 ([docs/game-list.md](../../docs/game-list.md#mini-game--puzzle)) |
| Start it | `myac220emu ROM -c 272` |

A tile puzzle against the clock: a silver ball rolls one tile at a time over sandstone platforms in
the sea, a wooden crate stands in the way, and a glowing blue ring on a separate platform is the
goal *(observed: layout; inferred: the goal)*. Silversphere is also the name of a Miniclip Flash
game in which a ball is rolled to a goal in a warehouse-puzzle (Sokoban-like) way (checked with a
web search: [GIGAZINE, 2007](https://www.gigazine.net/gsc_news/en/20070224_silversphere)); its
author Damien Clarke also made Bloxorz (see [Rolling Box](054-rolling-box.md); source:
[Flash Gaming Wiki, "Bloxorz"](https://flashgaming.fandom.com/wiki/Bloxorz)). No link between this
game and the Flash game was checked beyond the shared name. Program 0x31 also runs
[Bomb Chain Unlimited](277-bomb-chain-unlimited.md), [Seven](280-seven.md),
[Move Squares](281-move-squares.md), [Puzzle Ball](287-puzzle-ball.md),
[Hell Marksman](269-hell-marksman.md), [Anti Gravity Robo](274-anti-gravity-robo.md),
[IQ Cow](271-iq-cow.md), [Water Rescue](273-water-rescue.md) and other Mini Games.

Code entry points *(code, bank 3)*:

- `main` case 272 at 0x0B3B89 calls **`silversphere_main` (0x07A0B2)**, then the battery icon
  routine, sets 0x1FEE and calls `wait_frames` with argument 2 (call at 0x0B3B92).
- The twin case 372 at 0x0B3B97 reads the return catalog from [0x2161] and calls
  `exit_to_catalog`.

## Gameplay

*(observed)*

- HUD bar at the bottom: **LEVEL 01**, **SCORE 000**, **TIME 29** counting down at about real
  time (30 after a restart).
- Level 1: the ball at the top-left corner of a sandstone platform; a wooden crate on a narrow
  middle section; the blue ring on a separate platform to the right, across a gap of water;
  another platform below, sea rocks and a ruin of stone pillars.
- Each D-pad press rolls the ball one tile. Rolling it off the edge into the water: the ball
  turns blue-green and sinks, **FAIL!** appears, the screen darkens and the level restarts.
- When TIME reaches 00, **TIME UP** appears in red and the level restarts.

## Controls

| Button | Action |
|--------|--------|
| D-pad | roll the ball one tile *(observed)* |
| A, B | no visible effect *(observed)* |
| Back | the shared "paused" box *(observed)* |

## Screens and modes

Play → FAIL! / TIME UP → restart *(observed)*. Reaching the ring was not achieved.

## Graphics

*(observed)* A deep-blue sea with white foam around rocks, cream sandstone tiles with bevelled
edges, a chrome ball, a cyan glowing ring; a dark-blue capsule-shaped HUD bar with yellow digits.

## Sound

*(observed with `MYAC_SPU_TRACE=1`, 2 400 frames)* 74–92 sample starts per 300 frames, 18
distinct waves; none while the pause box was up.

## Unused content

None found; not searched.

## Notes for ports

- 2-frame wait *(code)*; the timer still showed about real seconds *(observed)*.

## Open questions

- How the gap to the goal is crossed (pushing the crate into the water as a bridge is a guess);
  what scores points.

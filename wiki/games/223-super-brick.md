# Super Brick (SUPER BRICK)

Markers used below: *(observed)* = seen in `myac220emu` with the user's own dump; *(code)* = read
from the disassembly, with CPU addresses in the bank named; *(inferred)* = a conclusion not
checked directly.

## Overview

| | |
|---|---|
| Catalog number | 223 |
| Program ID | 0x41 |
| Flash bank | 4 |
| Menu path | Mini Game → PUZZLE, entry 18 of 36 ([docs/game-list.md](../../docs/game-list.md#mini-game--puzzle)) |
| Start it | `myac220emu ROM -c 223` |

A gem puzzle inside a small wall of bricks: a **MISSION** list asks for two pink, two green, two
yellow and two blue gems, so the aim is probably to clear gems of each colour by moving them
together *(inferred; no gem was moved or cleared in the runs)*. Program 0x41 also runs
[Panda Labyrinth](230-panda-labyrinth.md), [Seize Jewelry](222-seize-jewelry.md),
[Greedy Girl](229-greedy-girl.md), [Good Fisherman](218-good-fisherman.md),
[Open Gold Box](221-open-gold-box.md), [Gas Station](226-gas-station.md),
[Cake Store](232-cake-store.md), [Motocross](220-motocross.md), [Dodgeball](228-dodgeball.md),
[Beach Volleyball](231-beach-volleyball.md), [Cake Party](215-cake-party.md),
[Super Porter](225-super-porter.md) and other games.

Code entry points *(code, bank 4)*:

- `main` case 223 at 0x08E3F7 calls **`superbrick_main` (0x068E18)**, then the battery icon
  routine, sets 0x1FEE and calls `wait_frames` with argument 2 (call at 0x08E400).
- The twin case 323 at 0x08E405 reads the return catalog from [0x215B] and calls
  `exit_to_catalog`.

## Gameplay

*(observed)*

- "LEVEL-1" banner. Top bar: **SCORE 0000**, **LEVEL 1**, **BONUS 0300**. BONUS counts down by
  10 about every 80–100 frames.
- At the left a parchment **MISSION** card lists pink × 2, green × 2, yellow × 2, blue × 2, with a
  blue **RESET** button below.
- The board is a small structure of brown brick cells (roughly 8 × 4, with a step at the top
  right) in front of a rocky canyon; faceted gems of the four colours sit in some cells.
- A red arrow pointer moves cell by cell; a green dashed frame marks the cell under it. Holding
  A put green corner marks on the gem under the pointer (selected *(inferred)*), but pressing a
  direction while holding A, or A then a direction, did not visibly move a gem.
- B restarted the level (BONUS back to 0300).

## Controls

| Button | Action |
|--------|--------|
| D-pad | move the pointer *(observed)* |
| A | select the gem under the pointer *(observed: corner marks while held)* |
| B | restart the level *(observed)* |
| Back | the shared "paused" box *(observed)* |

## Screens and modes

LEVEL n → play *(observed)*. No gem move, clear, mission completion or time-out of the bonus was
seen.

## Graphics

*(observed)* A desert canyon with sandstone cliffs and blue sky, framed by a carved sandstone
border; small faceted gem sprites; green and yellow pixel digits in the top bar.

## Sound

*(observed with `MYAC_SPU_TRACE=1`, 2 400 frames)* 85–96 sample starts per 300 frames, 18
distinct waves; none while the pause box was up.

## Unused content

None found by the dead-code/table scan ([tools/find_unused.py](../../tools/find_unused.py), 2026-12-08).

## Notes for ports

- 2-frame wait *(code)*.

### Code map

*(code, bank 4; Gold Miner template)* `superbrick_main` (0x068E18) is the per-frame handler;
`superbrick_init` (0x08588D) runs on entry (music 8); `superbrick_play_frame` (0x068DF9) is state 0
of [0x1601]; `superbrick_handle_fade_request` (0x085824) runs fades from [0x1600]. The gem and
mission routines have not been named.

## Open questions

- How a gem is moved (push into gaps? gravity?); what clears gems; whether the bonus counts into
  the score.

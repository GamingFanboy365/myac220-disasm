# Pass Maze Road (PASS MAZE ROAD)

Markers used below: *(observed)* = seen in `myac220emu` with the user's own dump; *(code)* = read
from the disassembly, with CPU addresses in the bank named; *(inferred)* = a conclusion not
checked directly.

## Overview

| | |
|---|---|
| Catalog number | 437 |
| Program ID | 0x52 |
| Flash bank | 5 |
| Menu path | Mini Game → PUZZLE, entry 33 of 36 ([docs/game-list.md](../../docs/game-list.md#mini-game--puzzle)) |
| Start it | `myac220emu ROM -c 437` |

A maze puzzle with holes: a blue smiley ball leaves its niche at the bottom left and must reach a
blue swirl at the top right without falling into one of the dark holes on the field *(observed:
start, goal markers, falling into a hole)*. Program 0x52 also runs [Funny Face](433-funny-face.md),
[Happy Smile](434-happy-smile.md), [Return Capsule](440-return-capsule.md),
[Telescope Pole](441-telescope-pole.md), [Fly Through Flowers](431-fly-through-flowers.md),
[Full Moon Night](432-full-moon-night.md), [Monkey Brothers](436-monkey-brothers.md),
[Icecream](435-icecream.md), [Fish Killer](430-fish-killer.md), [Pinball](438-pinball.md),
[Polar Bear](439-polar-bear.md) and [Color Stone Loops](442-color-stone-loops.md).

Code entry points *(code, bank 5)*:

- `main` case 437 at 0x08FCED calls **`passmazeroad_main` (0x08E577)**, then the battery icon
  routine, sets 0x1FEE and calls `wait_frames` with argument 2 (call at 0x08FCF6).
- The twin case 537 at 0x08FCFB reads the return catalog from [0x215B] and calls
  `exit_to_catalog`.

## Gameplay

*(observed)*

- "Level 1" banner, then a very plain screen: a light-grey field between a band of blurred pastel
  tiles at the top and a red-and-purple striped band at the bottom. There is no score, timer or
  level number on screen.
- Level 1: the ball sits in a round niche in the bottom band at the left; the swirl sits in a niche
  in the top band at the right; five dark round holes lie on the field (two at upper left, two at
  right, one in between).
- The ball stays in its niche until Up is pressed (Right, Down and A before that did nothing).
  After that each press moves it.
- In the generic run the ball, after a Right press, ran into a hole near the top left: it turned to
  a sad face, **Try Again!** appeared, and "Level 1" started again.

## Controls

| Button | Action |
|--------|--------|
| D-pad | move the ball (Up first, to leave the niche) *(observed)* |
| A, B | no visible effect *(observed)* |
| Back | the shared "paused" box *(observed)* |

## Screens and modes

Level n → play → Try Again! → Level n *(observed)*. Reaching the swirl was not achieved.

## Graphics

*(observed)* Minimal: flat grey field, simple dark discs for holes, a glossy cyan ball with a
face, a swirl candy-like goal; the bands look like heavily scaled-down photographs.

## Sound

*(observed with `MYAC_SPU_TRACE=1`, 2 400 frames)* almost silent: only 5 sample starts in 2 400
frames, each at a game event (frames 1 001, 1 401, 1 601, 1 611, 2 101), no music. A static
call-graph search of the bank 5 disassembly finds no path from `passmazeroad_main` to
`sound_play_music` (0x08CBF2), while Funny Face, Happy Smile, Telescope Pole, Button Jumper and
Cylinders do reach it *(code; indirect calls not followed)*. So the lack of music is probably the
game's own design, not an emulator fault *(inferred)*.

## Unused content

None found by the dead-code/table scan ([tools/find_unused.py](../../tools/find_unused.py), 2026-12-08).

## Notes for ports

- 2-frame wait *(code)*. No background music *(observed, see Sound)*.

### Code map

*(code, bank 5)* Only the routines below are named so far; the game logic itself is not yet mapped.

| Routine or RAM | Address | Role |
|---|---|---|
| `passmazeroad_main` | 0x08E577 | per-frame handler |
| `passmazeroad_init` | 0x08E079 | on entry: video, RAM clear, set-up (sub_08DEDC, sub_08DF57), start values 0x1602/0x1603 and 0x1651–0x1664 |

## Open questions

- Does the ball move one cell per press or roll until it stops? (The run into a hole after one
  press suggests rolling.) How many levels are there?

# Icecream (ICECREAM)

Markers used below: *(observed)* = seen in `myac220emu` with the user's own dump; *(code)* = read
from the disassembly, with CPU addresses in the bank named; *(inferred)* = a conclusion not
checked directly.

## Overview

| | |
|---|---|
| Catalog number | 435 |
| Program ID | 0x52 |
| Flash bank | 5 |
| Menu path | Mini Game → VENTURE, entry 20 of 21 ([docs/game-list.md](../../docs/game-list.md#mini-game--venture)) |
| Start it | `myac220emu ROM -c 435` |

A serving game on four long counters, laid out like [Soda Pop](088-soda-pop.md) (program 0x13)
but with an ice-cream seller and its own graphics; the two do not share code (different
programs and banks). Program 0x52 also runs [Fish Killer](430-fish-killer.md),
[Pinball](438-pinball.md), [Polar Bear](439-polar-bear.md),
[Color Stone Loops](442-color-stone-loops.md) and Funny Face, Happy Smile, Pass Maze Road, Return
Capsule, Telescope Pole, Fly Through Flowers, Full Moon Night and Monkey Brothers.

Code entry points *(code, bank 5)*: case 435 of the program's main switch, at 0x08FCBE, calls
**`icecream_main` (0x095AAD)**, then the frame wait with argument 2 (call at 0x08FCC7).

## Gameplay

*(observed)*

- "Level 1". HUD: a clock at top left starting at **5:00**, a coin with the takings (0) and
  **GOAL: 3000** along the bottom.
- Four golden, bread-like counters run from the left towards the right, where a girl in a chef's
  hat stands before a glass display of ice creams and cakes. Customers (a girl with a starry
  headband, a boy with glasses, a blue rabbit-hooded child) appear at the far left of a counter and
  walk along it towards her.
- Up/Down moved the seller from counter to counter. No serve was achieved in the runs, so the
  takings stayed 0 and the customers' fate at the end of the counter was not seen.
- The clock ran at about real time (4:58 at frame 375, 4:16 at frame 2 875), unlike Soda Pop's
  clock in the emulator.

## Controls

| Button | Action |
|--------|--------|
| Up / Down | move the seller between counters *(observed)* |
| A | probably serve *(inferred from Soda Pop; not seen)* |
| Left, Right, B | no effect seen *(observed)* |
| Back (port C bit 11) | pause box with resume / exit; exit returns to the main menu (frame 1 078) *(observed)* |

## Screens and modes

Level 1 → play *(observed)*. Time-up and goal were not reached.

## Graphics

*(observed)* A bright park background with trees and a city skyline, four puffy golden counters
in perspective, a pastel shop display at right, large-headed cartoon characters.

## Sound

*(observed with `MYAC_SPU_TRACE=1`)* About 140–160 sample starts per 500 frames; the scripted and
idle runs started exactly the same samples (in the first 2 000 frames), so the inputs used did not
cause any sound. With the emulator build that fixes the song-loop timing, a 2 700-frame run with
no input started 81–95 samples per 300 frames from start to end, with no gap *(observed)*. Earlier
builds stopped all sound partway through this game (an emulator bug, since fixed).

## Unused content

None found.

## Notes for ports

- Frame wait argument 2 *(code)*.

## Open questions

- How serving works and what each sale pays; what happens when a customer reaches the seller.

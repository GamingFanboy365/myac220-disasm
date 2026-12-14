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
  clock in the emulator. The code explains it: the clock counts 30 game frames per second, and
  the game loop waits 2 video frames, so one displayed second is 60 video frames (see Rules).

### Rules

*(code, bank 5)*

- **3 levels** ([0x1602] = level − 1). States [0x1604]: 0 level banner, 1 play, 3 level clear,
  4 time up.
- Per level (tables in ROM): **goal** 3000, 5000, 8000 (0xDB5C); **clock** 5:00, 5:30, 6:00
  (0xDB5F, 3 words per level); a **new customer** on a random counter (rand(4)) every 400, 300,
  250 game frames (0xDB8B); a customer may **wait** at most 200, 150, 100 game frames (0xDB8E)
  (`icecream_level_setup` 0x07D230, `icecream_update_customers` 0x07D75D).
- Up/Down choose the target counter [0x1668]; the seller then moves one counter every 5 game
  frames towards it (`icecream_move_seller` 0x07D526).
- A customer who waits too long leaves and **costs 100** (popup sprite 0xAA); this also resets the
  combo. A served customer pays with a combo popup (sprite 0xA6, combo [0x1669] up to 3) and sfx
  0x40 (`icecream_update_customers`). Twenty game frames after a popup its value is added to the
  takings, which **never go below 0** (`icecream_update_takings` 0x07E050).
- **Dishes:** a serve puts a dish on the seller's counter, and it slides along it. A dish that
  reaches the far end without meeting a customer falls off: **−100** (popup sprite 0xAA), the combo
  is reset and sfx 0x41 plays as it drops (`icecream_update_dishes` 0x07DA57).
- **Clock:** 30 game frames per second; sfx 0x42 each second of the last 9 seconds; at 0:00 the
  state is 4 (time up) with sfx 0x43 (`icecream_update_clock` 0x07DDEB).
- **Goal:** when the takings reach the level's goal the state is 3 (level clear, sfx 0x14). The
  banners run on a 21-frame counter: banner → play after 5 steps; clear → next level after 5,
  or after level 3 the exit at 9; time up → the exit at 11 (`icecream_state_timer` 0x07E165).
  So running out of time ends the game.

## Controls

| Button | Action |
|--------|--------|
| Up / Down | move the seller between counters *(observed)* |
| A | serve *(inferred from Soda Pop and the code's served-customer path; not seen)* |
| Left, Right, B | no effect seen *(observed)*; the input routine reads the whole D-pad and A, but not B *(code, `icecream_read_input` 0x0945EF)* |
| Back (port C bit 11) | pause box with resume / exit; exit returns to the main menu (frame 1 078) *(observed)* |

## Screens and modes

Level 1 → play *(observed)* → goal reached → next level (after level 3 the exit), or time up → exit *(code)*. Time-up and goal were not reached in the emulator.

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

### Code map

*(code, bank 5)* One small frame-loop engine shared with the other games of this group (Polar Bear,
Icecream, Happy Smile, Funny Face, Earn Stars): on entry the game RAM 0x1600.. (0x8E words) is
cleared and the random generator seeded from the frame counter [0x2044]; then every frame the
screen set-up (only while [0x1600] is 0), input, update and drawing run.

| Routine or RAM | Address | Role |
|---|---|---|
| `icecream_main` | 0x095AAD | per-frame handler |
| `icecream_init` | 0x095AD8 | RAM clear, srand, music 12 |
| `icecream_screen_setup` | 0x094555 | palette, TEXT layer 0 map, start-up routines, fade-in |
| `icecream_read_input` | 0x0945EF | reads the D-pad and A |
| `icecream_update` | 0x09470C | game logic step |
| `icecream_draw` | 0x0945A2 | sprite drawing |
| [0x1600] | RAM | frame counter (0 = set up the screen) |
| `icecream_level_setup` | 0x07D230 | takings 0, clock, counters, first customer timer |
| `icecream_move_seller` | 0x07D526 | one counter every 5 frames towards the target |
| `icecream_update_customers` | 0x07D75D | arrivals, waiting, leaving, paying |
| `icecream_update_dishes` | 0x07DA57 | served dishes slide; one that meets nobody falls, −100 |
| `icecream_update_clock` | 0x07DDEB | 30 frames per second, warning sfx, time up |
| `icecream_update_takings` | 0x07E050 | popup value → takings; goal test |
| `icecream_state_timer` | 0x07E165 | banner, clear and time-up timing |
| `icecream_draw_clock` | 0x07DD18 | m:ss |
| [0x1602] | RAM | level − 1 |
| [0x1604] | RAM | state |
| [0x1605] | RAM | takings |
| [0x1667] / [0x1668] | RAM | seller counter / target counter |
| [0x1669] | RAM | combo (up to 3) |
| [0x1680]–[0x1682] | RAM | clock minutes / seconds / frames |

## Open questions

- What each sale pays and how the combo raises it; what happens when a customer reaches the
  seller. (Answered: a customer who waits too long leaves and costs 100.)

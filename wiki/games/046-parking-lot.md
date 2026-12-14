# Parking Lot (PARKING LOT)

Markers used below: *(observed)* = seen in `myac220emu` with the user's own dump; *(code)* = read
from the disassembly, with CPU addresses in the bank named; *(inferred)* = a conclusion not
checked directly.

## Overview

| | |
|---|---|
| Catalog number | 46 |
| Program ID | 0x21 |
| Flash bank | 2 |
| Menu path | Mini Game → PUZZLE, entry 6 of 36 ([docs/game-list.md](../../docs/game-list.md#mini-game--puzzle)) |
| Start it | `myac220emu ROM -c 46` |

A traffic-jam sliding puzzle: a red car with a white arrow must leave a crowded car park through
the gap in the right-hand wall, and the other cars and trucks are in the way *(observed:
layout; the exit itself was not reached)*. The layout matches Nob Yoshigahara's Rush Hour, a 6 × 6
sliding-block puzzle where the red car must be freed from a jam of cars and trucks (checked with
a web search: [Wikipedia, "Rush Hour (puzzle)"](https://en.wikipedia.org/wiki/Rush_Hour_(puzzle)));
no link between the two was checked. Program 0x21 also runs [Dogs](047-dogs.md),
[Rolling Box](054-rolling-box.md), [Hare Fighter](033-hare-fighter.md),
[Pool Party](243-pool-party.md), [Pirate Landing](255-pirate-landing.md),
[Homeward Journey](031-homeward-journey.md), [Minibee](053-minibee.md),
[Cartoon Match](055-cartoon-match.md) and other Mini Games.

Code entry points *(code, bank 2)*:

- `main` case 46 at 0x0801F8 calls **`parkinglot_main` (0x065400)**, then the battery icon
  routine, sets 0x1FEE and calls `wait_frames` with argument 1 (call at 0x080201): logic every
  frame.
- The twin case 146 at 0x080206 runs no game; it reads the return catalog from [0x215B] and
  calls `exit_to_catalog` ([docs/menu.md](../../docs/menu.md)).

## Gameplay

*(observed)*

- "LEVEL 01" banner, then the board: a walled 6 × 6 car park seen from above, with
  black-and-orange hatched bays, a helipad circle, and an exit opening to a road on the right of
  the red car's row. Outside: a pavement with red-and-white parasols and a palm bush.
- Vehicles on level 1: the red car (row 2, at the left wall), lime-green cars, two blue vans and
  three long orange trucks.
- HUD: a number at top left (**0**) and **00 / 50** at top right *(observed)*. The code confirms
  the top-left number is the score [0x1613] and the pair is the moves used [0x161B] out of the
  level's limit [0x161A] *(code, bank 2, `parkinglot_draw_hud` 0x07700E)*.
- A white glove moves one cell per D-pad press. A on an empty cell does nothing. A on a car hid
  the glove (the car is taken *(inferred)*); a second A, after a Right press, brought the glove
  back and the counter went **00 → 01**. Where exactly the car went was not made out in the
  frames.

## Controls

| Button | Action |
|--------|--------|
| D-pad | move the glove one cell *(observed)*; while a car is held, slide it *(code, `parkinglot_input_move_vehicle` 0x0650E6)* |
| A | take a car / let it go *(observed: glove hides and returns, move counter +1)*; letting go counts one move *(code)* |
| B | no effect seen *(observed)* |
| Back | the shared "paused" box *(observed)* |

## Screens and modes

LEVEL nn → play *(observed)*. Freeing the red car, running out of the 50 moves and later levels
were not reached in play. From the code *(bank 2)*:

- Releasing a car when the moves already exceed the limit gives the game-over message and the game
  returns to the menu (`parkinglot_input_move_vehicle`). A second game-over test fires when
  [0x1612] drops to −10 or below (`parkinglot_check_game_over` 0x064F08; what [0x1612] counts was
  not traced).
- When the red car's exit condition holds, the level clear shows a bonus of (limit − moves used) ×
  50, added to the score in steps of 150 (`parkinglot_msg_clear_init` 0x0771D4).
- **8 levels**: after the eighth a final message ends the game (`parkinglot_update_vehicles`
  0x064634). The 20 puzzles are put in a random order at start: entries 0–19, with five random
  swaps between the first and second halves (`parkinglot_shuffle_puzzles` 0x06538F), so a game
  plays 8 of 20 layouts *(inferred from the order table and the level count)*.
- **Walls and the exit** *(tenth pass)*: a sliding vehicle stops at the lot walls (x ≤ 0x20,
  y ≤ 0x18, bottom > 0xD9, right > 0xE1) except in the exit gap (y 0x59–0x98). A vehicle passing
  the right edge there drives out to x 0x141 and sets the state [0x1600] = 3
  (`parkinglot_vehicle_can_move` 0x064336). Each step of a held vehicle moves it one 32-pixel cell
  (`parkinglot_set_slide_target` 0x065049), and the glove is kept inside x 0x0C–0x134,
  y 0x0C–0xE4 (`parkinglot_move_glove` 0x06426D).

## Graphics

*(observed)* Photo-style top-down cars with shading; asphalt tiles and hazard-striped bays;
yellow digits with a dark outline for the HUD.

## Sound

*(observed with `MYAC_SPU_TRACE=1`, 2 400 frames)* 55–80 sample starts per 300 frames, 15
distinct waves; none while the pause box was up.

## Unused content

None found by the dead-code/table scan ([tools/find_unused.py](../../tools/find_unused.py), 2026-12-08).

## Notes for ports

- 1-frame wait *(code)*.

### Code map

*(code, bank 2)*

| Routine or RAM | Address | Role |
|---|---|---|
| `parkinglot_main` | 0x065400 | per-frame handler |
| `parkinglot_shuffle_puzzles` | 0x06538F | puzzle order 0x1630[0..19] |
| `parkinglot_level_reset` | 0x064B0B | cursor, move limit, vehicles of the level |
| `parkinglot_input_glove` / `parkinglot_input_move_vehicle` | 0x064FAF / 0x0650E6 | glove mode / held-car mode |
| `parkinglot_glove_stop` | 0x0640CC | in glove mode the D-pad sets the glove's velocity to ±2; this zeroes it when no direction is held (seventh pass) |
| `parkinglot_update_vehicles` | 0x064634 | sliding, exit test, level clear |
| `parkinglot_message_state` | 0x077390 | state 2 messages |
| [0x1600] / [0x1601] | RAM | state / message sub-state |
| [0x1610] | RAM | level, 0-based (8 levels) |
| [0x1613] / [0x1614] | RAM | score / level bonus |
| [0x161A] / [0x161B] | RAM | move limit / moves used |
| [0x161D] | RAM | 1 while a car is held |
| 0x1804 | RAM | 16 vehicles, 0x1A words each |
| `parkinglot_vehicle_can_move` / `parkinglot_set_slide_target` / `parkinglot_move_glove` | 0x064336 / 0x065049 / 0x06426D | walls and exit gap / one 32-px cell per step / glove limits |

## Open questions

- What [0x1612] counts (the second game-over test).

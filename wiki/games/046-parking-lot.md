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
- HUD: a number at top left (**0**; probably the score *(inferred)*) and **00 / 50** at top right
  (moves used out of 50 *(inferred)*).
- A white glove moves one cell per D-pad press. A on an empty cell does nothing. A on a car hid
  the glove (the car is taken *(inferred)*); a second A, after a Right press, brought the glove
  back and the counter went **00 → 01**. Where exactly the car went was not made out in the
  frames.

## Controls

| Button | Action |
|--------|--------|
| D-pad | move the glove one cell *(observed)*; slide a held car *(inferred)* |
| A | take a car / let it go *(observed: glove hides and returns, move counter +1)* |
| B | no effect seen *(observed)* |
| Back | the shared "paused" box *(observed)* |

## Screens and modes

LEVEL nn → play *(observed)*. Freeing the red car, running out of the 50 moves and later levels
were not reached.

## Graphics

*(observed)* Photo-style top-down cars with shading; asphalt tiles and hazard-striped bays;
yellow digits with a dark outline for the HUD.

## Sound

*(observed with `MYAC_SPU_TRACE=1`, 2 400 frames)* 55–80 sample starts per 300 frames, 15
distinct waves; none while the pause box was up.

## Unused content

None found; not searched.

## Notes for ports

- 1-frame wait *(code)*.

## Open questions

- Exact meaning of the two HUD numbers; what happens at 50 moves; how a car is slid (D-pad while
  held, presumably).

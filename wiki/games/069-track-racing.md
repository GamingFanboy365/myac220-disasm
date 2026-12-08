# Track Racing

Markers used below: *(observed)* = seen in `myac220emu` with the user's own dump; *(code)* = read
from the disassembly, with CPU addresses in the bank named; *(inferred)* = a conclusion not
checked directly.

## Overview

| | |
|---|---|
| Catalog number | 69 |
| Program ID | 0x12 |
| Flash bank | 1 |
| Menu path | Mini Game → SPORT, entry 4 of 19 ([docs/game-list.md](../../docs/game-list.md)) |
| Settings screen | none |
| Start the game directly | `myac220emu ROM -c 69` |

A top-down race on a winding circuit by the sea, four cars over three laps, with a car selection
screen first *(observed)*.

Program 0x12 is shared with 14 other games: [Robot War](056-robot-war.md), 30 Degree, [Cups Changing](058-cups-changing.md), Paopao, [West Cowboy](061-west-cowboy.md), Big Shot Checker, Happy Night, Bumper Balls, Sea Fight, [Highway Racing](068-highway-racing.md), Pocket Change, [Polar Slot Machine](081-polar-slot-machine.md), Brain Challenge, [Mini Soccer](083-mini-soccer.md). Games in one program share
its code and library routines *(code: one `main` dispatches all of them)*.

Code entry points *(code, bank 1)*:

- `main` case 69 at 0x0C3BCF calls **`trackracing_main` (0x040000)**, then `menu_draw_battery`, sets
  0x1FEE (commit flags, [docs/memory-map.md](../../docs/memory-map.md)) and calls `wait_frames` (0x0CB886) with argument 2: game logic runs every second frame (30 times a second).
- The twin case 169 at 0x0C3BDD runs no game; it reads the return catalog from [0x215B] and calls
  `exit_to_catalog` ([docs/menu.md](../../docs/menu.md)).

## Gameplay

*(observed)*

- **CHOOSE A CAR**: one car at a time with its name, green and blue bars for **SPEED** and
  **CONTROL**, and arrows to change it. Right cycles through **BLAST WAVE** (red, number 21),
  **FLAMESTRIKE** (white), **BOREAS** (teal) and **FIREBALL** (red), then back to BLAST WAVE. A
  chooses.
- "LEVEL 01", a count **3, 2, 1**, "GO!". HUD: **RANK 1/4** at the bottom left and **LAP 1/3** at
  the bottom right.
- The track is dark asphalt with blue and white light dots along the middle, a starting area of
  pale hexagonal tiles, and water with boats, rocks, palm islands and a red-roofed building
  around it. Shield and star icons lie on the track as pick-ups *(inferred)*.
- With A held from GO the player's car drove off, but it ran into the outside of the first bend
  and stayed against the wall; the rank fell to 4/4.

the [Denver GMP-270C games overview](https://cdn-reichelt.de/documents/datenblatt/E910/DENVER_GMP-270_GAMES.pdf) (a PDF on cdn-reichelt.de for another handheld that carries the same game titles) gives the D-pad to move and A to accelerate, and describes a three-lap race in which the
first places matter.

## Controls

| Button | Action |
|--------|--------|
| Left / Right (car select) | change car *(observed)* |
| B (car select) | leave to the menu *(code, `trackracing_select_car_input` 0x040A41)* |
| A | choose car *(observed)*; accelerate in the race *(inferred: the car moved while A was held)* |
| D-pad (race) | steer *(from the Denver overview; Up and Left holds did not free the car from the wall)* |
| Back | the shared "paused" box *(observed)* |

## Screens and modes

CHOOSE A CAR → LEVEL 01 → count → race *(observed)*. The end of a race was not reached in play.
In code a won race leads to the next LEVEL, and after the **fourth race** two final banners show
before the menu; a lost race shows a banner and then GAME OVER and the menu (no retry)
*(code, bank 1)*. The rule that decides won or lost (probably the finishing rank *(inferred)*) was
not traced.

## Graphics

*(observed)* A bright blue sea with patterned tiles, grey asphalt, small top-down car sprites; a
purple car-select screen with a chequered frame and flame-lettered title.

## Sound

*(observed with `MYAC_SPU_TRACE=1`)* 132–196 sample starts per 300 frames throughout. Most
started waves: 0x1BC7CB, 0x1E0DB5, 0x1BBE71.

## Unused content

None found. All four cars were selectable; whether their SPEED and CONTROL bars differ was not
measured.

## Notes for ports

- Logic every second frame (wait argument 2).
- The handler is at 0x040000, the start of a 64K-word segment.

### Code map

*(code, bank 1)*

| Routine or RAM | Address | Role |
|---|---|---|
| `trackracing_main` / `trackracing_init` | 0x040000 / 0x040086 | per-frame handler / set-up on entry (state 6) |
| `trackracing_select_car` / `_input` / `_draw` | 0x0409E3 / 0x040A41 / 0x040B3F | state 6: CHOOSE A CAR |
| `trackracing_setup_race` | 0x0400F8 | state 0: track and racers for the race |
| `trackracing_race_intro` | 0x04094F | state 1: LEVEL nn banner |
| `trackracing_start_count` | 0x0406D7 | state 7: 3, 2, 1, GO |
| `trackracing_play` | 0x040FE1 | state 2: one race frame |
| `trackracing_race_won` / `trackracing_all_clear_exit` | 0x040652 / 0x0407E6 | state 3: next race / state 4 after race 4 |
| `trackracing_race_lost` / `trackracing_game_over_exit` | 0x0408E6 / 0x040876 | states 8 and 5: lost → menu |
| [0x1601] / [0x1600] | RAM | screen state / frames in the state |
| [0x1602] | RAM | race (LEVEL), 4 races |
| [0x1650] | RAM | chosen car 0–3 |

## Open questions

- How does steering work (relative to the car or absolute directions)?
- What do the shield and star pick-ups do?

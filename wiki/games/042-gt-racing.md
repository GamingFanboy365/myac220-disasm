# GT Racing

Markers used below: *(observed)* = seen in `myac220emu` with the user's own dump; *(code)* = read
from the disassembly, with CPU addresses in the bank named; *(inferred)* = a conclusion not
checked directly.

## Overview

| | |
|---|---|
| Catalog number | 42 |
| Program ID | 0x11 |
| Flash bank | 1 |
| Menu path | Mini Game → SPORT, entry 2 of 19 ([docs/game-list.md](../../docs/game-list.md)) |
| Settings screen | none |
| Start the game directly | `myac220emu ROM -c 42` |

A circuit race seen from the driver's seat of a sports car, against nine computer cars over three
laps *(observed)*.

Program 0x11 is shared with 10 other games: [Rally](041-rally.md), Pair Match, [Jumping Mary](044-jumping-mary.md), Brick Blaster, [Gather Eggs](052-gather-eggs.md), Herculean Guy, [Elvish Boy](250-elvish-boy.md), [Forest Adventure](251-forest-adventure.md), [Japanese Sumo](260-japanese-sumo.md), Paper Planes. Games in one program share
its code and library routines *(code: one `main` dispatches all of them)*.

Code entry points *(code, bank 1)*:

- `main` case 42 at 0x0C3A48 calls **`gtracing_main` (0x0CBCD0)**, then `menu_draw_battery`, sets
  0x1FED and 0x1FEE and 0x1FEF (commit flags, [docs/memory-map.md](../../docs/memory-map.md)) and calls `wait_frames` (0x0CB886) with argument 1: game logic runs every frame.
- The twin case 142 at 0x0C3A5C runs no game; it reads the return catalog from [0x215B] and calls
  `exit_to_catalog` ([docs/menu.md](../../docs/menu.md)).

## Gameplay

*(observed)*

- "STAGE 1", then a start light with three red lamps that turn green.
- HUD: **LAPTIME** and **TOTAL TIME** at the top left, **POS. 10 TH / 10** at the top right,
  **LAP 1 / 3** on the dashboard, a digital speed readout in **km/h** in the centre console and a
  small track map at the bottom right with the car's position marked.
- The view shows the steering wheel and gloved hands; the wheel turns with the steering. Rival
  cars, palm trees, a grandstand and a city skyline appear on the track.
- Holding A from the green light: about 46 km/h at frame 520, 210 km/h by frame 880, after
  which the player overtook cars.
- The lap and total times run at about real time (35.99 s at frame 2600, counted from frame
  about 400).
- A full lap was not completed in 2 700 frames without acceleration.

the [Denver GMP-270C games overview](https://cdn-reichelt.de/documents/datenblatt/E910/DENVER_GMP-270_GAMES.pdf) (a PDF on cdn-reichelt.de for another handheld that carries the same game titles) also lists GT Racing, but its control text there (moving fingers, confirm) does not
fit a racing game, so it was not used here.

## Controls

| Button | Action |
|--------|--------|
| A | accelerate *(observed)* |
| Left / Right | steer *(observed: the wheel turned and the car drifted during a Right hold)* |
| B | not determined (probably brake, as in Rally; not tested) |
| Back | the shared "paused" box *(observed)* |

## Screens and modes

STAGE 1 → start lights → race *(observed)*.

## Graphics

*(observed)* A cockpit view with a detailed dashboard and wheel sprite; grey asphalt with
white-and-orange kerbs, yellow sand verges, buildings and trees on the horizon.

## Sound

*(observed with `MYAC_SPU_TRACE=1`, `-c 42 -f 2700`)* 107–146 sample starts per 300 frames over
the whole run (112, 114, 133, 129, 107, 146, 116, 111, 124). An earlier emulator build lost the
music when a song looped, at about frame 1800 here; that is fixed
([docs/spu.md](../../docs/spu.md) §7). Most started waves: 0x1B5EDD, 0x1E0DB5, 0x1E0A4F.

## Unused content

None found; not searched.

## Notes for ports

- Logic every frame (wait argument 1); the `main` case also sets the palette commit flag.
- Twin case 142 behaves like Rally's 141: if the previous catalog was 42 it exits onward,
  otherwise it stops the music and starts GT Racing *(code, 0x0C3A5C, bank 1)*.

## Open questions

- What happens after lap 3 and how many stages are there?

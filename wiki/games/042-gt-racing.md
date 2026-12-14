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
- *(code, bank 1, eighth pass)* Before a bend a warning sign shows at (0xB2, 0x9F): its kind
  [0x1721] (1–4 one way, 5–8 the other) picks the picture, and it blinks every 16 ticks for four
  phases (`gtracing_draw_curve_warning` 0x0ABBDA). *(Observed: with A held from frame 400, [0x1721]
  was set to 1 at frames 801 and 1753, written at 0x0C5414; the naming pass also saw kinds 2 and
  5.)* After each of the first two laps a lap sign with the laps done blinks at (0x10A, 0xAF) for
  0xA0 ticks; nothing is shown after the third (`gtracing_draw_lap_sign` 0x0ABE10).

the [Denver GMP-270C games overview](https://cdn-reichelt.de/documents/datenblatt/E910/DENVER_GMP-270_GAMES.pdf) (a PDF on cdn-reichelt.de for another handheld that carries the same game titles) also lists GT Racing, but its control text there (moving fingers, confirm) does not
fit a racing game, so it was not used here.

## Controls

| Button | Action |
|--------|--------|
| A | accelerate *(observed)* |
| Left / Right | steer *(observed: the wheel turned and the car drifted during a Right hold)* |
| B | brake, as in Rally *(code, `gtracing_player_input` 0x06EB3B; not tested in the emulator)* |
| Back | the shared "paused" box *(observed)* |

## Screens and modes

STAGE 1 → start lights → race *(observed)*.

In code *(bank 1)*: when the lap counter passes 3, `gtracing_check_finish` (0x06FD59) marks the
race **won only if the player is 1st**, else lost. After a 300-frame wait the result banner shows:
a lost race ends the game (180 frames, then back to the menu, no retry); a won race leads to the
next stage, and after the **4th stage** a final banner shows for 400 frames before the menu
(`gtracing_race_result` 0x0C36A2).

### Driving, crashes and wrecks

*(code, bank 1)* The car physics are Rally's code again (see [Rally](041-rally.md#driving-and-the-computer-cars)),
with 10 cars and the record pointer [0x1875].

- A accelerates with the same speed bands, B brakes, Left/Right steer (−100..100); A pressed at a
  standstill plays sfx 3 (`gtracing_player_input` 0x06EB3B, `gtracing_player_accelerate`
  0x06EA3C). Holding Left/Right in a bend limits the speed, and bends push the car outwards.
- At the track edge (|x| > 0x1FD) the car rumbles (sfx 9); against an object or wall it crashes
  (sfx 8, crash flag [0x16EE]) and recovers as in Rally (`gtracing_player_hit_side` 0x06EFEB,
  `gtracing_player_crash_recover` 0x06FB20).
- Computer cars use Rally's driver types (catch-up type 0 and fixed-speed types), move aside for
  the player just behind them, and take a lane by the bend (`gtracing_car_set_target_speed`
  0x06F307, `gtracing_car_dodge_player` 0x06F35B, `gtracing_car_steer` 0x06F4D1).
- **Wrecks** (Rally has none): when a computer car's word +0x0A passes 2 and it is not yet
  wrecked, it enters wreck state 1, slides off sideways and slows by 2 a frame; at speed 0 it
  waits 200 frames (state 2), then wreck state 3 (`gtracing_car_check_wreck` 0x06FBCF,
  `gtracing_car_wreck_slide` 0x06FBFC, `gtracing_car_wreck_wait` 0x06FC67). What raises +0x0A and
  what state 3 does were not followed.
- The same word +0x0A also sets the target speed of driver types 2 and 3: type 2 aims at 0x190,
  0x12C or 0xC8 and type 3 at 0x1A4, 0x118 or 0xC8 for +0x0A = 0, 1 or more
  (`gtracing_car_speed_type2` 0x06E99C, `gtracing_car_speed_type3` 0x06E9D3) *(code)*. So these
  cars slow down as +0x0A rises; what raises it is still not known.
- GT Racing runs a copy of the Rally engine with its own RAM layout (car pointer [0x1875], place
  [0x16F1]); the fifth naming pass mapped its routines to the Rally names by code shape. One
  difference: the player-car entry of the draw list (`gtracing_draw_player_car` 0x0AB18C) calls an
  empty routine (`gtracing_player_car_stub` 0x0AB185, a lone RETF) where Rally's draws the car
  *(code)*; the player's car is the cockpit view instead *(inferred from the screen)*.

## Graphics

*(observed)* A cockpit view with a detailed dashboard and wheel sprite; grey asphalt with
white-and-orange kerbs, yellow sand verges, buildings and trees on the horizon.

## Sound

*(observed with `MYAC_SPU_TRACE=1`, `-c 42 -f 2700`)* 107–146 sample starts per 300 frames over
the whole run (112, 114, 133, 129, 107, 146, 116, 111, 124). An earlier emulator build lost the
music when a song looped, at about frame 1800 here; that is fixed
([docs/spu.md](../../docs/spu.md) §7). Most started waves: 0x1B5EDD, 0x1E0DB5, 0x1E0A4F.

## Unused content

None found by the dead-code/table scan ([tools/find_unused.py](../../tools/find_unused.py), 2026-12-08).

## Notes for ports

- Logic every frame (wait argument 1); the `main` case also sets the palette commit flag.
- Twin case 142 behaves like Rally's 141: if the previous catalog was 42 it exits onward,
  otherwise it stops the music and starts GT Racing *(code, 0x0C3A5C, bank 1)*.

### Code map

*(code, bank 1)*

| Routine or RAM | Address | Role |
|---|---|---|
| `gtracing_main` / `gtracing_init` | 0x0CBCD0 / 0x0CBC68 | per-frame handler / set-up on entry |
| `gtracing_update` | 0x0C382F | run-state switch (table 0x91F9) |
| `gtracing_race_load` / `gtracing_race_setup` | 0x0C32B5 / 0x0C32CC | states 5 and 10 |
| `gtracing_start_lights` | 0x0C3499 | state 15: STAGE card and start lights |
| `gtracing_race_frame` | 0x0C367D | state 20: one race frame |
| `gtracing_check_finish` / `gtracing_finish_wait` | 0x06FD59 / 0x06FD93 | after lap 3: won only in 1st place |
| `gtracing_race_result` | 0x0C36A2 | state 25: lost → menu; won → next stage or final |
| [0x1725] / [0x1726] | RAM | mode / run state 0–30 |
| [0x16E0] | RAM | stage, 0-based (4 stages) |
| [0x160A] | RAM | lap counter |
| [0x16F1] | RAM | player's place, 0-based |
| [0x1856] | RAM | race result: 1 won, 2 lost |
| `gtracing_update_cars` | 0x06FDC6 | player, opponents, position |
| `gtracing_update_player` | 0x06FCDC | input, collisions, off-road, drift, side hits, steering |
| `gtracing_car_check_wreck` / `_wreck_slide` / `_wreck_wait` | 0x06FBCF / 0x06FBFC / 0x06FC67 | computer-car wrecks |
| `gtracing_count_car_ahead` | 0x06F88D | counts the cars ahead into the place |
| `gtracing_car_speed_type2` / `_type3` | 0x06E99C / 0x06E9D3 | target speed by car word +0x0A |
| `gtracing_draw_player_car` / `gtracing_player_car_stub` | 0x0AB18C / 0x0AB185 | player entry of the draw list / empty routine |
| `gtracing_draw_curve_warning` | 0x0ABBDA | bend warning sign, kind [0x1721] |
| `gtracing_draw_lap_sign` | 0x0ABE10 | laps-done sign after laps 1 and 2 |
| `gtracing_draw_left_limit_marks` | 0x0ABA37 | two marks at the bottom while the car is left of centre (same code as Rally's) |
| `gtracing_course_setup` / `gtracing_race_screen_setup` | 0x0C9ED8 / 0x0CA092 | course constants, tables, layers and road map / course set-up and HUD |

## Open questions

- What raises a computer car's word +0x0A, which slows driver types 2 and 3 and at more than 2
  wrecks the car. (Answered: B is the brake *(code)*.)

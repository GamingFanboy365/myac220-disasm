# Rally

Markers used below: *(observed)* = seen in `myac220emu` with the user's own dump; *(code)* = read
from the disassembly, with CPU addresses in the bank named; *(inferred)* = a conclusion not
checked directly.

## Overview

| | |
|---|---|
| Catalog number | 41 |
| Program ID | 0x11 |
| Flash bank | 1 |
| Menu path | Mini Game → SPORT, entry 1 of 19 ([docs/game-list.md](../../docs/game-list.md)) |
| Settings screen | none |
| Start the game directly | `myac220emu ROM -c 41` |

A pseudo-3D rally race seen from behind a green off-road car on a dirt road through farmland,
against seven computer cars *(observed)*.

Program 0x11 is shared with 10 other games: [GT Racing](042-gt-racing.md), Pair Match, [Jumping Mary](044-jumping-mary.md), Brick Blaster, [Gather Eggs](052-gather-eggs.md), Herculean Guy, [Elvish Boy](250-elvish-boy.md), [Forest Adventure](251-forest-adventure.md), [Japanese Sumo](260-japanese-sumo.md), Paper Planes. Games in one program share
its code and library routines *(code: one `main` dispatches all of them)*.

Code entry points *(code, bank 1)*:

- `main` case 41 at 0x0C3A0E calls **`rally_main` (0x0CBDA8)**, then `menu_draw_battery`, sets
  0x1FED and 0x1FEE and 0x1FEF (commit flags, [docs/memory-map.md](../../docs/memory-map.md)) and calls `wait_frames` (0x0CB886) with argument 1: game logic runs every frame.
- The twin case 141 at 0x0C3A22 runs no game; it reads the return catalog from [0x215B] and calls
  `exit_to_catalog` ([docs/menu.md](../../docs/menu.md)).

## Gameplay

*(observed)*

- "ROUND 1", "Leg 1", then a count **3, 2, 1** over the grid (the player's car starts last).
- HUD: **BEST TIME** (preset **01'16"80**) and **LEG TIME** at the top left, **POS. 8 TH / 8**
  at the top right with a small course map below it, and at the bottom left a rev counter with a
  gear number and a **km/h** readout.
- Holding A from the start: 008 km/h at frame 400, 110 at 560, 240 at 800, up to about 293 km/h;
  the gear number went 0 → 8. Road signs (bend arrows, animal crossing) stand at the roadside.
- The LEG TIME runs at about real time (00'00"32 at frame 400, 00'37" at frame 2700).
- In 2 700 frames without much acceleration the car stayed 8th; the end of a leg was not
  reached.

the [Denver GMP-270C games overview](https://cdn-reichelt.de/documents/datenblatt/E910/DENVER_GMP-270_GAMES.pdf) (a PDF on cdn-reichelt.de for another handheld that carries the same game titles) gives Left/Right to steer, A as the throttle and B as the brake, and describes a long
endurance race.

## Controls

| Button | Action |
|--------|--------|
| A | accelerate *(observed)* |
| Left / Right | steer *(observed: the car turned and slid during a Right hold)* |
| B | brake *(observed: speed fell from 293 to 166 km/h during a B hold at frames 1100–1160)* |
| Up | no visible effect *(observed)* |
| Back | the shared "paused" box *(observed)* |

## Screens and modes

ROUND 1 / Leg 1 → count → race *(observed)*. The leg result and later rounds were not reached
in play.

In code *(bank 1)* there are **15 legs** ([0x16E0] 0–14, `rally_leg_params` 0x0C3E43). Each leg
sets the number of cars (8, 8, 8, 6, 6, 6, 5 …) and a required finishing place: 5th, 4th, 3rd,
4th, 3rd, 2nd, 3rd, 2nd, 1st, 3rd, 2nd, then 1st for the last four legs. When the leg is over,
`rally_check_finish` (0x0A433D) marks it lost if the player's place is worse than required, else
won; 300 frames later the result picture follows (sfx 0x0A won, 0x0B lost). A or B continues: a
lost leg is raced again, a won leg leads to the next one, and after leg 15 the game leaves to the
menu (`rally_leg_result` 0x0C0D22). There is no game over: a lost leg only repeats.

### Driving and the computer cars

*(code, bank 1)*

- **Player:** A raises the speed by 1 or 2 a frame, more slowly at higher speed (speed bands
  0x1F, 0x7F, 0xC3, 0xE3, 0xFF: the gears) (`rally_player_accelerate` 0x0A3258); A pressed at a
  standstill plays sfx 3. B takes 4 off the speed each frame, with a tyre sound (sfx 7) at most every
  16 frames. Left/Right build the steering value (−100..100) and the sideways speed
  (`rally_player_input` 0x0A3357). Holding Left/Right against a bend lowers the speed towards a
  limit set by the bend (`rally_player_corner_speed_limit` 0x0A2FBD), and above a low speed a
  bend pushes the car towards its outside (`rally_player_curve_drift` 0x0A38C8, *inferred*: drift).
- **Off the road** (lateral x beyond ±0xAC) the car rumbles (sfx 9) and slows by 2–5 a frame
  (`rally_player_offroad_slowdown` 0x0A379E). Further out (|x| > 0xDD), level with a roadside
  object, it crashes: sfx 8, speed 0; after 0x95 frames it slides back to the middle of the road
  (`rally_player_hit_roadside` 0x0A381E, `rally_player_crash_recover` 0x0A41CE).
- **Contact** with another car (sfx 8): side contact pushes the two steering values apart, rear
  contact moves 0x20 of speed from the faster car to the slower one (`rally_cars_bump` 0x0A43CF).
- **Computer cars** have a driver type (+0x0D) that sets their target speed
  (`rally_car_set_target_speed` 0x0A3B4C): type 0 varies around a base speed and speeds up by 0x80
  while far behind or far ahead of the player (catch-up); type 1 varies a little around it; types
  2, 3 and 4 hold 0x170, 0x15E + 4 × leg (0x172 after leg 10) and 0x164; types 6–9 drive slower
  by 4 × type. A car just behind the player moves aside (`rally_car_dodge_player` 0x0A3BF8).
- **Blocking on every third leg:** on legs 3, 6, 9, 12 and 15 ((leg + 1) mod 3 = 0), a computer
  car that is 0x100–0x27F ahead of the player steers towards the player's line; on the other legs
  the cars choose a lane by the bend (`rally_car_steer` 0x0A3D56). That this is meant to block the
  player is *inferred*.
- Rally has no wrecks (unlike [GT Racing](042-gt-racing.md)).

### Times

*(code, bank 1)*

- LEG TIME counts centiseconds, seconds and minutes while the leg is undecided
  (`rally_update_leg_time` 0x090D2F).
- **BEST TIME** is per leg (15 values at 0x1896 + leg, in centiseconds). `rally_init_best_times`
  (0x0C4266) presets them every time Rally starts, leg 1 to 0x1E00 = 7 680 cs = 01'16"80 (the
  value seen on screen), leg 2 to 0x1AAA, leg 3 to 0x1DAD, and so on. They live in RAM only, so a
  better time lasts until the game is left; the device saves no game data.
- At the finish a leg time below the best replaces it, and the leg-time digits blink for 0x8E
  frames (`rally_update_best_time` 0x0A9574, `rally_new_best_blink` 0x091B95).

## Graphics

*(observed)* A brown dirt road in perspective with darker bands, green striped fields, trees and
farm buildings on the horizon, a bright sky; roadside signs scale as they approach.

## Sound

*(observed with `MYAC_SPU_TRACE=1`)* 172–204 sample starts per 300 frames throughout (engine and
music). Wave 0x1B3235 started most often (504 times in 2 700 frames).

## Unused content

None found by the dead-code/table scan ([tools/find_unused.py](../../tools/find_unused.py), 2026-12-08).

## Notes for ports

- Logic every frame (wait argument 1); the `main` case also sets the palette commit flag.
- Twin case 141 differs from the usual twins: if the previous catalog was 41 it exits onward,
  otherwise it stops the music and starts Rally *(code, 0x0C3A22, bank 1)*. Its purpose was not
  determined ([docs/menu.md](../../docs/menu.md)).

### Code map

*(code, bank 1)*

| Routine or RAM | Address | Role |
|---|---|---|
| `rally_main` / `rally_init` | 0x0CBDA8 / 0x0CBD40 | per-frame handler / set-up on entry |
| `rally_update` | 0x0C0DEA | run-state switch (table 0x91BD) |
| `rally_leg_load` / `rally_leg_setup` | 0x0C07D5 / 0x0C07F3 | states 5 and 10: load and place the cars |
| `rally_leg_params` | 0x0C3E43 | per-leg car count and required place (15 legs) |
| `rally_countdown` | 0x0C0A79 | state 15: the 3-2-1 count |
| `rally_race_frame` / `rally_update_cars` | 0x0C0CF2 / 0x0A43B9 | state 20: one race frame |
| `rally_check_finish` / `rally_finish_wait` | 0x0A433D / 0x0A438E | leg won/lost, 300-frame wait |
| `rally_leg_result` | 0x0C0D22 | state 25: result picture; retry or next leg |
| [0x171F] / [0x1720] | RAM | mode (0 start, 5 run) / run state 0–25 |
| [0x16E0] | RAM | leg, 0-based (0–14) |
| [0x16E8] / [0x16E9] | RAM | cars in the leg / required place (0-based) |
| [0x16F3] | RAM | player's place, 0-based |
| [0x184F] | RAM | leg result: 1 won, 2 lost |
| [0x18A5] | RAM | lost legs in a row (max 10) |
| `rally_update_player` | 0x0A42B5 | input, collisions, off-road, drift, steering, advance; crash recovery |
| `rally_player_input` / `rally_player_accelerate` | 0x0A3357 / 0x0A3258 | A, B, Left/Right; speed gain by band |
| `rally_car_set_target_speed` | 0x0A3B4C | computer cars' speed by driver type |
| `rally_car_steer` | 0x0A3D56 | lane choice; blocking on every third leg |
| `rally_init_best_times` | 0x0C4266 | preset best times of the 15 legs (RAM only) |
| `rally_update_best_time` | 0x0A9574 | new best time at the finish |
| `rally_draw_position` / `rally_draw_course_map` | 0x09046F / 0x091303 | POS. n TH / cars; course map dots |
| `rally_race_screen_setup` | 0x0C423E | leg parameters, HUD, position, rev counter at 0 |
| `rally_reset_dividers` | 0x0A9350 | clears the frame dividers [0x1722]–[0x1727] |
| `rally_roadside_refill` | 0x0C8FE4 | drops passed roadside objects, spawns new ones (ring of 8) |
| `rally_draw_cars_from` / `rally_draw_roadside_from` | 0x09118A / 0x0911B9 | draw the sorted cars / the roadside ring 0x16C8 back to front |
| `rally_draw_left_limit_marks` | 0x09120F | two sprites (set 0x88) on the bottom line while the car's lateral x [0x1601] is below 0, placed from the left clamp −0xFC; what they show is not known (perhaps the road edge, *inferred*) |
| `rally_row_to_screen_y` | 0x0A902E | screen y = 0xF0 − row, at least 0x66 |
| 0x1600 + 0x14 × car | RAM | car records (car 0 = player): +1 lateral x, +9 speed, +0x0D driver type, +0x12 distance |
| 0x1896 + leg | RAM | best time of the leg (centiseconds) |

## Open questions

- What the "ROUND" banner counts was not traced. (Answered: BEST TIME is not saved; it is preset
  on every start *(code)*.)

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

## Open questions

- Is BEST TIME saved? (Legs and leg results are settled above *(code)*; what the "ROUND" banner
  counts was not traced.)

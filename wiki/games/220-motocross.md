# Motocross

Markers used below: *(observed)* = seen in `myac220emu` with the user's own dump; *(code)* = read
from the disassembly, with CPU addresses in the bank named; *(inferred)* = a conclusion not
checked directly.

## Overview

| | |
|---|---|
| Catalog number | 220 |
| Program ID | 0x41 |
| Flash bank | 4 |
| Menu path | Mini Game → SPORT, entry 10 of 19 ([docs/game-list.md](../../docs/game-list.md)) |
| Settings screen | none |
| Start the game directly | `myac220emu ROM -c 220` |

A side-view dirt-bike ride across a desert towards a goal, against the clock, with jumps over
rocks and sand ramps *(observed)*.

Program 0x41 is shared with 16 other games: Cake Party, Cartoon Puzzle, [Good Fisherman](218-good-fisherman.md), Jumping Eggs, [Open Gold Box](221-open-gold-box.md), [Seize Jewelry](222-seize-jewelry.md), Super Brick, X Training, Super Porter, [Gas Station](226-gas-station.md), Super Pizza, [Dodgeball](228-dodgeball.md), [Greedy Girl](229-greedy-girl.md), Panda Labyrinth, [Beach Volleyball](231-beach-volleyball.md), [Cake Store](232-cake-store.md). Games in one program share
its code and library routines *(code: one `main` dispatches all of them)*.

Code entry points *(code, bank 4)*:

- `main` case 220 at 0x08E3B2 calls **`motocross_main` (0x092473)**, then `menu_draw_battery`, sets
  0x1FED and 0x1FEE (commit flags, [docs/memory-map.md](../../docs/memory-map.md)) and calls `wait_frames` (0x03FFB8) with argument 1: game logic runs every frame.
- The twin case 320 at 0x08E3C3 runs no game; it reads the return catalog from [0x215B] and calls
  `exit_to_catalog` ([docs/menu.md](../../docs/menu.md)).

## Gameplay

*(observed)*

- A count **3, 2, 1**. HUD: **LEVEL 1** at the top left, a clock with a stopwatch icon at the top
  right starting at **00:50:00** and counting down, and along the bottom a progress line from a
  small bike icon to **GOAL**.
- The rider moves right over sand with cacti, rocks, grass tufts, ramps and bumps. Red "Fuel" cans
  float in the air as pick-ups.
- The bike was seen jumping off ramps and riding on its back wheel. At frame 2500 a spark burst
  near the bike (a pick-up or a crash, not determined).
- The clock showed 00:12:24 at frame 2600, about 38 s after 2 500 frames; that is a little slower
  than real time (about 66 frames per displayed second) *(observed)*. The goal was not reached
  and the time-out was not seen.
- *(code, bank 4)* The clock is **minutes : seconds : frames** (60 frames a second) and counts
  down one frame per frame (`motocross_update_clock` 0x08327B), so it runs at real time; a
  **fuel can adds 5 seconds** (`motocross_fuel_can` 0x083869), which may account for the slower
  rate measured above *(inferred)*. The fuel can starts at x 0x320, y 0x46
  (`motocross_init_fuel_can` 0x06FF83, eleventh pass). At 0:00:00 before the goal the game shows time over and
  returns to the menu; reaching the finish flag clears the course. There are **3 courses**, then
  an all-clear sign.
- *(code, bank 4, ninth pass)* **Course 1 is short.** When the course [0x1603] is 1 the clock
  starts at 0:50 and the course length is 0x3D40; any other course gets 1:30 and 0x7BC0
  (`motocross_reset_race` 0x087F4F). The observed 00:50:00 on the first course matches, and
  `MYAC_WATCH=1603` shows 1 at the start *(observed)*.
- *(code, ninth pass)* **Ramps and crashes.** When the bike meets an obstacle, kind 4 (on course
  1) or kind 8 (on the others) is a ramp that launches a jump (sfx 0x1A); any other kind starts a
  crash (rider action 6, sfx 0x1A) (`motocross_check_obstacle` 0x088335).

the [Denver GMP-270C games overview](https://cdn-reichelt.de/documents/datenblatt/E910/DENVER_GMP-270_GAMES.pdf) (a PDF on cdn-reichelt.de for another handheld that carries the same game titles) gives Left to slow down, Right to accelerate, A to jump, B + Up for one stunt and
B + Down for another.

## Controls

| Button | Action |
|--------|--------|
| Right | move the bike forward on the screen and lean it *(code, `motocross_control` 0x090748; observed: the bike moved on during Right holds)* |
| Left | move the bike back and lean it *(code)* |
| A | jump *(code)* |
| B + Up, B + Down | stunts, in a jump *(code)* |
| Back | the shared "paused" box *(observed)* |

## Screens and modes

Count → ride *(observed)*. In code: READY/GO count → race → course clear (3 courses) → all clear,
or time over → menu *(code)*.

## Graphics

*(observed)* A bright desert with sand dunes, red rocks, saguaro cacti and clouds in layers that
scroll at different speeds; a detailed rider-and-bike sprite with several poses.

## Sound

*(observed with `MYAC_SPU_TRACE=1`)* 159–200 sample starts per 300 frames to frame 2100, then 127
and 5. Most started waves: 0x1911ED, 0x16ABD7, 0x16AFC7.

## Unused content

None found by the dead-code/table scan ([tools/find_unused.py](../../tools/find_unused.py), 2026-12-08).

## Notes for ports

- Logic every frame (wait argument 1); the `main` case sets all three commit flags.

### Code map

*(code, bank 4)*

| Routine or RAM | Address | Role |
|---|---|---|
| `motocross_main` / `motocross_init` | 0x092473 / 0x0924A1 | per-frame handler / set-up on entry (music 5) |
| `motocross_states` | 0x092514 | state switch on [0x1600] |
| `motocross_setup` / `motocross_start_count` | 0x06F8CA / 0x082FE3 | states 0 and 1 |
| `motocross_read_keys` / `motocross_control` | 0x090633 / 0x090748 | Left/Right, A jump, B + Up/Down stunt |
| `motocross_scroll` | 0x087D9F | scrolling by the speed |
| `motocross_update_clock` | 0x08327B | clock − 1 frame per frame; 0 before the goal → time over |
| `motocross_reset_race` / `motocross_check_obstacle` | 0x087F4F / 0x088335 | clock and length per course (0:50 / 1:30) / ramp jump or crash |
| `motocross_fuel_can` / `motocross_init_fuel_can` | 0x083869 / 0x06FF83 | +5 seconds / start position x 0x320, y 0x46 |
| `motocross_check_finish` / `motocross_draw_progress` | 0x083947 / 0x0833C0 | finish flag; progress bar |
| `motocross_state_time_over` / `_course_clear` / `_all_clear` | 0x0830BA / 0x083165 / 0x0831E8 | states 3, 4, 5 |
| [0x1603] | RAM | course 1–3 (1 at the start, *observed*) |
| [0x164B]:[0x164C]:[0x164D] | RAM | clock min : s : frames |
| [0x164F] / [0x164E] | RAM | progress / course length |
| [0x163F] / [0x1647] | RAM | rider action (6 crash) / scroll speed |

## Open questions

- None left: fuel cans give 5 seconds, the clock's third field is frames, and stunts only change
  the rider's pose and play a sound; the game keeps no score *(code, `motocross_control`
  0x090748)*.

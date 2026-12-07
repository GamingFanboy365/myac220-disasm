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

the [Denver GMP-270C games overview](https://cdn-reichelt.de/documents/datenblatt/E910/DENVER_GMP-270_GAMES.pdf) (a PDF on cdn-reichelt.de for another handheld that carries the same game titles) gives Left to slow down, Right to accelerate, A to jump, B + Up for one stunt and
B + Down for another.

## Controls

| Button | Action |
|--------|--------|
| Right | accelerate *(observed: the bike moved on during Right holds)* |
| Left | slow down *(from the Denver overview)* |
| A | jump *(from the Denver overview; jumps were seen but not isolated)* |
| B + Up, B + Down | stunts *(from the Denver overview; not tested)* |
| Back | the shared "paused" box *(observed)* |

## Screens and modes

Count → ride *(observed)*.

## Graphics

*(observed)* A bright desert with sand dunes, red rocks, saguaro cacti and clouds in layers that
scroll at different speeds; a detailed rider-and-bike sprite with several poses.

## Sound

*(observed with `MYAC_SPU_TRACE=1`)* 159–200 sample starts per 300 frames to frame 2100, then 127
and 5. Most started waves: 0x1911ED, 0x16ABD7, 0x16AFC7.

## Unused content

None found; not searched.

## Notes for ports

- Logic every frame (wait argument 1); the `main` case sets all three commit flags.

## Open questions

- What do the fuel cans give (time?) and do the stunts score?
- The clock's third field: hundredths, or frames?

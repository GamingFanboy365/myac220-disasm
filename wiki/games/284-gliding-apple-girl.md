# Gliding Apple Girl

Markers used below: *(observed)* = seen in `myac220emu` with the user's own dump; *(code)* = read
from the disassembly, with CPU addresses in the bank named; *(inferred)* = a conclusion not
checked directly.

## Overview

| | |
|---|---|
| Catalog number | 284 |
| Program ID | 0x31 |
| Flash bank | 3 |
| Menu path | Mini Game → ACTION, entry 23 of 32 ([docs/game-list.md](../../docs/game-list.md)) |
| Settings screen | none |
| Start the game directly | `myac220emu ROM -c 284` |

A distance game: a winged girl in an apple-shaped hat flies low over a flower meadow, and the aim
is to go as far as possible *(observed)*.

Program 0x31 is shared with 18 other games: [Hell Marksman](269-hell-marksman.md), Cafeteria, Iq Cow, Silversphere, Water Rescue, [Anti Gravity Robo](274-anti-gravity-robo.md), [Piggy Golf](275-piggy-golf.md), Heroboy, Bomb Chain Unlimited, Block Squad, Overmaze, Seven, Move Squares, Four Boxes, [Airborne Alien](283-airborne-alien.md), Throw The Coins, [Horse Racing](286-horse-racing.md), Puzzle Ball. Games in one program share
its code and library routines *(code: one `main` dispatches all of them)*.

Code entry points *(code, bank 3)*:

- `main` case 284 at 0x0B3C91 calls **`glidingapplegirl_main` (0x0AD864)**, then `menu_draw_battery`, sets
  0x1FEE (commit flags, [docs/memory-map.md](../../docs/memory-map.md)) and calls `wait_frames` (0x0AFF98) with argument 1: game logic runs every frame.
- The twin case 384 at 0x0B3C9F runs no game; it reads the return catalog from [0x2161] and calls
  `exit_to_catalog` ([docs/menu.md](../../docs/menu.md)).

## Gameplay

*(observed)*

- HUD: at the top left a green bar with the value **255** under a lives/energy label; at the top
  right three blue plates **DISTANCE 0**, **TOP SPEED 15** and **SPEED 1**.
- Without A the girl only hovers in place and DISTANCE stays 0 (a run with only Right and Down
  held for 1 100 frames). With A pressed (generic run) she set off: DISTANCE rose to 10 by frame
  1100, SPEED varied between 1 and 9 and TOP SPEED reached 17.
- A "+10" popped up at about frame 500. The 255 value dropped to 250 and 240 and later went back
  to 255.
- "GAME OVER" came at frame 1200 with DISTANCE 10, and the game left to the menu at frame 1304
  (`-c 284`).

the [Denver GMP-270C games overview](https://cdn-reichelt.de/documents/datenblatt/E910/DENVER_GMP-270_GAMES.pdf) (a PDF on cdn-reichelt.de for another handheld that carries the same game titles) gives Right to speed up and Down to drop, describes the girl landing to pick up energy so
that she can fly again, and the aim as flying as far as possible.

## Controls

| Button | Action |
|--------|--------|
| A | take off *(code, `glidingapplegirl_wait_start` 0x07FF07; nothing moved until A was pressed, observed)* |
| Right | speed + 1 every 5 frames, costing 1 energy each time, up to the top speed *(code, `glidingapplegirl_flight_input` 0x07FF20)* |
| Left | slow down: speed − 1 every 5 frames *(code)* |
| Down | dive: speed drops to a third of the top speed *(code)* |
| no key | speed drifts back to half the top speed *(code)* |
| Back | the shared "paused" box *(observed)* |

## Screens and modes

Play → GAME OVER → menu *(observed)*. No title or result table was seen.

## Graphics

*(observed)* Green mountains under a blue sky with clouds, a band of tall grass and white and
pink flowers, and a row of coloured round fruits along the bottom; a scrolling ground layer.

## Sound

*(observed with `MYAC_SPU_TRACE=1`)* 62–90 sample starts per 300 frames while the game ran. Most
started waves: 0x1D13D0, 0x1B353A, 0x1ABD76.

## Unused content

None found by the dead-code/table scan ([tools/find_unused.py](../../tools/find_unused.py), 2026-12-08).

## Notes for ports

- Logic every frame (wait argument 1).
- After GAME OVER the game exits on its own.

### Code map

*(code, bank 3)*

| Routine or RAM | Address | Role |
|---|---|---|
| `glidingapplegirl_main` / `glidingapplegirl_init` | 0x0AD864 / 0x0AD8AB | per-frame handler / set-up on entry |
| `glidingapplegirl_update` | 0x0AD968 | the whole frame: set-up, start, flight, landing, HUD, GAME OVER |
| `glidingapplegirl_wait_start` / `glidingapplegirl_blink_prompt` | 0x07FF07 / 0x00FFA5 | A takes off; start prompt |
| `glidingapplegirl_flight_input` | 0x07FF20 | Left slower, Right faster (costs energy), Down dive |
| `glidingapplegirl_scroll` | 0x00FC7D | scrolls and adds the speed to the distance |
| `glidingapplegirl_spawn_objects` / `_draw_objects` | 0x0AE103 / 0x00FF37 | ground objects |
| `glidingapplegirl_draw_energy_bar` / `_draw_number` | 0x00F86A / 0x0AE26C | HUD |
| [0x1600] / [0x1602] | RAM | phase / frame count |
| [0x160B] / [0x160D] | RAM | TOP SPEED (starts 15) / SPEED |
| [0x160E]:[0x160F] | RAM | distance; DISTANCE shows it / 500 |
| [0x1611] | RAM | energy 0–255 (the bar and the "255") |
| [0x1612] / [0x1613] | RAM | girl x / y |

## Open questions

- What ends the run (energy at 0, touching the ground?). The **255 is the energy** (0–255, also
  the green bar); speeding up with Right costs energy and each landing step gives 10 back
  *(code, `glidingapplegirl_update` 0x0AD968)*. DISTANCE is the internal distance divided by 500,
  and the distance grows by SPEED each frame *(code)*; real-world units are not implied.

# 30 Degree (30 DEGREE)

Markers used below: *(observed)* = seen in `myac220emu` with the user's own dump; *(code)* = read
from the disassembly, with CPU addresses in the bank named; *(inferred)* = a conclusion not
checked directly.

## Overview

| | |
|---|---|
| Catalog number | 57 |
| Program ID | 0x12 |
| Flash bank | 1 |
| Menu path | Mini Game → RELAX, entry 9 of 25 ([docs/game-list.md](../../docs/game-list.md#mini-game--relax)) |
| Start it | `myac220emu ROM -c 57` |

A downhill race against the clock: a pink character balancing on a big striped ball rolls down a
sloping road, jumping obstacles and using a speed boost. The symbol name is `degree30_main`.
Program 0x12 also runs [Cups Changing](058-cups-changing.md),
[Polar Slot Machine](081-polar-slot-machine.md), [PaoPao](059-paopao.md), the hidden
[Diamond Forest](060-diamond-forest.md) and other Mini Games.

Code entry points *(code, bank 1)*: case 57 of the program's main switch, at 0x0C3AF0, calls
**`degree30_main` (0x03FFD7)**, then the frame wait with argument 1 (call at 0x0C3AF9).

## Gameplay

*(observed)*

- HUD: a clock at top left starting at **1:00** and a distance left at top right starting near
  **1998 m**; a wedge-shaped gauge at bottom right. The gauge shows the **speed**, full at 0x12;
  it is not a boost meter *(code, `degree30_draw_speed_gauge` 0x0C1581; corrects an earlier
  reading)*.
- The road slopes up to the right across the screen (the view is tilted, which probably gives the
  name *(inferred)*); palm trees, mountains and clouds scroll past.
- Obstacles on the road: pink traffic cones and brown bottles. Bananas float in the air, and a
  bird flies over now and then.
- The character jumps with the ball (seen high in the air), and sometimes falls off and sits on
  the road beside the ball before getting back on (frames 1 375 and 2 000), losing time
  *(inferred)*.
- When the gauge is filled, a flame trail appears behind the ball and the distance falls about
  four times as fast (about 120 m per 125 frames instead of about 31) *(observed)*. From the code
  this is the bonus item (probably the banana *(inferred)*): it sets the top speed 0x12 with a
  boost and protection for 0x12C ticks (`degree30_check_collisions` 0x0AC5BD).
- The clock ran at real time (0:15 left at frame 2 875 with about 1 025 m to go). The finish and
  the time-out were not reached.

### Rules *(code, bank 1, eighth pass)*

- **8 stages**, with distance and clock: 2 000 m / 1:00, 3 000 / 1:30, 4 000 / 1:45, 5 000 / 2:00,
  6 000 / 2:20, 7 000 / 2:30, 8 000 / 2:40, 9 000 m / 3:00 (`degree30_reset_stage` 0x0ABE85).
  Stage 1 matches the 1:00 and about 1 998 m seen.
- **Falls.** An obstacle touching the ball, or the bird reaching the rider, makes the rider fall
  (sfx 0x19): the speed drops to 0 and 0x78 ticks of protection follow
  (`degree30_check_collisions` 0x0AC5BD, `degree30_move_player` 0x0ABFA1). In a jump with the
  ball the ball knocks the bird down instead.
- **End of a stage.** When the clock reaches 0:00 with distance left, a lose banner shows and the
  game returns to the catalog (`degree30_update_clock` 0x0C0FB6). Reaching the distance shows a
  banner and starts the next stage; after stage 8 the game returns to the catalog
  (`degree30_draw_distance` 0x0C1053, `degree30_finish_banner` 0x0C123C).

## Controls

| Button | Action |
|--------|--------|
| Left | speed up, up to 0x12 *(code, `degree30_read_keys` 0x0ACF9A; observed: held from frame 340, the speed [0x1619] rose by one every 10 frames, 1 at 349 to 6 at 399)* |
| Right | slow down *(observed: held after that, the speed fell 5, 4, 3, 2 at frames 409–439)* |
| A | jump with the ball (speed − 1) *(observed: A at frame 360 set the rider action [0x161B] to 1)* |
| B | the rider jumps high off the ball (speed − 2); not a boost, as earlier guessed *(observed: B at frame 360 set the action to 2)* |
| Up / Down | not read *(code)* |
| Back (port C bit 11) | pause box with resume / exit; exit returns to the main menu (frame 1 078) *(observed)* |

## Screens and modes

Only the race screen was seen. In code: STAGE n banner → race → distance reached (next stage) or
time up (lose banner, back to the catalog); states [0x1601] 0, 5, 10, 15, 20, 25, 30, 35 (table
0xB33C) *(code)*.

## Graphics

*(observed)* A bright tilted road with white lane marks, palm trees, a snow-capped mountain and
clouds; a pink spiky-haired character on a red-and-cream striped ball; pink/purple outlined
digits.

## Sound

*(observed with `MYAC_SPU_TRACE=1`)* About 300–325 sample starts per 500 frames during the race.
With the emulator build that fixes the song-loop timing, a 2 700-frame run with no input started
176–205 samples per 300 frames from start to end, with no gap *(observed)*. Earlier builds stopped
all sound partway through this game (an emulator bug, since fixed).

## Unused content

None found.

## Notes for ports

- Frame wait argument 1 *(code)*.

### Code map

*(code, bank 1)* `degree30_main` (0x03FFD7) is the per-frame handler; `degree30_init` (0x03FF6F)
runs on entry and `degree30_start` (0x04FBE9) is mode 0 ([0x1600] = 0 → 5).

| Routine or RAM | Address | Role |
|---|---|---|
| `degree30_run_state` | 0x04FFBA | state switch (table 0xB33C) |
| `degree30_reset_stage` | 0x0ABE85 | distance and clock per stage 1–8 |
| `degree30_read_keys` | 0x0ACF9A | Left faster, Right slower, A jump, B high jump |
| `degree30_move_player` / `degree30_check_collisions` | 0x0ABFA1 / 0x0AC5BD | distance, jumps, falls / obstacles, bird, bonus |
| `degree30_update_clock` / `degree30_draw_distance` | 0x0C0FB6 / 0x0C1053 | time up / distance reached |
| `degree30_finish_banner` | 0x0C123C | next stage or back to the catalog |
| `degree30_draw_speed_gauge` | 0x0C1581 | the wedge gauge = speed |
| [0x160F] / [0x1615] / [0x1619] / [0x161B] | RAM | stage 1–8 / distance left / speed 0–0x12 / rider action (0 ride, 1 jump, 2 high jump, 3 fall) |

## Open questions

- (Answered: Left/Right set the speed, A jumps with the ball, B jumps high; an obstacle makes the
  rider fall and lose all speed; there are 8 stages *(code, observed)*.)

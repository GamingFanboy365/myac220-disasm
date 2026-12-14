# Overmaze (OVERMAZE)

Markers used below: *(observed)* = seen in `myac220emu` with the user's own dump; *(code)* = read
from the disassembly, with CPU addresses in the bank named; *(inferred)* = a conclusion not
checked directly.

## Overview

| | |
|---|---|
| Catalog number | 279 |
| Program ID | 0x31 |
| Flash bank | 3 |
| Menu path | Mini Game → TABLE, entry 26 of 27 ([docs/game-list.md](../../docs/game-list.md#mini-game--table)) |
| Settings screen | none |
| Start the game directly | `myac220emu ROM -c 279` |

A dodging game on a line: a red square slides along a straight track to a green square while a large
translucent shape moves across the track; touching it costs life *(observed)*.

Program 0x31 is shared with 18 other games: [Hell Marksman](269-hell-marksman.md), [Cafeteria](270-cafeteria.md), [IQ Cow](271-iq-cow.md), [Silversphere](272-silversphere.md), [Water Rescue](273-water-rescue.md), [Anti Gravity Robo](274-anti-gravity-robo.md), [Piggy Golf](275-piggy-golf.md), [Heroboy](276-heroboy.md), [Bomb Chain Unlimited](277-bomb-chain-unlimited.md), [Block Squad](278-block-squad.md), [Seven](280-seven.md), [Move Squares](281-move-squares.md), [Four Boxes](282-four-boxes.md), [Airborne Alien](283-airborne-alien.md), [Gliding Apple Girl](284-gliding-apple-girl.md), [Throw the Coins](285-throw-the-coins.md), [Horse Racing](286-horse-racing.md), [Puzzle Ball](287-puzzle-ball.md). Games in one program share
its code and library routines *(code: one `main` dispatches all of them)*.

Code entry points *(code, bank 3)*:

- `main` case 279 at 0x0B3C23 calls **`overmaze_main` (0x095DA7)**, then `menu_draw_battery`, sets
  0x1FEE (commit flags, [docs/memory-map.md](../../docs/memory-map.md)) and calls `wait_frames` (0x0AFF98) with argument 2: game logic runs every second frame (30 times a second).
- The twin case 379 at 0x0B3C31 runs no game; it reads the return catalog from [0x2161] and calls
  `exit_to_catalog` ([docs/menu.md](../../docs/menu.md)).

## Gameplay

*(observed)*

- "LEVEL 01". HUD: a **LEVEL 01** plate (top), **LIFE** bar and **SCORE 00000** (bottom).
- Level 1: a magenta line from the red square (left) to the green square (right); a tall green-white box
  moves back and forth across it. The line turns grey at times (meaning not determined).
- Right and Left move the red square along the line. The LIFE bar got shorter during the run.
- When the red square reached the green one: "COMPLETED!", SCORE **01000** (about frame 1 200), then
  "LEVEL 02", where the obstacle is a square ring.
- The [Denver GMP-270C games overview](https://cdn-reichelt.de/documents/datenblatt/E910/DENVER_GMP-270_GAMES.pdf) (a PDF on cdn-reichelt.de for another handheld that carries the same game titles) gives the D-pad to move; the red square must not touch objects of changing shape and speed.

*(code, bank 3, tenth pass)*

- **11 levels** ([0x1612], 0-based). Reaching the goal within 3 pixels gives **SCORE + 1000** and
  COMPLETED! *(code; SCORE 01000 observed)*. Touching an obstacle restarts the level and adds one
  step to the LIFE bar [0x1628]; when the bar is full (0x0D) the game is over (state 0x25E)
  (`overmaze_update_square` 0x095A77).
- The D-pad shifts the whole maze around the moving square ([0x1616]/[0x1617],
  `overmaze_move_world` 0x0954E6). The square starts moving on any key and then follows its route
  by itself.
- Levels 2, 4, 5, 6, 7, 9, 10 and 11 have their own update routines (0x095103–0x0958BD, from
  `overmaze_level2_update` to `overmaze_level11_update`); levels 9 and 11 use a round hit test
  (distance 0x0D).

## Controls

| Button | Action |
|--------|--------|
| Left / Right | move the red square along the line *(observed)* |
| A, B, Up, Down | no effect seen *(observed)* |
| Back (port C bit 11) | the shared "paused" box with resume / exit; Back at frame 800 opened it and A at 870 resumed play *(observed)* |

## Screens and modes

LEVEL 01 → play → COMPLETED! → LEVEL 02 *(observed)*.

## Graphics

*(observed)* Dark stone texture with a riveted metal frame at top and bottom; flat coloured squares and lines.

## Sound

*(observed with `MYAC_SPU_TRACE=1`, `-c 279 -f 2400`, no input)* Sample starts per 300 frames: 117, 123, 112, 110, 110, 97, 107, 123;
13 distinct waves; most started: 0x1AD710, 0x1D13D0, 0x1CBE1A. The starts never stop, so the music keeps going through the run (no drop-out).

## Unused content

None found by the dead-code/table scan ([tools/find_unused.py](../../tools/find_unused.py), 2026-12-08).

## Notes for ports

- Logic every second frame (wait argument 2) *(code)*.

### Code map

*(code, bank 3; Gold Miner template)*

| Routine or RAM | Address | Role |
|---|---|---|
| `overmaze_main` / `overmaze_init` | 0x095DA7 / 0x09480E | per-frame handler / set-up on entry (music 3) |
| `overmaze_setup_level` | 0x094A60 | state 600: level from about 15 map pieces |
| `overmaze_state_level_banner` | 0x095C28 | state 604: LEVEL nn banner |
| `overmaze_state_play` / `overmaze_draw_scene` | 0x095C18 / 0x095069 | state 601: updates, drawing |
| `overmaze_state_message` | 0x095CF7 | states 602/605/606: banner, then next level (600) or exit (603) |
| `overmaze_handle_fade_request` | 0x0947A5 | fade request in [0x1602] |
| `overmaze_update_square` / `overmaze_move_world` | 0x095A77 / 0x0954E6 | goal +1000, touches fill the LIFE bar / D-pad shifts the maze |
| `overmaze_level2_update` … `overmaze_level11_update` | 0x095103 … 0x0958BD | per-level moving obstacles |

## Open questions

- (Answered: a touch restarts the level and adds one step to the LIFE bar, full at 0x0D; 11
  levels *(code)*.)

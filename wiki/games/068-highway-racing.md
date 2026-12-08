# Highway Racing

Markers used below: *(observed)* = seen in `myac220emu` with the user's own dump; *(code)* = read
from the disassembly, with CPU addresses in the bank named; *(inferred)* = a conclusion not
checked directly.

## Overview

| | |
|---|---|
| Catalog number | 68 |
| Program ID | 0x12 |
| Flash bank | 1 |
| Menu path | Mini Game → SPORT, entry 3 of 19 ([docs/game-list.md](../../docs/game-list.md)) |
| Settings screen | none |
| Start the game directly | `myac220emu ROM -c 68` |

A top-down race against the clock on a city highway at night: a red sports car drives up a
four-lane road and must avoid the other traffic *(observed)*.

Program 0x12 is shared with 14 other games: [Robot War](056-robot-war.md), 30 Degree, [Cups Changing](058-cups-changing.md), Paopao, [West Cowboy](061-west-cowboy.md), Big Shot Checker, Happy Night, Bumper Balls, Sea Fight, [Track Racing](069-track-racing.md), Pocket Change, [Polar Slot Machine](081-polar-slot-machine.md), Brain Challenge, [Mini Soccer](083-mini-soccer.md). Games in one program share
its code and library routines *(code: one `main` dispatches all of them)*.

Code entry points *(code, bank 1)*:

- `main` case 68 at 0x0C3BB9 calls **`highwayracing_main` (0x0CB587)**, then `menu_draw_battery`, sets
  0x1FEE (commit flags, [docs/memory-map.md](../../docs/memory-map.md)) and calls `wait_frames` (0x0CB886) with argument 1: game logic runs every frame.
- The twin case 168 at 0x0C3BC7 runs no game; it reads the return catalog from [0x215B] and calls
  `exit_to_catalog` ([docs/menu.md](../../docs/menu.md)).

## Gameplay

*(observed)*

- "READY", then "GO!" on a chequered start line.
- HUD: **TIME 00:40** counting down at the bottom left, a progress bar along the bottom with a
  marker, and a round speedometer with a digital **km/h** readout at the bottom right.
- Holding A: 20 km/h at frame 180, 140 at 240, 300 km/h (the top speed seen) by frame 330.
- Traffic: blue cars, yellow trucks, a green-and-white tanker. Hitting a vehicle blows the
  player's car up in an orange explosion and the speed drops to 0 (frames 360, 510 and 780 in one
  run); the car then accelerates again from the same spot.
- When TIME reached 00:00 "GAME OVER" was shown and the game left to the menu (frame 1536 with
  `-c 68`). Reaching the end of the progress bar was not achieved.
- **Clock rate**: TIME fell 22 units in about 690 frames (39 at frame 210, 17 at frame 899), i.e.
  one unit per about 31 frames, twice as fast as one per second at 60 frames per second. See Open
  questions.

the [Denver GMP-270C games overview](https://cdn-reichelt.de/documents/datenblatt/E910/DENVER_GMP-270_GAMES.pdf) (a PDF on cdn-reichelt.de for another handheld that carries the same game titles) gives the D-pad to move, A to accelerate and B to shoot.

## Controls

| Button | Action |
|--------|--------|
| A | accelerate *(observed)* |
| Left / Right | change lane *(observed: the car moved to the left lane during Left)* |
| B | shoot *(from the Denver overview; a B hold at frames 700–760 showed nothing clear)* |
| Back | the shared "paused" box *(observed)* |

## Screens and modes

READY → GO! → race → GAME OVER → menu *(observed)*.

## Graphics

*(observed)* A dark asphalt road with dashed white lanes and street lights, pavements and the
roofs of buildings at both sides; small top-down vehicle sprites; a yellow-and-red speedometer.

## Sound

*(observed with `MYAC_SPU_TRACE=1`)* 160–195 sample starts per 300 frames while the race ran.
Most started waves: 0x1EAC97, 0x1E0DB5, 0x1E5D17.

## Unused content

None found by the dead-code/table scan ([tools/find_unused.py](../../tools/find_unused.py), 2026-12-08).

## Notes for ports

- Logic every frame (wait argument 1).
- After GAME OVER the game exits on its own.

### Code map

*(code, bank 1; the six-state level frame shared with Elvish Boy, Forest Adventure, Magnet Boy
and Paper Planes)*

| Routine or RAM | Address | Role |
|---|---|---|
| `highwayracing_main` / `highwayracing_init` | 0x0CB587 / 0x0CB5B7 | per-frame handler / set-up on entry |
| `highwayracing_run_state` | 0x0CB61C | state switch (table 0xB804) |
| `highwayracing_setup_level` | 0x0A04E2 | state 0: builds the level |
| `highwayracing_level_intro` | 0x0988BC | state 1: READY / GO banner |
| `highwayracing_read_keys` | 0x0A07A2 | state 2: D-pad and buttons |
| `highwayracing_game_over_exit` | 0x09896A | state 3: GAME OVER → menu |
| `highwayracing_level_clear` / `highwayracing_all_clear_exit` | 0x0989EF / 0x098A6F | states 4 and 5: next level / final → menu |
| [0x1600] | RAM | state 0–5 |
| [0x1628] | RAM | level |

## Open questions

- **TIME counts about twice as fast as real time** in the emulator (one unit per ~31 frames).
  Is TIME in half-seconds, or is this the emulator's known clock-rate problem?
- What does B do, and is there a time bonus for reaching the end? The code has a level-clear
  state that moves on to a next level and a final banner *(code, states 4 and 5)*, so reaching the
  end of the bar should lead to a second course *(inferred)*; the number of levels was not read.

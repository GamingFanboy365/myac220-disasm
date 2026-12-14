# Sub Warfare (SUB WARFARE)

Markers used below: *(observed)* = seen in `myac220emu` with the user's own dump; *(code)* = read
from the disassembly, with CPU addresses in the bank named; *(inferred)* = a conclusion not
checked directly.

## Overview

| | |
|---|---|
| Catalog number | 19 |
| Program ID | 0x03 |
| Flash bank | 0 (the menu bank) |
| Menu path | Mini Game → TABLE, entry 2 of 27 ([docs/game-list.md](../../docs/game-list.md#mini-game--table)) |
| Settings screen | none |
| Start the game directly | `myac220emu ROM -c 19` |

A depth-charge game: the player's ship sails on the surface and drops charges on submarines that pass
below; the submarines shoot back upward *(observed)*.

Program 0x03 is shared with 9 other games: [Baseball](011-baseball.md), [Super Memory](016-super-memory.md), [Bowling](021-bowling.md), [Table Tennis](022-table-tennis.md), [Color Stone](026-color-stone.md), [Darts](027-darts.md), [Basketball](028-basketball.md), [Gobang](035-gobang.md), [Up Stairs](037-up-stairs.md). In bank 0 the menu's own main loop
(0x0A1576) dispatches the menu and all of these games by screen number *(code)*.

Code entry points *(code, bank 0)*:

- The menu's screen dispatcher (table 0x8194, [docs/menu.md](../../docs/menu.md)) sends screen 19 to
  0x0A1733, which calls **`subwarfare_main` (0x03E868)**, then `menu_draw_battery`, sets 0x1FEE
  (commit flags, [docs/memory-map.md](../../docs/memory-map.md)) and calls `wait_frames` (0x0A6E50) with
  argument 2 (call at 0x0A173C): game logic runs every second frame (30 times a second).
- Screen 119 (the twin) points to 0x0A1741, which runs no game; it copies the return screen
  [0x215B] to [0x2150] and calls `exit_to_catalog`.

## Gameplay

*(observed)*

- "LEVEL 01" banner, then play. HUD: **AMMO** with three charge icons (top left), **SCORE 000000**
  (top right), a ship icon with **×02** (bottom left, spare ships).
- Grey and yellow submarines cross at several depths. Small objects rise from them toward the ship.
- After the first A and B presses a charge sank from the ship and AMMO fell from three icons to two; it
  was back to three later, so charges recharge over time *(inferred)*.
- A sunk submarine gave 100 points (SCORE 000100 by frame 820, 000200 by frame 1 300 in the scripted run).
- The ship was hit twice in 1 500 frames: ×02 → ×01 (about frame 560) → ×00 (about frame 1 300). The
  run ended before a game over.
- The [Denver GMP-270C games overview](https://cdn-reichelt.de/documents/datenblatt/E910/DENVER_GMP-270_GAMES.pdf) (a PDF on cdn-reichelt.de for another handheld that carries the same game titles) gives the arrow keys to move the ship, A for a charge to the left and B for one to the right.

## Controls

| Button | Action |
|--------|--------|
| Left / Right | move the ship *(observed)* |
| A / B | drop a depth charge *(observed: AMMO went down)*; left/right side per the Denver list, not isolated here |
| Up / Down | no effect seen *(observed)* |
| Back (port C bit 11) | the shared "paused" box with resume / exit; Back at frame 800 opened it and A at 870 resumed play *(observed)* |

## Screens and modes

LEVEL 01 → play *(observed)*. Level end and game over were not reached.

## Graphics

*(observed)* Side view: sky with clouds, blue sea in bands of depth, coral seabed; explosion sprite on a hit.

## Sound

*(observed with `MYAC_SPU_TRACE=1`, `-c 19 -f 2400`, no input)* Sample starts per 300 frames: 96, 106, 95, 113, 97, 102, 94, 94;
17 distinct waves; most started: 0x16D30E, 0x1914B4, 0x1968AA. The starts never stop, so the music keeps going through the run (no drop-out).

## Unused content

None found by the dead-code/table scan ([tools/find_unused.py](../../tools/find_unused.py), 2026-12-08).

## Notes for ports

- Logic every second frame (wait argument 2) *(code)*.

### Code map

*(code, bank 0)*

| Routine or RAM | Address | Role |
|---|---|---|
| `subwarfare_main` | 0x03E868 | per-frame handler (screen 19) |
| `subwarfare_init` | 0x03E807 | system_init |
| `subwarfare_reset_vars` | 0x0397EB | start values of 0x1600–0x1639, called on the first frame and again from a later state (a restart *(inferred)*) |
| `subwarfare_wave_scroll` | 0x03E703 | ripples the water rows with per-line horizontal offsets *(code; observed by the eighth naming pass: patched out, the water rows differ)* |

## Open questions

- What ends a level; does the depth of a submarine change its score?
- Which side do A and B drop on?

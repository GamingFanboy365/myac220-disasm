# Space Sword

Markers used below: *(observed)* = seen in `myac220emu` with the user's own dump; *(code)* = read
from the disassembly, with CPU addresses in the bank named; *(inferred)* = a conclusion not
checked directly.

## Overview

| | |
|---|---|
| Catalog number | 265 |
| Program ID | 0x22 |
| Flash bank | 2 |
| Menu path | Mini Game → ACTION, entry 18 of 32 ([docs/game-list.md](../../docs/game-list.md)) |
| Settings screen | none |
| Start the game directly | `myac220emu ROM -c 265` |

A free-flying action game in space: after an intro with a large battleship launching, the player
flies a humanoid mecha armed with a long lance through an asteroid field *(observed)*.

Program 0x22 is shared with 7 other games: Chess, Eat Bean, [Tanks PK](262-tanks-pk.md), Palace Guardian, Nimble Stone, Bombman, [Save The Fallen](267-save-the-fallen.md). Games in one program share
its code and library routines *(code: one `main` dispatches all of them)*.

Code entry points *(code, bank 2)*:

- `main` case 265 at 0x08042D calls **`spacesword_main` (0x030000)**, then `menu_draw_battery`, sets
  0x1FEE (commit flags, [docs/memory-map.md](../../docs/memory-map.md)) and calls `wait_frames` (0x085C3C) with argument 2: game logic runs every second frame (30 times a second).
- The twin case 365 at 0x08043B runs no game; it reads the return catalog from [0x215B] and calls
  `exit_to_catalog` ([docs/menu.md](../../docs/menu.md)).

## Gameplay

*(observed)*

- Intro (frames 100–600): a grey battleship slides into view and its engines fire. No input was
  needed to pass it.
- "LEVEL 1". HUD: **SCORE 00000** with a small portrait and a green energy bar at the top left;
  a round green radar at the top right with an arrow in the centre and red blips at the rim.
- The mecha stays at the centre of the screen and the starfield and asteroids scroll past as it
  flies.
- Explosions happened next to the mecha at about frames 1600 and 2100; no enemy was clearly seen
  on screen and the score stayed at 0 in 2 700 frames. The radar blips suggest the enemies were
  off screen *(inferred)*.

This title is not in the [Denver GMP-270C games overview](https://cdn-reichelt.de/documents/datenblatt/E910/DENVER_GMP-270_GAMES.pdf)
(cdn-reichelt.de) used for other Mini Game articles, and no other
description was found.

## Controls

| Button | Action |
|--------|--------|
| D-pad | fly in that direction, with a blue thruster flame *(observed: Up, Right)* |
| A | lance thrust *(observed: A at frame 900, the lance extended at frame 930)* |
| B | no visible effect *(observed)* |
| Back | the shared "paused" box *(observed)* |

## Screens and modes

Intro (battleship) → LEVEL 1 → play *(observed)*.

## Graphics

*(observed)* A deep blue starfield with grey asteroids; a detailed battleship sprite set in the
intro; an orange-and-white mecha with animated thrusters.

## Sound

*(observed with `MYAC_SPU_TRACE=1`)* Only 32 and 18 sample starts in the first two 300-frame
blocks (the intro), then 85–114 per 300 frames. Most started waves: 0x150DD1, 0x13BBD9,
0x13B8D5.

## Unused content

None found; not searched.

## Notes for ports

- Logic every second frame (wait argument 2).
- The handler sits at 0x030000, the start of a 64K-word segment, as does
  [Save The Fallen](267-save-the-fallen.md)'s (0x040000).

## Open questions

- What are the enemies and what does the radar arrow point to? What does B do?

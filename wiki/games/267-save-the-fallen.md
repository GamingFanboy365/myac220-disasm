# Save The Fallen

Markers used below: *(observed)* = seen in `myac220emu` with the user's own dump; *(code)* = read
from the disassembly, with CPU addresses in the bank named; *(inferred)* = a conclusion not
checked directly.

## Overview

| | |
|---|---|
| Catalog number | 267 |
| Program ID | 0x22 |
| Flash bank | 2 |
| Menu path | Mini Game → ACTION, entry 19 of 32 ([docs/game-list.md](../../docs/game-list.md)) |
| Settings screen | none |
| Start the game directly | `myac220emu ROM -c 267` |

A war rescue game on a snowy mountainside: the soldier leaves a field-hospital tent while shells
and rockets rain down *(observed)*.

Program 0x22 is shared with 7 other games: Chess, Eat Bean, [Tanks PK](262-tanks-pk.md), Palace Guardian, Nimble Stone, [Space Sword](265-space-sword.md), Bombman. Games in one program share
its code and library routines *(code: one `main` dispatches all of them)*.

Code entry points *(code, bank 2)*:

- `main` case 267 at 0x080459 calls **`savethefallen_main` (0x040000)**, then `menu_draw_battery`, sets
  0x1FEE (commit flags, [docs/memory-map.md](../../docs/memory-map.md)) and calls `wait_frames` (0x085C3C) with argument 2: game logic runs every second frame (30 times a second).
- The twin case 367 at 0x080467 runs no game; it reads the return catalog from [0x215B] and calls
  `exit_to_catalog` ([docs/menu.md](../../docs/menu.md)).

## Gameplay

*(observed)*

- "LEVEL 01". HUD: **LEVEL 1** with a green bar at the top left, **TIME 01:30** counting down in
  the middle and **SCORE 0000** at the top right.
- At the left stands a green tent with a red cross. Soldiers in green crouch on the rocks.
  Rockets fly in from the sky and burst on the ground.
- The green bar got shorter after the explosions (by frame 2200): it is the soldier's health
  *(inferred)*.
- From about frame 2200 the view scrolled right, showing a cliff, barrels and pine trees.
- The clock runs at about real time (01:22 at frame 700, 00:50 at frame 2600). The score stayed at
  0 and the time-out was not reached.

the [Denver GMP-270C games overview](https://cdn-reichelt.de/documents/datenblatt/E910/DENVER_GMP-270_GAMES.pdf) (a PDF on cdn-reichelt.de for another handheld that carries the same game titles) gives the D-pad to move, A to jump and B to shoot, and describes carrying all the
wounded soldiers back to camp under artillery fire; the player's weapon can stop the shells, and
the game ends when health runs out.

## Controls

| Button | Action |
|--------|--------|
| Left / Right | walk *(observed)* |
| A | jump *(from the Denver overview; not isolated)* |
| B | shoot *(from the Denver overview; not isolated)* |
| Back | the shared "paused" box *(observed)* |

## Screens and modes

LEVEL 01 → play *(observed)*.

## Graphics

*(observed)* Snowy grey rocks, bare trees and blue mountains under a bright sky; small soldier
sprites, large orange explosions, rockets with flame trails.

## Sound

*(observed with `MYAC_SPU_TRACE=1`)* 81–110 sample starts per 300 frames to frame 2100. Most
started waves: 0x148BBF, 0x14F495, 0x148CD1.

## Unused content

None found; not searched.

## Notes for ports

- Logic every second frame (wait argument 2).

## Open questions

- How is a wounded soldier picked up and dropped at the tent, and what scores?

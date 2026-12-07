# Castle Smasher (CASTLE SMASHER)

Markers used below: *(observed)* = seen in `myac220emu` with the user's own dump; *(code)* = read
from the disassembly, with CPU addresses in the bank named; *(inferred)* = a conclusion not
checked directly.

## Overview

| | |
|---|---|
| Catalog number | 73 |
| Program ID | 0x42 |
| Flash bank | 4 |
| Menu path | Mini Game → TABLE, entry 11 of 27 ([docs/game-list.md](../../docs/game-list.md#mini-game--table)) |
| Settings screen | none |
| Start the game directly | `myac220emu ROM -c 73` |

A catapult game: the player's catapult stands on the left and throws stones at a castle further to
the right; the view follows each stone *(observed)*.

Program 0x42 is shared with 10 other games: [Swim](024-swim.md), [Balloon Boy](070-balloon-boy.md), [Crazy Fighter](071-crazy-fighter.md), [Build Road](072-build-road.md), [Escape The Trap](074-escape-the-trap.md), [Jumping Boy](075-jumping-boy.md), [Motorboat](076-motorboat.md), [Puzzle Connection](077-puzzle-connection.md), [Rescue Pets](078-rescue-pets.md), [Transmover](079-transmover.md). Games in one program share
its code and library routines *(code: one `main` dispatches all of them)*.

Code entry points *(code, bank 4)*:

- `main` case 73 at 0x08E2A4 calls **`castlesmasher_main` (0x050000)**, then `menu_draw_battery`, sets
  0x1FEE (commit flags, [docs/memory-map.md](../../docs/memory-map.md)) and calls `wait_frames` (0x03FFB8) with argument 1: game logic runs every frame (60 times a second).
- The twin case 173 at 0x08E2B2 runs no game; it reads the return catalog from [0x215B] and calls
  `exit_to_catalog` ([docs/menu.md](../../docs/menu.md)).

## Gameplay

*(observed)*

- "STAGE 1". HUD: **STONES 12** (top left), **SCORE 00000** (top right). At the start the view pans
  right to show the castle (walls, towers, red flags) and back to the catapult.
- A cross-hair marks the aim and a vertical gauge stands at the left. Holding A filled the gauge; on
  release the catapult threw a stone and STONES went down by one.
- A stone that hit the castle showed "+200" and "+300", SCORE became 00600 and STONES went from 11 to 14
  (frames 640–750), so hits seem to earn stones back *(inferred from one hit)*.
- A full gauge (A held 100 frames) threw the stone past the castle.
- The [Denver GMP-270C games overview](https://cdn-reichelt.de/documents/datenblatt/E910/DENVER_GMP-270_GAMES.pdf) (a PDF on cdn-reichelt.de for another handheld that carries the same game titles) gives Left/Right to set the angle, A to confirm and releasing A to shoot.

## Controls

| Button | Action |
|--------|--------|
| A | hold to set the power, release to throw *(observed)* |
| Left / Right | set the angle, per the Denver list; a change was not isolated here |
| B, Up, Down | no effect seen *(observed)* |
| Back (port C bit 11) | the shared "paused" box with resume / exit; Back at frame 800 opened it and A at 870 resumed play *(observed)* |

## Screens and modes

STAGE 1 → pan to the castle → play *(observed)*. Stage clear and running out of stones were not reached.

## Graphics

*(observed)* Side view of green hills, palm trees and bushes; a wooden catapult with small soldiers; stone castle walls that break into rubble.

## Sound

*(observed with `MYAC_SPU_TRACE=1`, `-c 73 -f 2400`, no input)* Sample starts per 300 frames: 163, 136, 173, 149, 142, 151, 169, 160;
16 distinct waves; most started: 0x17A6A3, 0x18D481, 0x166309. The starts never stop, so the music keeps going through the run (no drop-out).

## Unused content

None found; not searched.

## Notes for ports

- Logic every frame (wait argument 1) *(code)*.

## Open questions

- How many hits destroy a castle; what earns stones.

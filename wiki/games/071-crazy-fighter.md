# Crazy Fighter

Markers used below: *(observed)* = seen in `myac220emu` with the user's own dump; *(code)* = read
from the disassembly, with CPU addresses in the bank named; *(inferred)* = a conclusion not
checked directly.

## Overview

| | |
|---|---|
| Catalog number | 71 |
| Program ID | 0x42 |
| Flash bank | 4 |
| Menu path | Mini Game → ACTION, entry 6 of 32 ([docs/game-list.md](../../docs/game-list.md)) |
| Settings screen | none |
| Start the game directly | `myac220emu ROM -c 71` |

A vertically scrolling shoot-'em-up: a blue jet flies up over a city of streets and rooftops and
fights helicopters, armoured diamond-shaped craft and tanks *(observed)*.

Program 0x42 is shared with 10 other games: [Swim](024-swim.md), [Balloon Boy](070-balloon-boy.md), Build Road, Castle Smasher, Escape The Trap, [Jumping Boy](075-jumping-boy.md), [Motorboat](076-motorboat.md), Puzzle Connection, [Rescue Pets](078-rescue-pets.md), Transmover. Games in one program share
its code and library routines *(code: one `main` dispatches all of them)*.

Code entry points *(code, bank 4)*:

- `main` case 71 at 0x08E275 calls **`crazyfighter_main` (0x092C30)**, then `menu_draw_battery`, sets
  0x1FED and 0x1FEE (commit flags, [docs/memory-map.md](../../docs/memory-map.md)) and calls `wait_frames` (0x03FFB8) with argument 2: game logic runs every second frame (30 times a second).
- The twin case 171 at 0x08E286 runs no game; it reads the return catalog from [0x215B] and calls
  `exit_to_catalog` ([docs/menu.md](../../docs/menu.md)).

## Gameplay

*(observed)*

- "LEVEL 1". HUD at the bottom: on the left two counters with icons, **03** and **04**, and a
  short blue bar; on the right **SCORE** with a five-digit value.
- The jet fires upwards. Enemies come in waves and fire red shots.
- The score rose in steps of 3 and 5 (3, 6, 9, 14, 17, 22 … 91 by frame 2600).
- Pressing B set off large explosions all over the screen at frames 1700–1900, and the first
  counter fell from 03 to 02 to 01: B is a smart bomb and that counter is the bomb stock.
- The second counter (with the jet icon) fell from 04 to 03 at about frame 1700: lives.
- No boss, level end or game over was seen in 2 700 frames.

the [Denver GMP-270C games overview](https://cdn-reichelt.de/documents/datenblatt/E910/DENVER_GMP-270_GAMES.pdf) (a PDF on cdn-reichelt.de for another handheld that carries the same game titles) gives the D-pad to move, A to shoot and B to "protect", and sets the story as a battle
against hostile alien forces.

## Controls

| Button | Action |
|--------|--------|
| D-pad | move the jet *(observed)* |
| A | fire *(inferred: shots were seen while A was pressed; whether firing is automatic was not checked)* |
| B | smart bomb, uses one from the left counter *(observed)* |
| Back | the shared "paused" box *(observed)* |

## Screens and modes

LEVEL 1 → play *(observed)*.

## Graphics

*(observed)* A top-down city: grey asphalt with lane markings, building roofs, palm trees and
parked vehicles, scrolling downwards. Explosions are large white-and-orange bursts.

## Sound

*(observed with `MYAC_SPU_TRACE=1`)* 87–111 sample starts per 300 frames throughout. Most
started waves: 0x17EC0D, 0x184171, 0x1874C7.

## Unused content

None found; not searched.

## Notes for ports

- Logic every second frame (wait argument 2).

## Open questions

- Does a bomb give a short shield (the Denver "protect")? What does the blue bar show?
- Are there bosses and more than one level?

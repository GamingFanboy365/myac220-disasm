# Glide Object

Markers used below: *(observed)* = seen in `myac220emu` with the user's own dump; *(code)* = read
from the disassembly, with CPU addresses in the bank named; *(inferred)* = a conclusion not
checked directly.

## Overview

| | |
|---|---|
| Catalog number | 291 |
| Program ID | 0x32 |
| Flash bank | 3 |
| Menu path | Mini Game → ACTION, entry 26 of 32 ([docs/game-list.md](../../docs/game-list.md)) |
| Settings screen | none |
| Start the game directly | `myac220emu ROM -c 291` |

A top-down speed run: a small yellow glider races up a scrolling stone floor, steering round
spiked blocks, against a stopwatch *(observed)*.

Program 0x32 is shared with 7 other games: [Ice Hockey](029-ice-hockey.md), [Curling](030-curling.md), [Jumping Ball](288-jumping-ball.md), [Mad Ball](289-mad-ball.md), [City Battle](292-city-battle.md), Tower Defense, [Submarine](294-submarine.md). Games in one program share
its code and library routines *(code: one `main` dispatches all of them)*.

Code entry points *(code, bank 3)*:

- `main` case 291 at 0x0B3D2B calls **`glideobject_main` (0x08CAF0)**, then `menu_draw_battery`, sets
  0x1FED and 0x1FEE (commit flags, [docs/memory-map.md](../../docs/memory-map.md)) and calls `wait_frames` (0x0AFF98) with argument 2: game logic runs every second frame (30 times a second).
- The twin case 391 at 0x0B3D3C runs no game; it reads the return catalog from [0x2161] and calls
  `exit_to_catalog` ([docs/menu.md](../../docs/menu.md)).

## Gameplay

*(observed)*

- The game opens on a **LEVEL SELECT** screen: tiles 1–15 in three rows and a small arrow below
  them. Only tile 1 is lit; Right and Down did not move the cursor, so levels 2–15 are locked at
  first *(observed; whether they unlock after a clear was not tested)*. A starts the level.
- In play the floor of brown tiles scrolls downwards. Obstacles are orange-brown spiked diamond
  blocks, alone at first and later joined into V shapes and diamond rings. Red hearts can be
  picked up.
- HUD: a digital stopwatch at the top centre that counts up about 17 units per 100 frames
  (tenths of a second at real time, *inferred*), **LEVEL 1** at the top right, two vertical
  gauges at the sides, a horizontal progress bar with a chequered flag at the bottom left and a
  heart with five red segments at the bottom right.
- The progress bar filled slowly; the health segments fell from five to two by frame 2600. The
  finish was not reached.

the [Denver GMP-270C games overview](https://cdn-reichelt.de/documents/datenblatt/E910/DENVER_GMP-270_GAMES.pdf) (a PDF on cdn-reichelt.de for another handheld that carries the same game titles) gives the D-pad to steer, and the aim as reaching the destination fast but safely.

## Controls

| Button | Action |
|--------|--------|
| D-pad | steer *(observed: the glider moved sideways with Left/Right)* |
| A | on LEVEL SELECT, start the lit level *(observed)*; in play not determined (the side gauge may be a boost) |
| Back | the shared "paused" box *(observed)* |

## Screens and modes

LEVEL SELECT → LEVEL 1 → play *(observed)*. The arrow under the level tiles suggests a second
page of levels *(inferred, not tried)*.

## Graphics

*(observed)* A brown tiled floor with darker paths, navy-and-silver HUD frames, small sprites for
the glider, blocks and hearts; a light blue level-select screen with numbered tiles.

## Sound

*(observed with `MYAC_SPU_TRACE=1`)* 60–71 sample starts per 300 frames to frame 2100. Most
started waves: 0x1B3EA8, 0x1D13D0, 0x1ABD76.

## Unused content

None found. The level select shows 15 levels; only level 1 was playable in a fresh run, and the
rest were not reached, so their contents were not checked.

## Notes for ports

- Logic every second frame (wait argument 2).
- Level unlock state: where it is kept (RAM only, or saved) was not determined.

## Open questions

- What are the two side gauges? What does A do in play?
- Does the arrow on the level select lead to more than 15 levels?

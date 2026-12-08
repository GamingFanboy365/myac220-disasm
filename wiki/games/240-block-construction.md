# Block Construction (BLOCK CONSTRUCTION)

Markers used below: *(observed)* = seen in `myac220emu` with the user's own dump; *(code)* = read
from the disassembly, with CPU addresses in the bank named; *(inferred)* = a conclusion not
checked directly.

## Overview

| | |
|---|---|
| Catalog number | 240 |
| Program ID | 0x23 |
| Flash bank | 2 |
| Menu path | Mini Game → TABLE, entry 20 of 27 ([docs/game-list.md](../../docs/game-list.md#mini-game--table)) |
| Settings screen | none |
| Start the game directly | `myac220emu ROM -c 240` |

A wall-mending puzzle: bricks of several shapes ride a conveyor belt along the bottom, and the player
puts them into the gaps of a wall shape before time runs out *(observed; the placing is inferred and from
the Denver list)*.

Program 0x23 is shared with 10 other games: [Spring Mice](235-spring-mice.md), [Rope Skipping](236-rope-skipping.md), [Link Water Pipe](237-link-water-pipe.md), [Classic Tangram](238-classic-tangram.md), [Brain Age Test](239-brain-age-test.md), [Fruit Family](241-fruit-family.md), [Flag Match](242-flag-match.md), [Wonderful Pompon](244-wonderful-pompon.md), [Trampoline](253-trampoline.md), [Fishing](254-fishing.md). Games in one program share
its code and library routines *(code: one `main` dispatches all of them)*.

Code entry points *(code, bank 2)*:

- `main` case 240 at 0x080342 calls **`blockconstruction_main` (0x042BEE)**, then `menu_draw_battery`, sets
  0x1FEE (commit flags, [docs/memory-map.md](../../docs/memory-map.md)) and calls `wait_frames` (0x085C3C) with argument 2: game logic runs every second frame (30 times a second).
- The twin case 340 at 0x080350 runs no game; it reads the return catalog from [0x215B] and calls
  `exit_to_catalog` ([docs/menu.md](../../docs/menu.md)).
- On entry `blockconstruction_main` calls 0x0451E0 twice, `exit_overlay_allow`, and `sound_play_music` with tune 0x1A (0x042BFB–0x042C13). Each pass it increments [0x1600] and wraps it from 0x7D00 back to 1 (0x042C18–0x042C25).
- The routine at 0x042FDF draws `rand(40)`, reduces it to 0–9 by subtracting 10 (0x042FEC–0x043000) and uses it ×4 as an index into a table at 0xD31E, whose words go to 0x1604, 0x16A3 and 0x16A4 (0x043002–0x043020). This is probably the choice of the next brick *(inferred)*.

## Gameplay

*(observed)*

- At the start: "LEVEL 10", then "GET READY". HUD on a brick tower at the right: **Lv 10**, a clock
  **04:00** counting down, a magnifier with **5**, **Score 0000**.
- In the middle stands a wall outline filled with a grey chequer pattern, with a few small gaps. A crane
  claw runs along a rail at the top.
- Tetromino-like bricks (purple T, green bar, orange L, red square, blue pieces) enter the conveyor at the
  left and move right.
- A white glove cursor moves with the D-pad. In the scripted runs no brick was picked up or placed.
- Both the idle run and the scripted run started at level 10; why the game opens at level 10 was not
  determined.
- The [Denver GMP-270C games overview](https://cdn-reichelt.de/documents/datenblatt/E910/DENVER_GMP-270_GAMES.pdf) (a PDF on cdn-reichelt.de for another handheld that carries the same game titles) says to drag bricks from the conveyor into the open spaces, that they can be rotated, that
  bricks not needed go into the bin for points, and that a wall built in one colour earns a bonus.

## Controls

| Button | Action |
|--------|--------|
| D-pad | move the cursor *(observed)* |
| A | take/place a brick, per the Denver list; not achieved here |
| B | no effect seen *(observed)* |
| Back (port C bit 11) | the shared "paused" box with resume / exit; Back at frame 800 opened it and A at 870 resumed play *(observed)* |

## Screens and modes

LEVEL 10 → GET READY → play *(observed)*. Finishing a wall and time-out were not reached.

## Graphics

*(observed)* A painted town with a rainbow behind a mechanical frame (chains, a cog, a conveyor of gears); glossy bricks.

## Sound

*(observed with `MYAC_SPU_TRACE=1`, `-c 240 -f 2400`, no input)* Sample starts per 300 frames: 46, 57, 46, 54, 58, 63, 56, 65;
16 distinct waves; most started: 0x151053, 0x14F495, 0x150DD1. The starts never stop, so the music keeps going through the run (no drop-out).

## Unused content

None found by the dead-code/table scan ([tools/find_unused.py](../../tools/find_unused.py), 2026-12-08). The start at "LEVEL 10" may be worth a look (a debug start level left in, or a level count that runs down?) *(not determined)*.

## Notes for ports

- Logic every second frame (wait argument 2) *(code)*.

### Code map

*(code, bank 2)* Only the handler `blockconstruction_main` (0x042BEE) is named so far; the symbol file has no routine
or RAM notes for this game yet.

## Open questions

- Why the game starts at level 10.
- What the magnifier (5) does; how bricks are rotated.

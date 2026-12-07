# Jumping Boy

Markers used below: *(observed)* = seen in `myac220emu` with the user's own dump; *(code)* = read
from the disassembly, with CPU addresses in the bank named; *(inferred)* = a conclusion not
checked directly.

## Overview

| | |
|---|---|
| Catalog number | 75 |
| Program ID | 0x42 |
| Flash bank | 4 |
| Menu path | Mini Game → ACTION, entry 7 of 32 ([docs/game-list.md](../../docs/game-list.md)) |
| Settings screen | none |
| Start the game directly | `myac220emu ROM -c 75` |

A side-scrolling platform game against the clock: a monkey-like boy jumps between grassy ledges
over water, collecting gold and silver coins and blue diamonds *(observed)*.

Program 0x42 is shared with 10 other games: [Swim](024-swim.md), [Balloon Boy](070-balloon-boy.md), [Crazy Fighter](071-crazy-fighter.md), Build Road, Castle Smasher, Escape The Trap, [Motorboat](076-motorboat.md), Puzzle Connection, [Rescue Pets](078-rescue-pets.md), Transmover. Games in one program share
its code and library routines *(code: one `main` dispatches all of them)*.

Code entry points *(code, bank 4)*:

- `main` case 75 at 0x08E2D0 calls **`jumpingboy_main` (0x092633)**, then `menu_draw_battery`, sets
  0x1FED and 0x1FEE (commit flags, [docs/memory-map.md](../../docs/memory-map.md)) and calls `wait_frames` (0x03FFB8) with argument 1: game logic runs every frame.
- The twin case 175 at 0x08E2E1 runs no game; it reads the return catalog from [0x215B] and calls
  `exit_to_catalog` ([docs/menu.md](../../docs/menu.md)).

## Gameplay

*(observed)*

- HUD: the boy's head with **×3** lives and a blue diamond icon at the top left, **SCORE** below
  it, **TIME 060** counting down in the middle and a coin counter **00/33** at the top right.
- The level starts with a blue spring-board at the bottom left. Grass ledges hold rows of gold
  and silver coins, diamonds and an item box marked with a letter. A purple carnivorous plant
  sits on one ledge, and a fish leaps out of the water.
- A life was lost at about frame 850 (×3 → ×2) and the clock carried on without resetting.
- From about frame 2200 the screen scrolled to the right, showing white fences and springs.
  By frame 2500 the counters showed **SCORE 0530** and **19/33** coins, and lives ×1.
- The clock ran at real time: 060 at frame 100, 051 at 700, 041 at 1300.
- The end of the level and the time-out were not reached.

the [Denver GMP-270C games overview](https://cdn-reichelt.de/documents/datenblatt/E910/DENVER_GMP-270_GAMES.pdf) (a PDF on cdn-reichelt.de for another handheld that carries the same game titles) gives the D-pad to move and A to jump, with the aim of collecting what the scene asks
for by jumping.

## Controls

| Button | Action |
|--------|--------|
| Left / Right | walk *(observed)* |
| A | jump *(inferred from the Denver overview and from jumps seen during A presses)* |
| B, Up, Down | not determined |
| Back | the shared "paused" box *(observed)* |

## Screens and modes

Play starts at once after a short fade *(observed)*. No title, level-clear or game-over screen
was reached.

## Graphics

*(observed)* A pale sky with clouds over green fields, thick grass ledges with soil edges, a
blue river at the bottom, white picket fences; small cartoon sprites.

## Sound

*(observed with `MYAC_SPU_TRACE=1`)* 117–164 sample starts per 300 frames to frame 2400. Most
started waves: 0x18782D, 0x16ACE9, 0x16ABD7.

## Unused content

None found; not searched.

## Notes for ports

- Logic every frame (wait argument 1).

## Open questions

- Is 33 coins the level goal, and what does the letter box give?
- What happens at TIME 000?

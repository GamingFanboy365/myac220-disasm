# Rescue Pets

Markers used below: *(observed)* = seen in `myac220emu` with the user's own dump; *(code)* = read
from the disassembly, with CPU addresses in the bank named; *(inferred)* = a conclusion not
checked directly.

## Overview

| | |
|---|---|
| Catalog number | 78 |
| Program ID | 0x42 |
| Flash bank | 4 |
| Menu path | Mini Game → ACTION, entry 8 of 32 ([docs/game-list.md](../../docs/game-list.md)) |
| Settings screen | none |
| Start the game directly | `myac220emu ROM -c 78` |

A catching game: a boy on a skateboard holds a stretcher over his head and bounces pets that
jump from a big tree across the screen to a landing spot on the right *(observed)*.

Program 0x42 is shared with 10 other games: [Swim](024-swim.md), [Balloon Boy](070-balloon-boy.md), [Crazy Fighter](071-crazy-fighter.md), Build Road, Castle Smasher, Escape The Trap, [Jumping Boy](075-jumping-boy.md), [Motorboat](076-motorboat.md), Puzzle Connection, Transmover. Games in one program share
its code and library routines *(code: one `main` dispatches all of them)*.

Code entry points *(code, bank 4)*:

- `main` case 78 at 0x08E318 calls **`rescuepets_main` (0x06A42E)**, then `menu_draw_battery`, sets
  0x1FEE (commit flags, [docs/memory-map.md](../../docs/memory-map.md)) and calls `wait_frames` (0x03FFB8) with argument 2: game logic runs every second frame (30 times a second).
- The twin case 178 at 0x08E326 runs no game; it reads the return catalog from [0x215B] and calls
  `exit_to_catalog` ([docs/menu.md](../../docs/menu.md)).

## Gameplay

*(observed)*

- "LEVEL 1". HUD: a heart with **×3** at the top left, a score **00000** and a clock **02:00**
  at the top right, and **GOAL 2000** at the bottom left.
- Hamsters, cats and other small animals drop in from the left and from the tree. A pet that lands
  on the stretcher bounces off to the right; one that reaches the pile at the bottom right is
  saved.
- Each saved pet gave **100** points (00100 at frame 500, 00200 at frame 700).
- A pet that falls to the ground costs a heart. The hearts went 3 → 0 by frame 1300 and "GAME
  OVER" followed at frame 1400; the game then left to the menu (frame 1435, `-c 78`).
- The clock counts down at about real time (02:00 at frame 200, 01:43 at frame 1300).
- Reaching the goal of 2 000 points was not tried.

the [Denver GMP-270C games overview](https://cdn-reichelt.de/documents/datenblatt/E910/DENVER_GMP-270_GAMES.pdf) (a PDF on cdn-reichelt.de for another handheld that carries the same game titles) gives Left/Right to move and describes catching pets that jump from a roof with a
stretcher and bouncing them several times into an ambulance.

## Controls

| Button | Action |
|--------|--------|
| Left / Right | move the boy *(observed)* |
| A, B, Up, Down | not determined (no visible effect in the generic run) |
| Back | the shared "paused" box *(observed)* |

## Screens and modes

LEVEL 1 → play → GAME OVER → menu *(observed)*.

## Graphics

*(observed)* A forest scene with a huge old tree, a sky band at the top, a stone wall at the
left, grass at the bottom and a yellow pile at the bottom right; small cartoon pets.

## Sound

*(observed with `MYAC_SPU_TRACE=1`)* 96–121 sample starts per 300 frames while the game ran.
Most started waves: 0x17A6A3, 0x18782D, 0x1874C7.

## Unused content

None found; not searched.

## Notes for ports

- Logic every second frame (wait argument 2).
- After GAME OVER the game exits on its own.

## Open questions

- What happens on reaching GOAL 2000 before the clock runs out (next level?).

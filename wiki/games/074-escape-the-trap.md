# Escape The Trap (ESCAPE THE TRAP)

Markers used below: *(observed)* = seen in `myac220emu` with the user's own dump; *(code)* = read
from the disassembly, with CPU addresses in the bank named; *(inferred)* = a conclusion not
checked directly.

## Overview

| | |
|---|---|
| Catalog number | 74 |
| Program ID | 0x42 |
| Flash bank | 4 |
| Menu path | Mini Game → TABLE, entry 12 of 27 ([docs/game-list.md](../../docs/game-list.md#mini-game--table)) |
| Settings screen | none |
| Start the game directly | `myac220emu ROM -c 74` |

A stone pit with a small bear at the bottom: a monkey on the rim drops stone pieces into the pit, and
the bear has to dodge them and climb out over the pile *(observed; the climbing aim is from the Denver
list)*.

Program 0x42 is shared with 10 other games: [Swim](024-swim.md), [Balloon Boy](070-balloon-boy.md), [Crazy Fighter](071-crazy-fighter.md), [Build Road](072-build-road.md), [Castle Smasher](073-castle-smasher.md), [Jumping Boy](075-jumping-boy.md), [Motorboat](076-motorboat.md), [Puzzle Connection](077-puzzle-connection.md), [Rescue Pets](078-rescue-pets.md), [Transmover](079-transmover.md). Games in one program share
its code and library routines *(code: one `main` dispatches all of them)*.

Code entry points *(code, bank 4)*:

- `main` case 74 at 0x08E2BA calls **`escapethetrap_main` (0x0897B3)**, then `menu_draw_battery`, sets
  0x1FEE (commit flags, [docs/memory-map.md](../../docs/memory-map.md)) and calls `wait_frames` (0x03FFB8) with argument 1: game logic runs every frame (60 times a second).
- The twin case 174 at 0x08E2C8 runs no game; it reads the return catalog from [0x215B] and calls
  `exit_to_catalog` ([docs/menu.md](../../docs/menu.md)).

## Gameplay

*(observed)*

- "LEVEL 1". HUD: **LEVEL 01** (top left), **SCORE 0000** (top right).
- A monkey walks along the top edge carrying stone pieces of several shapes (L, bar, small blocks) and
  drops them; they fall and stay where they land. The score rose in steps (0030, 0050) as pieces landed.
- The bear walks left and right along the bottom.
- With no input the bear was hit and "GAME OVER!" showed at about frame 500; the game then went back
  to the main menu by itself (frame 700). In the generic run the same happened at about frame 900; the
  A presses that followed then started Tennis from the main menu.
- The [Denver GMP-270C games overview](https://cdn-reichelt.de/documents/datenblatt/E910/DENVER_GMP-270_GAMES.pdf) (a PDF on cdn-reichelt.de for another handheld that carries the same game titles) gives Left/Right to move; it says to use the dropped stones to build a mound and get out,
  without being hit.

## Controls

| Button | Action |
|--------|--------|
| Left / Right | walk *(observed)* |
| A, B, Up, Down | no effect seen *(observed)* |
| Back (port C bit 11) | the shared "paused" box with resume / exit; Back at frame 800 opened it and A at 870 resumed play *(observed)* |

## Screens and modes

LEVEL 1 → play → GAME OVER! → main menu *(observed)*.

## Graphics

*(observed)* A pit of dark wet stones framed by light boulders, jungle leaves above; small bear and monkey sprites; sandy stone pieces.

## Sound

*(observed with `MYAC_SPU_TRACE=1`, `-c 74 -f 2400`, no input)* Sample starts per 300 frames: 177, 118, 66, 98, 101, 115, 131, 117;
31 distinct waves; most started: 0x18FED2, 0x16F781, 0x16FA85. The counts after about frame 700 are the main menu. No drop-out.

## Unused content

None found; not searched.

## Notes for ports

- Logic every frame (wait argument 1) *(code)*.

## Open questions

- Can the bear climb or jump at all (no key found)?
- How the score is earned.

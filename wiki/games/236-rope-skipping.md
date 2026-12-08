# Rope Skipping

Markers used below: *(observed)* = seen in `myac220emu` with the user's own dump; *(code)* = read
from the disassembly, with CPU addresses in the bank named; *(inferred)* = a conclusion not
checked directly.

## Overview

| | |
|---|---|
| Catalog number | 236 |
| Program ID | 0x23 |
| Flash bank | 2 |
| Menu path | Mini Game → ACTION, entry 15 of 32 ([docs/game-list.md](../../docs/game-list.md)) |
| Settings screen | none |
| Start the game directly | `myac220emu ROM -c 236` |

A timing game: two boys turn a long rope and the player makes the girl between them jump it
*(observed)*.

Program 0x23 is shared with 10 other games: [Spring Mice](235-spring-mice.md), Link Water Pipe, Classic Tangram, Brain Age Test, Block Construction, Fruit Family, [Flag Match](242-flag-match.md), Wonderful Pompon, [Trampoline](253-trampoline.md), [Fishing](254-fishing.md). Games in one program share
its code and library routines *(code: one `main` dispatches all of them)*.

Code entry points *(code, bank 2)*:

- `main` case 236 at 0x0802EA calls **`ropeskipping_main` (0x085CF2)**, then `menu_draw_battery`, sets
  0x1FEE (commit flags, [docs/memory-map.md](../../docs/memory-map.md)) and calls `wait_frames` (0x085C3C) with argument 2: game logic runs every second frame (30 times a second).
- The twin case 336 at 0x0802F8 runs no game; it reads the return catalog from [0x215B] and calls
  `exit_to_catalog` ([docs/menu.md](../../docs/menu.md)).

## Gameplay

*(observed)*

- A parchment scroll at the top shows a money-bag icon, **RECORDS 0000** and **GOAL 0015**.
  Five small girl icons at the bottom right are the tries.
- "READY ?", then "GO!". A large counter above the girl counts successful jumps (0, 1, 2, 3).
- The rope speed changes; the game says so with "SLOWER!" (seen at frames 600–700).
- When the rope catches the girl she falls (frame 800) and a try is lost.
- In the generic run the count reached 3 while A was being pressed, the tries ran out and "GAME
  OVER" appeared at frame 1600; the game then left to the menu (frame 1682, `-c 236`).

the [Denver GMP-270C games overview](https://cdn-reichelt.de/documents/datenblatt/E910/DENVER_GMP-270_GAMES.pdf) (a PDF on cdn-reichelt.de for another handheld that carries the same game titles) gives A to jump and describes watching the changing rope speed and timing the jumps.

## Controls

| Button | Action |
|--------|--------|
| A | jump *(observed: the counter rose during A presses)* |
| Back | the shared "paused" box *(observed)* |

## Screens and modes

READY ? → GO! → play → GAME OVER → menu *(observed)*. The goal of 15 jumps was not reached, so
what follows it was not seen.

## Graphics

*(observed)* A forest clearing with giant red-capped mushrooms and clover leaves; three large
character sprites; yellow outlined text.

## Sound

*(observed with `MYAC_SPU_TRACE=1`)* 76–112 sample starts per 300 frames while the game ran.
Most started waves: 0x149CDB, 0x150DD1, 0x14DC5F.

## Unused content

None found by the dead-code/table scan ([tools/find_unused.py](../../tools/find_unused.py), 2026-12-08). A "FASTER" message is likely but was not seen *(inferred)*.

## Notes for ports

- Logic every second frame (wait argument 2).

### Code map

*(code, bank 2)* Only the handler `ropeskipping_main` (0x085CF2) is named so far; the symbol file has no routine
or RAM notes for this game yet.

## Open questions

- What happens on reaching GOAL 15 (next level, faster rope)? How is RECORDS kept?

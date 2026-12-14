# Herculean Guy (HERCULEAN GUY)

Markers used below: *(observed)* = seen in `myac220emu` with the user's own dump; *(code)* = read
from the disassembly, with CPU addresses in the bank named; *(inferred)* = a conclusion not
checked directly.

## Overview

| | |
|---|---|
| Catalog number | 98 |
| Program ID | 0x11 |
| Flash bank | 1 |
| Menu path | Mini Game → TABLE, entry 14 of 27 ([docs/game-list.md](../../docs/game-list.md#mini-game--table)) |
| Settings screen | none |
| Start the game directly | `myac220emu ROM -c 98` |

A block-pushing maze game seen from above: a small character in a green helmet walks a floor of blocks
while armed soldiers patrol it *(observed)*. The Denver list describes pushing stones to clear the
enemies, the scheme of Sega's Pengo (1982), where blocks are slid into enemies (checked with a web search:
[Wikipedia, "Pengo (video game)"](https://en.wikipedia.org/wiki/Pengo_(video_game))); no link between
the two was checked.

Program 0x11 is shared with 10 other games: [Rally](041-rally.md), [GT Racing](042-gt-racing.md), [Pair Match](043-pair-match.md), [Jumping Mary](044-jumping-mary.md), [Brick Blaster](050-brick-blaster.md), [Gather Eggs](052-gather-eggs.md), [Elvish Boy](250-elvish-boy.md), [Forest Adventure](251-forest-adventure.md), [Japanese Sumo](260-japanese-sumo.md), [Paper Planes](261-paper-planes.md). Games in one program share
its code and library routines *(code: one `main` dispatches all of them)*.

Code entry points *(code, bank 1)*:

- `main` case 98 at 0x0C3D61 calls **`herculeanguy_main` (0x054194)**, then `menu_draw_battery`, sets
  0x1FEE (commit flags, [docs/memory-map.md](../../docs/memory-map.md)) and calls `wait_frames` (0x0CB886) with argument 2: game logic runs every second frame (30 times a second).
- The twin case 198 at 0x0C3D6F runs no game; it reads the return catalog from [0x215B] and calls
  `exit_to_catalog` ([docs/menu.md](../../docs/menu.md)).

## Gameplay

*(observed)*

- HUD: a helmet icon with **LIFE = 3**, **LEVEL 1**, **SCORE 00000** across the top.
- The floor is a grid of light tiles with walls and loose blocks in blue and teal. Soldiers with guns and
  small round objects (mines or drones) move around the floor.
- After the character walked left and A was pressed (frame 400), a teal block next to him was next seen at
  the left wall, so A pushes a block and it slides until it stops *(inferred from two frames)*.
- No life was lost and the score stayed 00000 in 900 frames of the scripted runs.
- The [Denver GMP-270C games overview](https://cdn-reichelt.de/documents/datenblatt/E910/DENVER_GMP-270_GAMES.pdf) (a PDF on cdn-reichelt.de for another handheld that carries the same game titles) gives the D-pad to move and A to push a stone; the goal is to eliminate all the enemies.

## Controls

| Button | Action |
|--------|--------|
| D-pad | walk *(observed)* |
| A | push the block in front *(observed once)* |
| B | no effect seen *(observed)* |
| Back (port C bit 11) | the shared "paused" box with resume / exit; Back at frame 800 opened it and A at 870 resumed play *(observed)* |

## Screens and modes

Play starts at once *(observed)*. Level clear and game over were not reached.

## Graphics

*(observed)* Industrial floor: pale blue tiles, hazard-striped border, blocks drawn as metal crates; small soldier sprites.

## Sound

*(observed with `MYAC_SPU_TRACE=1`, `-c 98 -f 2400`, no input)* Sample starts per 300 frames: 92, 102, 103, 98, 130, 111, 117, 106;
17 distinct waves; most started: 0x1C4721, 0x1E0DB5, 0x1C4A57. The starts never stop, so the music keeps going through the run (no drop-out).

## Unused content

None found by the dead-code/table scan ([tools/find_unused.py](../../tools/find_unused.py), 2026-12-08).

## Notes for ports

- Logic every second frame (wait argument 2) *(code)*.

### Code map

*(code, bank 1)* `herculeanguy_main` (0x054194) is the per-frame handler; `herculeanguy_init`
(0x05411F) runs on entry (music 0x08); `herculeanguy_screen_transitions` (0x0540A6) handles
screen states 0–3; `herculeanguy_read_keys` (0x050401) reads A, B and the D-pad into 0x1BB6 only
while [0x1650] = 0 (the test is `herculeanguy_input_allowed` 0x05143E, which nine game routines
also call first, so they too pause while [0x1650] is set); palettes depend on [0x165E] (`herculeanguy_load_palettes` 0x0503B8). Game
routines have not been named.

## Open questions

- Does a pushed block crush soldiers, and what do the round objects do?

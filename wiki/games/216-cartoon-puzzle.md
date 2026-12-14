# Cartoon Puzzle (CARTOON PUZZLE)

Markers used below: *(observed)* = seen in `myac220emu` with the user's own dump; *(code)* = read
from the disassembly, with CPU addresses in the bank named; *(inferred)* = a conclusion not
checked directly.

## Overview

| | |
|---|---|
| Catalog number | 216 |
| Program ID | 0x41 |
| Flash bank | 4 |
| Menu path | Mini Game → TABLE, entry 15 of 27 ([docs/game-list.md](../../docs/game-list.md#mini-game--table)) |
| Settings screen | none |
| Start the game directly | `myac220emu ROM -c 216` |

A picture puzzle: a photo cut into a 3 × 3 grid of tiles is shuffled, and the player swaps tiles back
into place before the clock runs out *(observed; the swap rule is inferred)*.

Program 0x41 is shared with 16 other games: [Cake Party](215-cake-party.md), [Good Fisherman](218-good-fisherman.md), [Jumping Eggs](219-jumping-eggs.md), [Motocross](220-motocross.md), [Open Gold Box](221-open-gold-box.md), [Seize Jewelry](222-seize-jewelry.md), [Super Brick](223-super-brick.md), [X Training](224-x-training.md), [Super Porter](225-super-porter.md), [Gas Station](226-gas-station.md), [Super Pizza](227-super-pizza.md), [Dodgeball](228-dodgeball.md), [Greedy Girl](229-greedy-girl.md), [Panda Labyrinth](230-panda-labyrinth.md), [Beach Volleyball](231-beach-volleyball.md), [Cake Store](232-cake-store.md). Games in one program share
its code and library routines *(code: one `main` dispatches all of them)*.

Code entry points *(code, bank 4)*:

- `main` case 216 at 0x08E35A calls **`cartoonpuzzle_main` (0x07B5AE)**, then `menu_draw_battery`, sets
  0x1FEE (commit flags, [docs/memory-map.md](../../docs/memory-map.md)) and calls `wait_frames` (0x03FFB8) with argument 2: game logic runs every second frame (30 times a second).
- The twin case 316 at 0x08E368 runs no game; it reads the return catalog from [0x215B] and calls
  `exit_to_catalog` ([docs/menu.md](../../docs/menu.md)).

## Gameplay

*(observed)*

- The level-1 picture is a photo of a panda among bamboo. The board fills the left two thirds; at the
  right: **level 1**, **score** (four digit boxes), a clock **4:00** counting down, and a **picture**
  preview of the whole photo.
- "START!". A white glove cursor moves over the tiles and lightens the one under it. After an A press a
  tile was framed in red; the tiles later changed places, so a second A swaps the two *(inferred)*.
- The clock ran at about real time (4:00 at frame 200, 3:40 at frame 1 499 with a 70-frame pause).
- The [Denver GMP-270C games overview](https://cdn-reichelt.de/documents/datenblatt/E910/DENVER_GMP-270_GAMES.pdf) (a PDF on cdn-reichelt.de for another handheld that carries the same game titles) gives the D-pad and A; it says the pictures are generated at random.

*(code, bank 4, tenth pass)*

- **20 levels**: levels 1–10 have 9 pieces and 240 s (the observed 4:00), levels 11–20 16 pieces
  and 480 s (`cartoonpuzzle_start_level` 0x07A7EA). After level 20 comes the final message 0x66
  (`cartoonpuzzle_draw_pieces` 0x07B245).
- **Ten pictures** (a palette switch on 0–9, `cartoonpuzzle_load_picture_palette` 0x092225); the
  picture and shuffle use rand (`cartoonpuzzle_choose_picture` 0x07A70D), so they change between
  plays.

## Controls

| Button | Action |
|--------|--------|
| D-pad | move the cursor *(observed)* |
| A | select a tile (red frame) *(observed)*; swap with a second press *(inferred)* |
| B | no effect seen *(observed)* |
| Back (port C bit 11) | the shared "paused" box with resume / exit; Back at frame 800 opened it and A at 870 resumed play *(observed)* |

## Screens and modes

START! → play *(observed)*. Solving and time-out were not reached.

## Graphics

*(observed)* Bright cartoon frame of leaves and sky around the board; photographic picture tiles; pixel-font HUD.

## Sound

*(observed with `MYAC_SPU_TRACE=1`, `-c 216 -f 2400`, no input)* Sample starts per 300 frames: 70, 75, 80, 84, 80, 73, 79, 76;
17 distinct waves; most started: 0x163B5D, 0x18782D, 0x1874C7. The starts never stop, so the music keeps going through the run (no drop-out).

## Unused content

None found by the dead-code/table scan ([tools/find_unused.py](../../tools/find_unused.py), 2026-12-08).

## Notes for ports

- Logic every second frame (wait argument 2) *(code)*.

### Code map

*(code, bank 4; Gold Miner template)* `cartoonpuzzle_main` (0x07B5AE) is the per-frame handler;
`cartoonpuzzle_init` (0x07A65C) runs on entry (music 1); `cartoonpuzzle_play_frame` (0x07B59A) is
state 0 of [0x1601]; `cartoonpuzzle_update_message` (0x07B34F) shows the level and result banners
(sfx 2/4) and then goes on to the next level or ends the game. The puzzle routines have not been
named.

*(code, tenth pass)*

| Routine or RAM | Address | Role |
|---|---|---|
| `cartoonpuzzle_start_level` / `cartoonpuzzle_choose_picture` / `cartoonpuzzle_load_picture_palette` | 0x07A7EA / 0x07A70D / 0x092225 | pieces and time by level / random picture / ten palettes |

## Open questions

- (Answered: ten pictures, chosen and shuffled with rand, so they change between plays *(code)*.)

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

### Rules

*(code, bank 1, sixth pass)*

- **Grid.** Each level has a header of 14 words from the table at 0xA1D2 (grid origin, columns,
  rows, its blocks, map and enemies). The map at 0x1606 keeps one nibble per cell: bit 2 a block,
  bit 3 an enemy, bits 0–1 from the level data (walls, *inferred*).
- **Walking.** A direction walks one cell if it is free, in 16 steps, or 8 with the speed item
  (`herculeanguy_player_control` 0x051B26).
- **Pushing.** A pushes the block in the cell the hero faces (sfx 0x17). If the cell behind the
  block is inside the grid and empty, the block **slides 8 pixels a frame** and stops before the
  first cell that is not empty. If the cell behind it is blocked, the block **breaks** instead:
  +50 points, a dust burst, sfx 0x2B (`herculeanguy_player_push` 0x051A97,
  `herculeanguy_block_break` 0x051A3D). This confirms the slide seen in play.
- **Crushing.** Live enemies within 15 pixels of a sliding block are carried along with it and
  are killed when it stops: **+1000 each**, one sfx 0x2B (`herculeanguy_block_catch_enemies`
  0x0521A2, `herculeanguy_kill_caught_enemies` 0x0522E4, `herculeanguy_enemy_kill` 0x0522A4).
- **Items.** When a dying enemy's animation ends it drops an item half the time (rand(100) < 50),
  but only while other enemies are still alive; the item is rand(4) and vanishes after 600 frames,
  blinking at the end (`herculeanguy_enemies_state_update` 0x05180E). Picking one up
  (`herculeanguy_player_collect_items` 0x051F83):

  | Item | Effect |
  |---|---|
  | 0 | one life more (sfx 0x2C) |
  | 1 | 2000 points |
  | 2 | speed for 200 frames: a cell in 8 steps instead of 16 |
  | 3 | for 180 frames touching an enemy kills it (sfx 0x2A); an overlay is drawn over the hero |

- **Enemies** chase the hero when within 5 cells (|dx| + |dy|) or in their chase mode, else
  wander toward random targets 4–7 cells away; they take 20 frames per cell
  (`herculeanguy_enemy_choose_step` 0x052FD2, `herculeanguy_enemy_mode_tick` 0x051009).
- **Lives.** Touching an enemy (within 8 pixels) costs a life (sfx 0x18) unless item 3 is active;
  the level then restarts. Lives start at 3 and are kept within 0–9 (`herculeanguy_add_lives`
  0x050E06); at 0 the game is over.
- **Levels.** A level is won when no enemy is alive or dying. There are **8 levels**; after the
  eighth a final message is shown and the game leaves (`herculeanguy_check_level_end` 0x052488,
  `herculeanguy_message_update` 0x053DFD). The look (palettes, background, enemy graphics) changes
  at levels 1–3, 4–6 and 7–8 (`herculeanguy_level_theme` 0x050397).
- **Score** is 32-bit and capped at 99999; points rise from the spot as pop-ups
  (`herculeanguy_add_score` 0x05125A).

## Controls

| Button | Action |
|--------|--------|
| D-pad | walk *(observed)* |
| A | push the block in front: it slides, or breaks if the cell behind it is blocked *(observed once; code)* |
| B | no effect seen *(observed)* |
| Back (port C bit 11) | the shared "paused" box with resume / exit; Back at frame 800 opened it and A at 870 resumed play *(observed)* |

## Screens and modes

Play starts at once *(observed)*. Level clear and game over were not reached. In code a message
[0x1650] runs over the play field while play is frozen: 2 next level, 3 life lost (the level
restarts), 4 all eight levels done and 5 game over (both leave, [0x1601] = 3)
*(code, `herculeanguy_message_update` 0x053DFD)*.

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
also call first, so they too pause while [0x1650] is set); palettes depend on [0x165E] (`herculeanguy_load_palettes` 0x0503B8).
All objects sit on one draw list ([0x1BB5]) kept sorted by y.

| Routine or RAM | Address | Role |
|---|---|---|
| `herculeanguy_level_setup` | 0x051457 | header, map, blocks, enemies, hero |
| `herculeanguy_level_theme` | 0x050397 | 0 for levels 0–2, 1 for 3–5, 2 above |
| `herculeanguy_player_control` / `herculeanguy_player_move` | 0x051B26 / 0x0520E8 | walk, push; item pick-up |
| `herculeanguy_player_push` / `herculeanguy_block_break` | 0x051A97 / 0x051A3D | slide or break (+50) |
| `herculeanguy_blocks_update` | 0x052350 | sliding blocks; stop and kill the carried enemies |
| `herculeanguy_block_catch_enemies` / `herculeanguy_kill_caught_enemies` / `herculeanguy_enemy_kill` | 0x0521A2 / 0x0522E4 / 0x0522A4 | +1000 per crushed enemy |
| `herculeanguy_enemies_state_update` | 0x05180E | dying enemies drop items; items vanish after 600 frames |
| `herculeanguy_player_collect_items` | 0x051F83 | the four items |
| `herculeanguy_enemies_ai` / `herculeanguy_enemy_choose_step` | 0x052994 / 0x052FD2 | chase or wander |
| `herculeanguy_check_level_end` | 0x052488 | level won, enemy contact |
| `herculeanguy_message_start` / `herculeanguy_message_update` | 0x053D85 / 0x053DFD | messages 1–5 |
| `herculeanguy_add_score` / `herculeanguy_add_lives` | 0x05125A / 0x050E06 | score (max 99999) / lives (0–9) |
| `herculeanguy_draw_hud` | 0x05384F | LIFE, LEVEL, SCORE |
| [0x165F] / [0x1660] / [0x1661]–[0x1662] | RAM | lives / level 0–7 / score |
| 0x1663 | RAM | hero record (+6 action, +0x16 item, +0x17 its timer) |
| 0x168B / 0x1A10 | RAM | blocks / enemies |

## Open questions

- Which of the moving sprites are enemy kinds and which are dropped items (the round objects
  seen in play)?
- (Answered: a pushed block carries the enemies it passes and kills them when it stops, +1000
  each *(code)*.)

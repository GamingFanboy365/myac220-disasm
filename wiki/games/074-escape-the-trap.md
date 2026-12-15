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
- *(tenth pass)* The bear climbs the settled pieces by itself when it walks into them; there is no
  climb key (`escapethetrap_move_bear` 0x033BD1, against the block grid 0x1606) *(code)*. Once its
  y is up to 0x5D it has escaped: play sub-state [0x1604] = 2 (`escapethetrap_draw_bear` 0x030000;
  that this clears the stage is *inferred*). *(observed)* In `-c 74` runs with only Left and Right
  held in turn, the bear's y [0x1680] went 0xDD → 0xCD → 0xBD (one 16-pixel step at a time,
  written from 0x033FB6 and 0x03405D inside `escapethetrap_move_bear`) and back down; with no
  input it stayed at 0xDD. The monkey picks each piece's shape with rand(0x64) by probability
  bands (`escapethetrap_new_piece` 0x030192) *(code)*.
- *(Eleventh pass, code.)* **Bomb.** Piece kind 0x31 is a bomb: when it lands it disappears and
  explodes (a 5-frame blast, `escapethetrap_draw_blast` 0x030134, sfx 0x61), clears the eight
  grid cells around it and crushes the bear if he is in one (action 4, sfx 0x52)
  (`escapethetrap_bomb_blast` 0x032D96). Damaged pieces are reshaped, or removed when no cell is
  left (`escapethetrap_reshape_piece` 0x03302D), and settled pieces above that can now move fall
  again (`escapethetrap_drop_loose_pieces` 0x032C45).
- *(Eleventh pass, code.)* A falling piece over the bear hits him (action 3, sfx 0x52) and, if it
  comes down to his head, crushes him (action 4) (`escapethetrap_check_bear_hit` 0x03425A). The
  bear cannot walk into a falling piece right beside him (`escapethetrap_check_side_blocks`
  0x034562).
- With no input the bear was hit and "GAME OVER!" showed at about frame 500; the game then went back
  to the main menu by itself (frame 700). In the generic run the same happened at about frame 900; the
  A presses that followed then started Tennis from the main menu.
- The [Denver GMP-270C games overview](https://cdn-reichelt.de/documents/datenblatt/E910/DENVER_GMP-270_GAMES.pdf) (a PDF on cdn-reichelt.de for another handheld that carries the same game titles) gives Left/Right to move; it says to use the dropped stones to build a mound and get out,
  without being hit.

## Controls

| Button | Action |
|--------|--------|
| Left / Right | walk; walking into settled pieces climbs them *(observed, code)* |
| A, B, Up, Down | no effect seen *(observed)* |
| Back (port C bit 11) | the shared "paused" box with resume / exit; Back at frame 800 opened it and A at 870 resumed play *(observed)* |

## Screens and modes

LEVEL 1 → play → GAME OVER! → main menu *(observed)*. In code there are **4 stages**, each ending in
a clear sign, and an all-clear sign after the fourth; the game is also over when the top row of
the block grid fills up (`escapethetrap_check_top_row` 0x03453A) *(code, bank 4)*.

## Graphics

*(observed)* A pit of dark wet stones framed by light boulders, jungle leaves above; small bear and monkey sprites; sandy stone pieces.

## Sound

*(observed with `MYAC_SPU_TRACE=1`, `-c 74 -f 2400`, no input)* Sample starts per 300 frames: 177, 118, 66, 98, 101, 115, 131, 117;
31 distinct waves; most started: 0x18FED2, 0x16F781, 0x16FA85. The counts after about frame 700 are the main menu. No drop-out.

## Unused content

None found by the dead-code/table scan ([tools/find_unused.py](../../tools/find_unused.py), 2026-12-08).

## Notes for ports

- Logic every frame (wait argument 1) *(code)*.

### Code map

*(code, bank 4)*

| Routine or RAM | Address | Role |
|---|---|---|
| `escapethetrap_main` / `escapethetrap_init` | 0x0897B3 / 0x0898A9 | per-frame handler / set-up on entry |
| `escapethetrap_states` | 0x089D94 | state switch on [0x1600] |
| `escapethetrap_setup` / `escapethetrap_draw_stage_banner` | 0x089918 / 0x089BB4 | state 0 / stage sign |
| `escapethetrap_player_input` | 0x089DE7 | Left/Right only; Up, Down, A, B branches empty |
| `escapethetrap_add_score` | 0x0344D2 | +30, +20 or +10 by block kind (max 9 999) |
| `escapethetrap_check_top_row` | 0x03453A | top row full → game over |
| `escapethetrap_state_stage_clear` / `_game_over` / `_all_clear` | 0x089C22 / 0x089C9B / 0x089D1B | states 2, 3, 4 |
| [0x1600] / [0x1604] | RAM | state / play sub-state |
| [0x1602] / [0x1603] | RAM | stage 0–3 / score |
| [0x167E] / [0x167F] / [0x1680] | RAM | bear action (4 crushed) / x / y |
| 0x1606 | RAM | block grid, 12 columns |
| `escapethetrap_move_bear` / `escapethetrap_draw_bear` | 0x033BD1 / 0x030000 | walk and climb on the grid / draw; escaped at y 0x5D |
| `escapethetrap_new_piece` | 0x030192 | next piece shape by rand(0x64) bands |
| `escapethetrap_bomb_blast` / `escapethetrap_draw_blast` | 0x032D96 / 0x030134 | bomb (piece kind 0x31): clears the 8 cells around it / the blast |
| `escapethetrap_reshape_piece` / `escapethetrap_drop_loose_pieces` | 0x03302D / 0x032C45 | damaged pieces / loose pieces fall again |
| `escapethetrap_check_bear_hit` / `escapethetrap_check_side_blocks` | 0x03425A / 0x034562 | falling piece hits or crushes the bear / blocks his walk |

## Open questions

- What clears a stage: the bear climbing up to y 0x5D sets the escaped sub-state *(code)*; a
  stage clear was not reached in the emulator. (An earlier version said the bear cannot climb;
  it has no climb or jump key — the input routine reads Up, Down, A and B but does nothing with
  them (`escapethetrap_player_input` 0x089DE7) — but it climbs pieces by itself *(code,
  observed)*. Points are added per block by kind, +30, +20 or +10 (`escapethetrap_add_score`
  0x0344D2) *(code)*.)

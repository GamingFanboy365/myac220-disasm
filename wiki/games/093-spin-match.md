# Spin Match (SPIN MATCH)

Markers used below: *(observed)* = seen in `myac220emu` with the user's own dump; *(code)* = read
from the disassembly, with CPU addresses in the bank named; *(inferred)* = a conclusion not
checked directly.

## Overview

| | |
|---|---|
| Catalog number | 93 |
| Program ID | 0x13 |
| Flash bank | 1 |
| Menu path | Mini Game → TABLE, entry 13 of 27 ([docs/game-list.md](../../docs/game-list.md#mini-game--table)) |
| Settings screen | none |
| Start the game directly | `myac220emu ROM -c 93` |

A rotation puzzle against the clock: two small grids of white balls are shown side by side, and the
player turns groups of balls in the left grid until it matches the right one *(observed; the matching
aim is from the Denver list)*.

Program 0x13 is shared with 13 other games: [Crossing](084-crossing.md), [Table Football](085-table-football.md), [Archery](086-archery.md), [Color Bead Loops](087-color-bead-loops.md), [Soda Pop](088-soda-pop.md), [Shape Switcher](090-shape-switcher.md), [Crazy Push](091-crazy-push.md), [Maze Of Doors](092-maze-of-doors.md), [Climbing Expert](094-climbing-expert.md), [Follow Me](095-follow-me.md), [On Fire](096-on-fire.md), [Jack Adventure](097-jack-adventure.md), [Magnet Boy](099-magnet-boy.md). Games in one program share
its code and library routines *(code: one `main` dispatches all of them)*.

Code entry points *(code, bank 1)*:

- `main` case 93 at 0x0C3CF3 calls **`spinmatch_main` (0x0B0FD0)**, then `menu_draw_battery`, sets
  0x1FEE (commit flags, [docs/memory-map.md](../../docs/memory-map.md)) and calls `wait_frames` (0x0CB886) with argument 2: game logic runs every second frame (30 times a second).
- The twin case 193 at 0x0C3D01 runs no game; it reads the return catalog from [0x215B] and calls
  `exit_to_catalog` ([docs/menu.md](../../docs/menu.md)).

## Gameplay

*(observed)*

- Banner **LEVEL 1** at the top, "START!". HUD: **TIME 00:30** (bottom left, counting down), **SCORE 0000**
  (bottom right).
- Each grid holds about ten white balls in a 3-wide pattern with gaps. On the left grid four curved marks
  frame a 2 × 2 group; the marks moved to other groups during the scripted run, and the balls inside
  changed places.
- With no input the clock ran from 00:30 at frame 260 to 00:01 at frame 2 000 (about one second per 60
  frames, so real time); then "FAILED!", "GAME OVER" and the main menu (frame 2 300).
- The [Denver GMP-270C games overview](https://cdn-reichelt.de/documents/datenblatt/E910/DENVER_GMP-270_GAMES.pdf) (a PDF on cdn-reichelt.de for another handheld that carries the same game titles) gives the D-pad to move, A to turn the small balls and B to replay; a level is cleared
  when the left shape equals the right one.

## Controls

| Button | Action |
|--------|--------|
| D-pad | move the 2 × 2 selector *(observed)* |
| A | turn the four balls in the selector, per the Denver list; a change after A was seen but not isolated |
| B | replay (restart the level), per the Denver list; not checked |
| Back (port C bit 11) | the shared "paused" box with resume / exit; Back at frame 800 opened it and A at 870 resumed play *(observed)* |

## Screens and modes

LEVEL 1 / START! → play → (time up) FAILED! → GAME OVER → main menu *(observed)*.

*(code, bank 1)* There are **20 levels** ([0x1604], 1–20). Each level's row of the table at 0xDB43
gives the grid width and height, the grid positions and the time limit
(`spinmatch_board_setup` 0x0BC69E). The banner state [0x1608] is 100 level start ("LEVEL n" /
START), 101 level clear (then the next level), 102 all levels clear (then the menu) and 103 time
up (`spinmatch_banner_update` 0x0B0F7D). TIME falls by one each second (30 calls at the 30 Hz
logic); below 10 a warning sfx 0x10 plays each second, and at 0 the time-up sequence shows
FAILED! and GAME OVER and returns to the menu (`spinmatch_timer_tick` 0x0B0298,
`spinmatch_banner_time_up` 0x0B0EB7).

## Graphics

*(observed)* Purple background with wavy bands and ring patterns; white balls on two translucent blue panels; neon-style "LEVEL" banner.

## Sound

*(observed with `MYAC_SPU_TRACE=1`, `-c 93 -f 2400`, no input)* Sample starts per 300 frames: 73, 69, 71, 75, 79, 75, 71, 80;
26 distinct waves; most started: 0x1C18EF, 0x1E5D17, 0x1BA053. The last count (from frame 2 300) is the main menu. No drop-out.

## Unused content

None found by the dead-code/table scan ([tools/find_unused.py](../../tools/find_unused.py), 2026-12-08).

## Notes for ports

- Logic every second frame (wait argument 2) *(code)*.

### Code map

*(code, bank 1)* `spinmatch_main` (0x0B0FD0) is the per-frame handler; `spinmatch_init`
(0x0BCF44) runs on entry (music 0x1D); `spinmatch_play` (0x0B0FB7) is state 0 of [0x1601] (state
1 leaves to the menu); `spinmatch_handle_input` (0x0B08FB) reads the D-pad and A and acts on the
board state 0x1A02–0x1A0C.

| Routine or RAM | Address | Role |
|---|---|---|
| `spinmatch_level_start` / `spinmatch_level_load` | 0x0BD00C / 0x0BC82D | first frame of a level: banner 100, palettes, layers |
| `spinmatch_board_setup` | 0x0BC69E | grid size, positions and time from table 0xDB43 |
| `spinmatch_rotate_group` | 0x0B02EA | turns the 2 × 2 group under the selector |
| `spinmatch_timer_tick` | 0x0B0298 | TIME − 1 per second, warning below 10, time up |
| `spinmatch_banner_update` | 0x0B0F7D | banners 100–103 |
| `spinmatch_draw_hud` | 0x0B0275 | level, time, score |
| [0x1602] / [0x1604] | RAM | time left (s) / level 1–20 |
| [0x1608] / [0x1610] | RAM | banner state / score |
| [0x1616] / [0x1617] | RAM | grid width / height |

## Open questions

- Scoring per level and the time limits and grid sizes of later levels (in the table at 0xDB43;
  not read for this article). (Answered: 20 levels, then an all-clear banner and the menu.)

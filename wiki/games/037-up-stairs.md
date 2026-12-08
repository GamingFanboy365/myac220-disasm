# Up Stairs (UP STAIRS)

Markers used below: *(observed)* = seen in `myac220emu` with the user's own dump; *(code)* = read
from the disassembly, with CPU addresses in the bank named; *(inferred)* = a conclusion not
checked directly.

## Overview

| | |
|---|---|
| Catalog number | 37 |
| Program ID | 0x03 |
| Flash bank | 0 (the menu bank) |
| Menu path | Mini Game → TABLE, entry 5 of 27 ([docs/game-list.md](../../docs/game-list.md#mini-game--table)) |
| Settings screen | none |
| Start the game directly | `myac220emu ROM -c 37` |

A climbing game: a boy runs to and fro on ledges in front of a yellow wall, and the player times charged
jumps to go higher *(observed)*. The scheme matches NS-Tower (Nagi-P Software, 1996), where the hero walks
by himself, a held key sets the jump height, and the tower has conveyors and springs (checked with a web
search: [Macintosh Repository, NS-Tower](https://www.macintoshrepository.org/4547-ns-tower)); no link
between the two was checked. The descending counterpart in this collection is [100 Floor](015-100-floor.md).

Program 0x03 is shared with 9 other games: [Baseball](011-baseball.md), [Super Memory](016-super-memory.md), [Sub Warfare](019-sub-warfare.md), [Bowling](021-bowling.md), [Table Tennis](022-table-tennis.md), [Color Stone](026-color-stone.md), [Darts](027-darts.md), [Basketball](028-basketball.md), [Gobang](035-gobang.md). In bank 0 the menu's own main loop
(0x0A1576) dispatches the menu and all of these games by screen number *(code)*.

Code entry points *(code, bank 0)*:

- The menu's screen dispatcher (table 0x8194, [docs/menu.md](../../docs/menu.md)) sends screen 37 to
  0x0A1882, which calls **`upstairs_main` (0x0A5F47)**, then `menu_draw_battery`, sets 0x1FEE
  (commit flags, [docs/memory-map.md](../../docs/memory-map.md)) and calls `wait_frames` (0x0A6E50) with
  argument 2 (call at 0x0A188B): game logic runs every second frame (30 times a second).
- Screen 137 (the twin) points to 0x0A1890, which runs no game; it copies the return screen
  [0x215B] to [0x2150] and calls `exit_to_catalog`.

## Gameplay

*(observed)*

- HUD: **LIFE** with five hearts (top left), **FLOOR 000** (top right). "START" banner.
- Ledges, some of them grey conveyor belts with arrows, stand at several heights. The boy walks along a
  ledge and turns by himself.
- Holding A drew a small bar over the boy's head; on release (frame 300) he jumped. He caught a pink
  balloon that was rising past and rode it up; the screen scrolled and FLOOR counted 001 → 005 by
  frame 900, then he let go and landed on a ledge.
- No heart was clearly lost in 1 300 frames.
- The [Denver GMP-270C games overview](https://cdn-reichelt.de/documents/datenblatt/E910/DENVER_GMP-270_GAMES.pdf) (a PDF on cdn-reichelt.de for another handheld that carries the same game titles) gives left/right to move and the aim as saving up power for jumps to reach higher levels.

## Controls

| Button | Action |
|--------|--------|
| A | hold to charge, release to jump *(observed)* |
| Left / Right | move the boy, per the Denver list; not isolated here (he walks by himself) |
| B, Up, Down | no effect seen *(observed)* |
| Back (port C bit 11) | the shared "paused" box with resume / exit; Back at frame 800 opened it and A at 870 resumed play *(observed)* |

## Screens and modes

START → play *(observed)*. No game over was reached in play. In code the state [0x1600] is 0 new
game, 1 ready (START animation for 60 frames), 2 play, 3 lost (sound 0x13, 60 frames, fade-out), 4
end screen. Play continues while the counter [0x1613] is above 0; it starts at 10, so two points
per heart *(inferred from the five hearts)*. On the end screen A starts a new game and B returns to
the menu *(code, bank 0, `upstairs_state_new_game` 0x0A5EC7, `upstairs_state_play` 0x0959CD,
`upstairs_state_game_over` 0x0A6E91)*.

## Graphics

*(observed)* A wall of yellow tiles with graffiti, grey pavement at the bottom; metal ledges and conveyors; pink balloons on green strings.

## Sound

*(observed with `MYAC_SPU_TRACE=1`, `-c 37 -f 2400`, no input)* Sample starts per 300 frames: 73, 81, 102, 101, 97, 76, 91, 88;
9 distinct waves; most started: 0x1914B4, 0x16E1AA, 0x191736. The three most started waves are the same as in [100 Floor](015-100-floor.md) (also bank 0), so both probably play the same tune *(inferred)*. No drop-out.

## Unused content

None found by the dead-code/table scan ([tools/find_unused.py](../../tools/find_unused.py), 2026-12-08).

## Notes for ports

- Logic every second frame (wait argument 2) *(code)*.

### Code map

*(code, bank 0)*

| Routine or RAM | Address | Role |
|---|---|---|
| `upstairs_main` | 0x0A5F47 | per-frame handler (screen 37) |
| `upstairs_init` | 0x0A5E10 | fills 0x162C/0x1631 from a ROM table |
| `upstairs_state_new_game` | 0x0A5EC7 | state 0 |
| `upstairs_state_ready` | 0x096372 | state 1 |
| `upstairs_state_play` | 0x0959CD | state 2 |
| `upstairs_state_lost` / `upstairs_state_game_over` | 0x096440 / 0x0A6E91 | states 3 / 4 |
| [0x1600] | RAM | state 0–4 |
| [0x1613] | RAM | life counter, 10 at start; 0 ends the game |

## Open questions

- What takes a heart (falling off the bottom?).
- Do Left/Right steer the boy?

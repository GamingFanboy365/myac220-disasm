# Block Squad (BLOCK SQUAD)

Markers used below: *(observed)* = seen in `myac220emu` with the user's own dump; *(code)* = read
from the disassembly, with CPU addresses in the bank named; *(inferred)* = a conclusion not
checked directly.

## Overview

| | |
|---|---|
| Catalog number | 278 |
| Program ID | 0x31 |
| Flash bank | 3 |
| Menu path | Mini Game → TABLE, entry 25 of 27 ([docs/game-list.md](../../docs/game-list.md#mini-game--table)) |
| Settings screen | none |
| Start the game directly | `myac220emu ROM -c 278` |

A routing puzzle: a small creature walks along a row of stone blocks, and the player places a limited
number of direction arrows to lead it to the goal *(observed screen; the rule is from the Denver list)*.
The Denver list for another handheld has no "Block Squad"; in the same place of its TABLE list (between
Bomb Chain Unlimited and Overmaze, as in this catalog) it lists "Suicide Squad", with the same controls, so
that is probably this game under another name *(inferred)*.

Program 0x31 is shared with 18 other games: [Hell Marksman](269-hell-marksman.md), [Cafeteria](270-cafeteria.md), [IQ Cow](271-iq-cow.md), [Silversphere](272-silversphere.md), [Water Rescue](273-water-rescue.md), [Anti Gravity Robo](274-anti-gravity-robo.md), [Piggy Golf](275-piggy-golf.md), [Heroboy](276-heroboy.md), [Bomb Chain Unlimited](277-bomb-chain-unlimited.md), [Overmaze](279-overmaze.md), [Seven](280-seven.md), [Move Squares](281-move-squares.md), [Four Boxes](282-four-boxes.md), [Airborne Alien](283-airborne-alien.md), [Gliding Apple Girl](284-gliding-apple-girl.md), [Throw the Coins](285-throw-the-coins.md), [Horse Racing](286-horse-racing.md), [Puzzle Ball](287-puzzle-ball.md). Games in one program share
its code and library routines *(code: one `main` dispatches all of them)*.

Code entry points *(code, bank 3)*:

- `main` case 278 at 0x0B3C0D calls **`blocksquad_main` (0x07F5CF)**, then `menu_draw_battery`, sets
  0x1FEE (commit flags, [docs/memory-map.md](../../docs/memory-map.md)) and calls `wait_frames` (0x0AFF98) with argument 2: game logic runs every second frame (30 times a second).
- The twin case 378 at 0x0B3C1B runs no game; it reads the return catalog from [0x2161] and calls
  `exit_to_catalog` ([docs/menu.md](../../docs/menu.md)).

## Gameplay

*(observed)*

- HUD along the bottom: **LEVEL 1**, four arrow buttons with counts (Up 1, Down 1, Right 1, Left 0) and a
  round red button at the right.
- A row of stone blocks crosses the screen with a gap that holds a red rope bridge. A small brown animal
  stands on the right; a yellow figure stands at the far left. Two red corner marks float above, and
  yellow arrows blink at three places (hints *(inferred)*).
- A white hand cursor moves with the D-pad. Nothing was placed and nothing walked in the scripted runs.
- *(code, bank 3, ninth pass)* **Arrows guide the walker.** The walker turns to an arrow's
  direction when it walks into it (sfx 0x1C), and reaching the exit (a kind-1 object ahead of it)
  ends the level (`blocksquad_walker_meet_objects` 0x07E1DA). Arrows are placed from the HUD
  buttons: A on a button picks an arrow kind, and the arrow is made at the board cell
  (`blocksquad_place_arrow` 0x07E911, called from `blocksquad_cursor_click` 0x07E978). A cell can
  take an arrow only if it is on the board, not a wall and empty (`blocksquad_cell_free`
  0x07F099). `blocksquad_take_back_arrows` (0x07E82F) removes every placed arrow and gives it back
  to its button (called from `blocksquad_update_buttons` 0x07E872; which input triggers it was not
  followed).
- The [Denver GMP-270C games overview](https://cdn-reichelt.de/documents/datenblatt/E910/DENVER_GMP-270_GAMES.pdf) (a PDF on cdn-reichelt.de for another handheld that carries the same game titles) gives the D-pad to move and A to set the direction of an arrow; the text says Peter has lost
  his rabbit and the arrows must show the way to it.

## Controls

| Button | Action |
|--------|--------|
| D-pad | move the cursor *(observed)* |
| A | set an arrow, per the Denver list; not achieved here |
| B | no effect seen *(observed)* |
| Back (port C bit 11) | the shared "paused" box with resume / exit; Back at frame 800 opened it and A at 870 resumed play *(observed)* |

## Screens and modes

LEVEL 1 → play *(observed)*. A solved level was not reached.

*(code, bank 3)* There are **8 levels**: `blocksquad_load_level_data` (0x07D411) jumps through an
8-entry table at 0xABA2 to one loader per level, each pointing the level header 0x164D at that
level's tables. When the walker reaches a cell (`blocksquad_walker_check_cell` 0x07DF8E), a hazard
(kind 2 or 3) gives message 3 (retry the level), and the goal (kind 4) gives message 2 (next level)
while the level index [0x1603] is 6 or less, and message 5 after the eighth level (game done).

## Graphics

*(observed)* Sepia background with engraved ring patterns; grey stone blocks; metal HUD bar with green arrow buttons.

## Sound

*(observed with `MYAC_SPU_TRACE=1`, `-c 278 -f 2400`, no input)* Sample starts per 300 frames: 62, 64, 59, 63, 61, 58, 67, 63;
16 distinct waves; most started: 0x1AEA66, 0x1AE762, 0x1D13D0. The starts never stop, so the music keeps going through the run (no drop-out).

## Unused content

None found by the dead-code/table scan ([tools/find_unused.py](../../tools/find_unused.py), 2026-12-08).

## Notes for ports

- Logic every second frame (wait argument 2) *(code)*.

### Code map

*(code, bank 3)*

| Routine or RAM | Address | Role |
|---|---|---|
| `blocksquad_main` / `blocksquad_init` | 0x07F5CF / 0x07F55F | per-frame handler / set-up on entry (music 8) |
| `blocksquad_screen_transitions` | 0x07F4F6 | screen states 0–3; 3 = leave |
| `blocksquad_level_setup` | 0x07DA99 | state 1: map, blocks, arrows, walkers of the level |
| `blocksquad_load_level_data` | 0x07D411 | one of 8 level loaders (table 0xABA2) |
| `blocksquad_build_objects` | 0x07D6DE | blocks, arrows and goal into the list 0x164B |
| `blocksquad_walker_follow_arrows` | 0x07E5D9 | one walker step, turning at arrows |
| `blocksquad_walker_check_cell` | 0x07DF8E | hazard → message 3, goal → message 2 or 5 |
| `blocksquad_move_cursor` / `blocksquad_cursor_click` | 0x07EC50 / 0x07E978 | hand cursor; A on an arrow button or board cell |
| `blocksquad_update_walker` | 0x07E7C7 | walker follows the arrows; checks what it reached |
| `blocksquad_level_result` | 0x07E0D0 | message when the walker reaches its goal |
| `blocksquad_walker_meet_objects` | 0x07E1DA | arrows turn the walker (sfx 0x1C); the exit ends the level |
| `blocksquad_place_arrow` / `blocksquad_take_back_arrows` | 0x07E911 / 0x07E82F | place an arrow / give all placed arrows back |
| `blocksquad_cell_free` | 0x07F099 | on the board, not a wall, empty |
| `blocksquad_update_message` | 0x07F342 | banner, then retry, next level or leave |
| `blocksquad_draw_sprites` | 0x07F4A3 | walkers, objects, HUD, cursor, message |
| [0x1600] / [0x1601] | RAM | state (1 set-up, 2 play) / screen transition |
| [0x1603] | RAM | level, 0-based (8 levels) |
| 0x160D / 0x1626 / 0x1646 | RAM | walker / cursor / message records |
| [0x1640] / [0x1641] | RAM | arrow counts |

## Open questions

- What the red button does (start the walk?). In code A on a HUD arrow button picks an arrow
  kind and A on a board cell places or turns an arrow (`blocksquad_cursor_click` 0x07E978), but the
  exact rules were not decoded.
- Is the menu name or the Denver name the original?

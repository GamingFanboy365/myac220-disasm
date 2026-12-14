# Four Boxes (FOUR BOXES)

Markers used below: *(observed)* = seen in `myac220emu` with the user's own dump; *(code)* = read
from the disassembly, with CPU addresses in the bank named; *(inferred)* = a conclusion not
checked directly.

## Overview

| | |
|---|---|
| Catalog number | 282 |
| Program ID | 0x31 |
| Flash bank | 3 |
| Menu path | Mini Game → TABLE, entry 27 of 27 ([docs/game-list.md](../../docs/game-list.md#mini-game--table)) |
| Settings screen | none |
| Start the game directly | `myac220emu ROM -c 282` |

A grid puzzle: coloured boxes enter a square grid through gates in the middle of each side and travel to
a grey core in the centre, where they stick; same-coloured boxes are to be linked *(observed; the linking
rule is from the Denver list)*.

Program 0x31 is shared with 18 other games: [Hell Marksman](269-hell-marksman.md), [Cafeteria](270-cafeteria.md), [IQ Cow](271-iq-cow.md), [Silversphere](272-silversphere.md), [Water Rescue](273-water-rescue.md), [Anti Gravity Robo](274-anti-gravity-robo.md), [Piggy Golf](275-piggy-golf.md), [Heroboy](276-heroboy.md), [Bomb Chain Unlimited](277-bomb-chain-unlimited.md), [Block Squad](278-block-squad.md), [Overmaze](279-overmaze.md), [Seven](280-seven.md), [Move Squares](281-move-squares.md), [Airborne Alien](283-airborne-alien.md), [Gliding Apple Girl](284-gliding-apple-girl.md), [Throw the Coins](285-throw-the-coins.md), [Horse Racing](286-horse-racing.md), [Puzzle Ball](287-puzzle-ball.md). Games in one program share
its code and library routines *(code: one `main` dispatches all of them)*.

Code entry points *(code, bank 3)*:

- `main` case 282 at 0x0B3C65 calls **`fourboxes_main` (0x09B6C2)**, then `menu_draw_battery`, sets
  0x1FEE (commit flags, [docs/memory-map.md](../../docs/memory-map.md)) and calls `wait_frames` (0x0AFF98) with argument 2: game logic runs every second frame (30 times a second).
- The twin case 382 at 0x0B3C73 runs no game; it reads the return catalog from [0x2161] and calls
  `exit_to_catalog` ([docs/menu.md](../../docs/menu.md)).

## Gameplay

*(observed)*

- HUD at the left over a colourful pattern: the title "Four boxes", **LEVEL 1**, **SCORE 0**, a cartoon
  plane.
- Blue, magenta, green and white boxes appear in the four gates and slide toward the core one after
  another. Each box stops against the core or against boxes already there, so arms grow from the core in
  all four directions.
- A D-pad press moved a box that was on its way: a green box travelling left moved down one row after
  Down. It then missed the core and travelled on.
- *(code, eighth pass)* The gates take turns: left, top, right, bottom, then left again; a new box
  starts at board cell (0, 7), (7, 0), (14, 7) or (7, 14) (`fourboxes_next_gate` 0x027EF8). While a
  box travels, the two D-pad keys across its path shift it one cell sideways and the key along its
  path moves it one cell ahead, each only into an empty cell (`fourboxes_box_input` 0x04FC17). The
  board has 16-px cells from (0x5D, 0x10) (`fourboxes_convert_position` 0x09C9B6).
- A skull mark appeared next to the core later (meaning not determined). The score stayed 0 in the runs.
- *(code, bank 3)* After a box lands, a connected group of **four or more** boxes of one colour
  clears (sfx 0x1F) and scores **20 points per box** (`fourboxes_update` 0x09B76E). The level goes
  up when the cleared count reaches (level mod 4) × 3 + 10 (`fourboxes_check_level_up` 0x09BBF3);
  there are **13 levels**, with a final banner after the thirteenth. A two-choice menu (Up/Down,
  A) offers to restart or to leave to the menu (`fourboxes_menu_input` 0x04FF49); what brings it
  up (presumably game over *(inferred)*) was not traced.
- The [Denver GMP-270C games overview](https://cdn-reichelt.de/documents/datenblatt/E910/DENVER_GMP-270_GAMES.pdf) (a PDF on cdn-reichelt.de for another handheld that carries the same game titles) gives the D-pad; boxes come from four directions and same-coloured boxes must be linked
  quickly to pass the level.

## Controls

| Button | Action |
|--------|--------|
| D-pad | shift the box in flight one cell sideways (the two keys across its path) or one cell ahead (the key along it), only into empty cells *(code, 0x04FC17; observed once for Down)* |
| A, B | no effect seen *(observed)* |
| Back (port C bit 11) | the shared "paused" box with resume / exit; Back at frame 800 opened it and A at 870 resumed play *(observed)* |

## Screens and modes

Play starts at once *(observed)*. Level end and game over were not reached.

## Graphics

*(observed)* Dark grid of round-cornered cells; faceted gem-like boxes; a hatched grey core; a bright diamond-patterned side panel.

## Sound

*(observed with `MYAC_SPU_TRACE=1`, `-c 282 -f 2400`, no input)* Sample starts per 300 frames: 45, 45, 42, 47, 47, 50, 47, 50;
13 distinct waves; most started: 0x1D13D0, 0x1AAF98, 0x1CE252. The starts never stop, so the music keeps going through the run (no drop-out).

## Unused content

None found by the dead-code/table scan ([tools/find_unused.py](../../tools/find_unused.py), 2026-12-08).

## Notes for ports

- Logic every second frame (wait argument 2) *(code)*.

### Code map

*(code, bank 3)*

| Routine or RAM | Address | Role |
|---|---|---|
| `fourboxes_main` / `fourboxes_init` | 0x09B6C2 / 0x09B704 | per-frame handler / set-up on entry |
| `fourboxes_update` | 0x09B76E | the whole frame: set-up, HUD, boxes, group test, level end, menu |
| `fourboxes_move_box` | 0x0279A6 | box in flight; D-pad shifts it sideways |
| `fourboxes_mark_colour` / `_flood_group` / `_count_marked` / `_remove_group` | 0x09BF2D / 0x09C73E / 0x09C8CF / 0x09C941 | find and clear a group of 4+ |
| `fourboxes_check_level_up` | 0x09BBF3 | level up at (level mod 4) × 3 + 10 cleared |
| `fourboxes_menu_input` | 0x04FF49 | two-choice menu: Up/Down, A = restart or exit |
| `fourboxes_box_input` | 0x04FC17 | D-pad: sideways or one cell ahead into an empty cell |
| `fourboxes_next_gate` | 0x027EF8 | gates in turn: left, top, right, bottom |
| `fourboxes_step` / `fourboxes_step_if_free` | 0x09BE65 / 0x027E34 | box pixel step / step only into an empty cell |
| `fourboxes_convert_position` | 0x09C9B6 | pixel ↔ cell (16 px, origin 0x5D, 0x10) |
| `fourboxes_level_banner` | 0x09BC54 | level banner shaking by a pixel |
| `fourboxes_draw_board` | 0x0275D4 | 15 × 15 board and the box in flight |
| [0x1602] / [0x1604] | RAM | level (13 levels) / score |
| [0x1608] / [0x1606] | RAM | phase (2 level end, 3 menu) / menu cursor |
| 0x160A | RAM | board, 15 × 15 |
| [0x17D1] | RAM | cleared count for the level-up test |

## Open questions

- What the skull means and what ends the game. (Groups of four or more clear *(code)*.)

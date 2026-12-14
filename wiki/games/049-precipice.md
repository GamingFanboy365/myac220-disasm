# Precipice (PRECIPICE)

Markers used below: *(observed)* = seen in `myac220emu` with the user's own dump; *(code)* = read
from the disassembly, with CPU addresses in the bank named; *(inferred)* = a conclusion not
checked directly.

## Overview

| | |
|---|---|
| Catalog number | 49 |
| Program ID | 0x21 |
| Flash bank | 2 |
| Menu path | Mini Game → TABLE, entry 7 of 27 ([docs/game-list.md](../../docs/game-list.md#mini-game--table)) |
| Settings screen | none |
| Start the game directly | `myac220emu ROM -c 49` |

A shape-fitting puzzle over a river: coloured pieces are placed one at a time on a 4 × 4 grid between
the rocky far bank and the grassy near bank, apparently to build a crossing for the boy waiting on the
bank *(observed; the purpose is inferred)*.

Program 0x21 is shared with 13 other games: [Homeward Journey](031-homeward-journey.md), [Bubble Destroyer](032-bubble-destroyer.md), [Hare Fighter](033-hare-fighter.md), [Balloon Shooting](036-balloon-shooting.md), [Parking Lot](046-parking-lot.md), [Dogs](047-dogs.md), [Maze Combination](048-maze-combination.md), [Monkeys](051-monkeys.md), [Minibee](053-minibee.md), [Rolling Box](054-rolling-box.md), [Cartoon Match](055-cartoon-match.md), [Pool Party](243-pool-party.md), [Pirate Landing](255-pirate-landing.md). Games in one program share
its code and library routines *(code: one `main` dispatches all of them)*.

Code entry points *(code, bank 2)*:

- `main` case 49 at 0x08023A calls **`precipice_main` (0x085241)**, then `menu_draw_battery`, sets
  0x1FEE (commit flags, [docs/memory-map.md](../../docs/memory-map.md)) and calls `wait_frames` (0x085C3C) with argument 2: game logic runs every second frame (30 times a second).
- The twin case 149 at 0x080248 runs no game; it reads the return catalog from [0x215B] and calls
  `exit_to_catalog` ([docs/menu.md](../../docs/menu.md)).

## Gameplay

*(observed)*

- A boy stands at the top left on the rocky bank. The grid has 4 × 4 cells over dark water; a counter
  **00/16** is at top right. "LEVEL 01" is shown at the start.
- One piece at a time appears on the grid: Z, H, L and T shapes, bars and small squares, each in its own
  colour. The D-pad moves the piece (Up, Down and Left each moved it one step; Right held moved it
  several), and A drops it where it is: the counter went 00 → 01 and the next piece appeared.
- In the generic run the counter reached 11/16 by frame 1 400. The counter counts **pieces dropped**, not
  covered cells *(code, `precipice_drop_piece` 0x07C26F; observed)*: with A pressed every 40 frames from
  frame 300 and the piece never moved, [0x1603] went up by exactly one on each press (1 at frame 300 …
  0x10 at 900, 0x11 at 940), whatever the piece's size, and then went back to 0 at frame 959 as the level
  started again. (An earlier guess here, "covered cells", was wrong.)

### Rules *(code, bank 2, seventh pass)*

- A drops the piece into the grid (sfx 0x15) and adds one to the piece counter. From the 6th piece
  on, each drop runs a path search: a depth-first walk over the filled cells from either start cell
  to a goal cell (`precipice_path_exists` 0x07C789). When a path exists the boy walks across
  (state 3) and the level is cleared.
- When the pieces run out with no path, sfx 0x0F plays, the screen fades and the level starts
  again (`precipice_drop_piece` 0x07C26F). In the run above that happened after the 17th drop.
- The next shape is picked at random; every 5th piece comes from a second table (0x9833).
- The piece moves by pixels, not by cells: 2 a frame at first and up to 6 while a direction is held,
  kept within 0x69 × 0x5A pixels of the grid centre ([0x1604]/[0x1605]) (`precipice_move_piece`
  0x07C407). This fits the observation that a held Right moved it several steps.
- B pressed twice did not change the piece.
- *(Tenth pass, code.)* On levels with [0x1602] mod 4 = 2 a sprite (0x3D) circles the screen
  centre, one degree at a random interval of 1–3 frames (`precipice_draw_circling_sprite`
  0x07AEFE); it was not seen on screen. During the level-clear and final messages the layer-0
  tile columns outside the visible window are cleared (`precipice_clear_hidden_columns`
  0x07B00F; no visible change observed).
- The [Denver GMP-270C games overview](https://cdn-reichelt.de/documents/datenblatt/E910/DENVER_GMP-270_GAMES.pdf) (a PDF on cdn-reichelt.de for another handheld that carries the same game titles) gives the arrow keys to move and A to confirm; the aim is to fit the boxes together so the
  hero can walk across.

## Controls

| Button | Action |
|--------|--------|
| D-pad | move the current piece *(observed)* |
| A | place the piece *(observed)* |
| B | no effect seen; rotation was not found *(observed)*. The input routine reads only the D-pad and A *(code, `precipice_read_input` 0x07C1FF)*, so there is no rotation key |
| Back (port C bit 11) | the shared "paused" box with resume / exit; Back at frame 800 opened it and A at 870 resumed play *(observed)* |

## Screens and modes

LEVEL 01 → play *(observed)*. Completing the grid was not reached in play. In code the state
[0x1601] is 0 level set-up, 1 messages, 2 play, 3 the boy walks across the filled grid; at the end
of the walk the level-clear message (sprite 0x24, sound 12) is shown and the next level starts.
After the sixteenth level a final message returns to the menu: there are **16 levels** *(code,
bank 2, `precipice_walk_across` 0x07AD92, `precipice_message_state` 0x07AB8B)*. No game-over
message exists in the message state (LEVEL banner, level clear, final only) *(code)*.

## Graphics

*(observed)* Top-down river with a rock bank and a grass bank; flat coloured pieces with a bevel; white grid lines.

## Sound

*(observed with `MYAC_SPU_TRACE=1`, `-c 49 -f 2400`, no input)* Sample starts per 300 frames: 54, 59, 56, 60, 61, 56, 62, 61;
10 distinct waves; most started: 0x150DD1, 0x12C713, 0x152849. The three most started waves are the same as in [Bubble Destroyer](032-bubble-destroyer.md), so they probably share a tune *(inferred)*. No drop-out.

## Unused content

None found by the dead-code/table scan ([tools/find_unused.py](../../tools/find_unused.py), 2026-12-08).

## Notes for ports

- Logic every second frame (wait argument 2) *(code)*.

### Code map

*(code, bank 2)*

| Routine or RAM | Address | Role |
|---|---|---|
| `precipice_main` | 0x085241 | per-frame handler |
| `precipice_level_reset` | 0x07C18C | state 0: grid, counter, boy, piece |
| `precipice_message_state` | 0x07AB8B | state 1: banner, level clear, final |
| `precipice_read_input` | 0x07C1FF | D-pad moves the piece, A drops it |
| `precipice_drop_piece` | 0x07C26F | piece into the grid, counter + 1, path test from the 6th piece, restart when out |
| `precipice_path_exists` | 0x07C789 | depth-first search over the filled cells (stack at 0x1732) |
| `precipice_draw_counter` | 0x07AB0E | the 00/16 counter |
| `precipice_move_piece` | 0x07C407 | D-pad: piece 2 → 6 pixels a frame, within 0x69 × 0x5A of the grid centre |
| `precipice_draw_piece` | 0x07AD76 | draws the current piece (sprite table 0x10, frame [0x1608]) at [0x1606]/[0x1607]; *(observed: at frame 599 frame 0x12 at (0xAB, 0x7F) in the grid)* |
| `precipice_walk_across` | 0x07AD92 | state 3: boy crosses, then level clear |
| [0x1601] | RAM | state 0–3 |
| [0x1602] | RAM | level, 0-based (16 levels) |
| [0x1603] | RAM | pieces dropped (the counter at top right) |
| [0x1606] / [0x1607] / [0x1608] | RAM | piece position x / y and shape (seventh pass; [0x1606] moved 2 px per frame with Left *(observed)*; an earlier reading as the boy's x, y and frame was wrong) |
| 0x1612 | RAM | grid, 12 words a row |
| [0x1604]/[0x1605] | RAM | grid centre (limits for the piece) |
| [0x1982]–[0x1985] | RAM | D-pad hold counters, one per direction (`precipice_move_piece`) |
| [0x1987] | RAM | message selector (0 banner, 1 clear, 2 final) |
| `precipice_draw_circling_sprite` / `precipice_clear_hidden_columns` | 0x07AEFE / 0x07B00F | circling sprite on levels mod 4 = 2 / clears off-screen layer-0 columns at the messages |

## Open questions

- (Answered: the counter counts pieces dropped; with no path when the pieces run out the level
  restarts *(code, observed)*.) Whether the 16 on the counter or the 17th drop is the intended
  limit.
- Can pieces be taken back? (No rotation key is read *(code)*.)

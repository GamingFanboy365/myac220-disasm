# Maze Of Doors (MAZE OF DOORS)

Markers used below: *(observed)* = seen in `myac220emu` with the user's own dump; *(code)* = read
from the disassembly, with CPU addresses in the bank named; *(inferred)* = a conclusion not
checked directly.

## Overview

| | |
|---|---|
| Catalog number | 92 |
| Program ID | 0x13 |
| Flash bank | 1 |
| Menu path | Mini Game → PUZZLE, entry 17 of 36 ([docs/game-list.md](../../docs/game-list.md#mini-game--puzzle)) |
| Start it | `myac220emu ROM -c 92` |

A room-to-room maze in which the doors are bars that swing on a hinge when walked into; the goal
is a blue X in the far room *(observed; the goal was not reached)*. Rotating doors of this kind
("turnstiles") are the central device of the 1989 Game Boy puzzle game Kwirk (checked with a web
search: [Wikipedia, "Kwirk"](https://en.wikipedia.org/wiki/Kwirk)); no link between the two was
checked. Program 0x13 also runs [Shape Switcher](090-shape-switcher.md),
[Crossing](084-crossing.md), [Soda Pop](088-soda-pop.md), [Follow Me](095-follow-me.md),
[On Fire](096-on-fire.md), [Color Bead Loops](087-color-bead-loops.md),
[Magnet Boy](099-magnet-boy.md), [Climbing Expert](094-climbing-expert.md),
[Jack Adventure](097-jack-adventure.md), [Table Football](085-table-football.md),
[Archery](086-archery.md), [Crazy Push](091-crazy-push.md) and Spin Match.

Code entry points *(code, bank 1)*:

- `main` case 92 at 0x0C3CDD calls **`mazeofdoors_main` (0x08DB8D)**, then the battery icon
  routine, sets 0x1FEE and calls `wait_frames` (0x0CB886) with argument 2 (call at 0x0C3CE6).
- The twin case 192 at 0x0C3CEB reads the return catalog from [0x215B] and calls
  `exit_to_catalog`.

## Gameplay

*(observed)*

- "LEVEL 1" banner. A stone plaque at the top reads **LEVEL 01**; one at the bottom reads
  **MOVES 000**.
- The floor is a set of blue-grey flagstone rooms outlined in dark red, on a brick wall with
  carved lion heads in the corners. The player is a small figure with a red helmet, starting in
  the top-left room; a blue X marks a cell in the right-hand room.
- Doors are yellow bars fixed to a red quarter-circle hinge. Walking into a bar turned it, and it
  stayed at its new angle.
- Each step adds 1 to MOVES; a step into a wall does not count.

## Controls

| Button | Action |
|--------|--------|
| D-pad | walk one cell / push a door round *(observed)* |
| B | take back one move (MOVES 004 → 003, 006 → 005) *(observed)* |
| A | no visible effect *(observed)* |
| Back | the shared "paused" box *(observed)* |

## Screens and modes

LEVEL n → play *(observed)*. Reaching the X and later levels were not achieved in the runs.

## Graphics

*(observed)* Dim brick-wall background with a stone frieze; light flagstone rooms; small sprite
player; candy-coloured gradient digits on the plaques.

## Sound

*(observed with `MYAC_SPU_TRACE=1`, 2 400 frames)* 107–149 sample starts per 300 frames, 24
distinct waves; none while the pause box was up.

## Unused content

None found by the dead-code/table scan ([tools/find_unused.py](../../tools/find_unused.py), 2026-12-08).

## Notes for ports

- 2-frame wait *(code)*. B undoes a move, so door angles must be part of the move history
  *(inferred)*.

### Code map

*(code, bank 1)* `mazeofdoors_main` (0x08DB8D) is the per-frame handler; `mazeofdoors_init`
(0x08DAFA) runs on entry (music 0x1C); `mazeofdoors_screen_transitions` (0x08DA86) handles screen
states 0–3; `mazeofdoors_read_keys` (0x08C13D) stores A, B and the D-pad in the block at 0x17C2
every frame. The move and level routines have not been named.

## Open questions

- Is there a move limit or par? What does A do? How many levels?

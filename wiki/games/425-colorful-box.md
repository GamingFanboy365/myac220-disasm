# Colorful Box (COLORFUL BOX)

Markers used below: *(observed)* = seen in `myac220emu` with the user's own dump; *(code)* = read
from the disassembly, with CPU addresses in the bank named; *(inferred)* = a conclusion not
checked directly.

## Overview

| | |
|---|---|
| Catalog number | 425 |
| Program ID | 0x51 |
| Flash bank | 5 |
| Menu path | Mini Game → RELAX, entry 21 of 25 ([docs/game-list.md](../../docs/game-list.md#mini-game--relax)) |
| Start it | `myac220emu ROM -c 425` |

A falling-block puzzle with small pieces of one, two or three coloured cubes, dropped into a
well. The clearing rule was not seen. Program 0x51 also runs [Air Defense](420-air-defense.md),
[Bubble Shooter](423-bubble-shooter.md) and other Mini Games.

Code entry points *(code, bank 5)*: case 425 of the program's main switch, at 0x08FBDF, calls
**`colorfulbox_main` (0x095831)**, then the frame wait with argument 2 (call at 0x08FBE8).

## Gameplay

*(observed)*

- "START!" on a black band. HUD at the right: a slanted **next piece** window, **LEVEL 00** and
  **SCORES 00000**. A thin vertical gauge with a green light runs between the well and the HUD;
  its light climbed during play.
- The well is 11 cubes wide and 12 rows high with a faint grid (the well record holds 12 rows of
  11 cells *(code)*; the screen agrees *(observed)*). Pieces seen: three pink cubes in a line
  (turning between horizontal and vertical), two green cubes joined at a diagonal, a single red
  cube and a single yellow cube.
- Pieces fall slowly and stack. Single red cubes landed in places the player had not steered them
  to (bottom corners). The code explains this: every 660 game frames three single cubes drop by
  themselves at columns from a table (see Rules).
- No clear happened in 3 000 frames (SCORES stayed 00000, LEVEL 00).
- In a 9 000-frame run with no input, a row of grey cubes with gaps appeared at the bottom of the
  well by frame 3 000 and lifted the stack. The game was over at frame 4 898: the stacked cubes
  turned grey and a black band showed **GAME OVER!** and **SCORES: 00000**; the screen then waited
  *(observed)*.

### Rules

*(code, bank 5)*

- States [0x1602]: 0 new game, 1 START! banner, 2 play, 3 banner (message frame 3), 4 game-over
  keys, 5 nothing, 6 game-over fill (`colorfulbox_main` switch table 0xCCC9).
- **The gauge.** In play the gauge [+0xA2] of the well record rises by 1 per game frame up to its
  limit [+0xA3]; when it is full, `colorfulbox_push_up_row` (0x05F996) moves the 12 rows up by one
  and puts a new bottom row from the table at 0xCBB1, with sfx 0x24 (`colorfulbox_update`
  0x05EB04). This is the green light climbing the thin side gauge, and the grey row seen above.
- **Single cubes.** Every 660 game frames `colorfulbox_start_cube_drop` (0x05FB7C) starts three
  single cubes falling from the top at columns from the table at 0xCC8D; they are laid in the
  well like the player's pieces (`colorfulbox_update_cube_drop` 0x05FC1F).
- **Game over** comes when no new piece fits. State 6 turns one more row of the well grey (cell
  value 7) every 9 game frames, with sfx 0x26 and the message with the score digits
  (`colorfulbox_fill_well` 0x05FA6F, `colorfulbox_draw_game_over` 0x07CFF6). Then state 4: **A
  starts a new game, B leaves** for the catalog (`colorfulbox_game_over_keys` 0x05FB3B,
  `colorfulbox_exit` 0x094BC8).
- `colorfulbox_read_keys` (0x05ECDE) reads A, B, Left, Right, Up and Down, counts how long Left or
  Right is held, and counts A and Up together, so A and Up probably do the same thing (turn)
  *(inferred)*. The clearing rule itself was not followed.

## Controls

| Button | Action |
|--------|--------|
| Left / Right | move the piece *(observed)* |
| A or Up | turn the piece *(inferred: the pink bar turned; the key reader counts A and Up together, code 0x05ECDE)*; A after game over starts a new game *(code)* |
| Down | probably drop faster *(inferred)* |
| B | after game over: leave the game *(code, 0x05FB3B)*; in play not determined |
| Back (port C bit 11) | pause box with resume / exit; exit returns to the main menu (frame 1 078) *(observed)* |

## Screens and modes

START! → play → GAME OVER! *(observed)* → A: new game, B: exit *(code)*.

## Graphics

*(observed)* A dark metal frame around a deep blue/green grid, glossy cubes with a star mark in
each, a green circuit-board style backdrop and metal HUD plates.

## Sound

*(observed with `MYAC_SPU_TRACE=1`)* About 180–215 sample starts per 500 frames through the runs,
13–14 distinct waves (a short music loop *(inferred)*).

## Unused content

None found.

## Notes for ports

- Frame wait argument 2 *(code)*.

### Code map

*(code, bank 5)*

| Routine or RAM | Address | Role |
|---|---|---|
| `colorfulbox_main` | 0x095831 | per-frame handler |
| `colorfulbox_set_state` | 0x094AD4 | state change with fades |
| `colorfulbox_new_game` | 0x094B2D | state 0: clears the well record, first pieces |
| `colorfulbox_start_banner` | 0x07C1CA | state 1: START! |
| `colorfulbox_read_keys` | 0x05ECDE | A, B, Left, Right, Up, Down |
| `colorfulbox_update` | 0x05EB04 | state 2: pieces, gauge, single cubes, game-over test |
| `colorfulbox_push_up_row` | 0x05F996 | new bottom row from table 0xCBB1 |
| `colorfulbox_draw_gauge` | 0x07D1ED | the side gauge |
| `colorfulbox_start_cube_drop` | 0x05FB7C | three single cubes every 660 game frames |
| `colorfulbox_fill_well` | 0x05FA6F | state 6: rows turn grey |
| `colorfulbox_game_over_keys` | 0x05FB3B | state 4: A new game, B exit |
| [0x1602] | RAM | state |
| [0x183E] | RAM | pointer to the well record (12 × 11 cells from +6, gauge +0xA2/+0xA3, single cubes +0xAA/+0xAB) |

## Open questions

- The clearing rule (colour groups or full rows?), scoring and how the level rises. (Answered:
  the side gauge is the timer for the next pushed-up row.)

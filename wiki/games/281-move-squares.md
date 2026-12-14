# Move Squares (MOVE SQUARES)

Markers used below: *(observed)* = seen in `myac220emu` with the user's own dump; *(code)* = read
from the disassembly, with CPU addresses in the bank named; *(inferred)* = a conclusion not
checked directly.

## Overview

| | |
|---|---|
| Catalog number | 281 |
| Program ID | 0x31 |
| Flash bank | 3 |
| Menu path | Mini Game → PUZZLE, entry 26 of 36 ([docs/game-list.md](../../docs/game-list.md#mini-game--puzzle)) |
| Start it | `myac220emu ROM -c 281` |

A sliding puzzle on a 5 × 5 grid: each red square carries a number, which is how many single-cell
moves it has left; the squares must be moved onto the target cells *(observed: numbers count
down with each move and a square on a target changes colour; inferred: all targets must be
covered)*. Program 0x31 also runs [Silversphere](272-silversphere.md),
[Bomb Chain Unlimited](277-bomb-chain-unlimited.md), [Seven](280-seven.md),
[Puzzle Ball](287-puzzle-ball.md), [Hell Marksman](269-hell-marksman.md),
[Anti Gravity Robo](274-anti-gravity-robo.md), [IQ Cow](271-iq-cow.md),
[Water Rescue](273-water-rescue.md) and other Mini Games.

Code entry points *(code, bank 3)*:

- `main` case 281 at 0x0B3C4F calls **`movesquares_main` (0x09CA37)**, then the battery icon
  routine, sets 0x1FEE and calls `wait_frames` with argument 2 (call at 0x0B3C58).
- The twin case 381 at 0x0B3C5D reads the return catalog from [0x2161] and calls
  `exit_to_catalog`.

## Gameplay

*(observed)*

- "LEVEL1" banner. A dark-blue 5 × 5 board in an icy frame; HUD below it: **STEPS: 06** and
  **LEVEL 01**.
- Level 1: red squares marked 3 (top right area), 2 (right) and 1 (bottom left); three target
  cells drawn as concentric dark squares. The numbers add up to the STEPS count (3 + 2 + 1 = 6).
- A cursor (a white glove in a dashed bracket) moves one cell per press. Holding A on a square
  shows small yellow arrows on its sides; pressing a direction while A is held moves the square
  one cell. STEPS drops by 1 and the square's number drops by 1 (2 → 1).
- Square "1" moved right onto a target turned purple-blue (no number left).
- A second direction press a few frames after the first, still holding A, did not move the
  square again; release and press again seems to be needed *(inferred)*.

### Rules *(code, bank 3, seventh pass)*

- Holding A on a numbered square grabs it and shows arrows on each side that is on the board and
  empty or a target (`movesquares_grab_square` 0x09D6AB, `movesquares_free_directions`
  0x09D7DF). A direction then slides it one cell (0x22 pixels); its number and STEPS go down by
  one, and a square whose number reaches 0 is used up (`movesquares_move_square` 0x09CE0E).
- **The level ends when STEPS reaches 0.** The board is then compared with the level's goal
  layout: if they match the level is solved (sfx 5), otherwise it failed (sfx 0x1B)
  (`movesquares_draw_cursor` 0x09D9B2). A solved level shows a banner and goes on to the next; a
  failed one shows another banner, fades out and **restarts the level**
  (`movesquares_level_clear` 0x09DC55, `movesquares_level_failed` 0x09DD05).
- There are **10 levels**; after the tenth a final banner shows and the game exits to the menu
  (`movesquares_game_complete` 0x09DBF7).

## Controls

| Button | Action |
|--------|--------|
| D-pad | move the cursor; with A held, move the square one cell *(observed)* |
| A (hold) | grab the square under the cursor *(observed)* |
| B | restart the level (screen dims, "LEVEL1" banner, STEPS back to 06) *(observed)* |
| Back | the shared "paused" box *(observed)* |

## Screens and modes

LEVEL n → play *(observed)*. The level was not solved in the runs, so the clear screen was not
seen. States [0x1601]: 0 set-up, 1 banner, 2 play, 3 a square moving, 4 end of level (solved or
failed), 5 game complete (table 0xB183) *(code)*.

## Graphics

*(observed)* An ice cave with icicles and two snowmen in hats and scarves; glossy red tiles with
yellow numbers; white HUD lettering with orange digits.

## Sound

*(observed with `MYAC_SPU_TRACE=1`, 2 400 frames)* 81–96 sample starts per 300 frames, 18
distinct waves; none while the pause box was up.

## Unused content

None found by the dead-code/table scan ([tools/find_unused.py](../../tools/find_unused.py), 2026-12-08).

## Notes for ports

- 2-frame wait *(code)*.

### Code map

*(code, bank 3)* `movesquares_main` (0x09CA37) is the per-frame handler; `movesquares_init`
(0x09CA63) runs on entry; `movesquares_draw_sprite_pair` (0x0B243A) is its drawing wrapper. Game
routines:

| Routine or RAM | Address | Role |
|---|---|---|
| `movesquares_run_state` | 0x09CACD | state switch; state 0 set-up |
| `movesquares_load_level` | 0x09CB76 | board, squares, STEPS and LEVEL for level [0x1602] (table 0xB089) |
| `movesquares_handle_input` | 0x09CD1F | D-pad cursor, A grab/release, B restart |
| `movesquares_grab_square` / `movesquares_free_directions` / `movesquares_draw_arrows` | 0x09D6AB / 0x09D7DF / 0x09D73C | grab and show the free sides |
| `movesquares_move_square` / `movesquares_animate_move` | 0x09CE0E / 0x09D2FD | move one cell; state 3 slide |
| `movesquares_draw_cursor` | 0x09D9B2 | cursor; at STEPS 0 compares the board with the goal |
| `movesquares_level_banner` | 0x09DB42 | state 1 |
| `movesquares_level_clear` / `movesquares_level_failed` / `movesquares_game_complete` | 0x09DC55 / 0x09DD05 / 0x09DBF7 | next level / restart / final banner and exit |
| 0x1628 / 0x160F | RAM | board 5 × 5 / goal board |
| [0x1607] / [0x1602] / [0x1603] | RAM | STEPS / level 0–9 / solved flag |

## Open questions

- What the goal layouts are for each level (the board must match the goal 0x160F when STEPS
  reaches 0; a mismatch restarts the level *(code)*).

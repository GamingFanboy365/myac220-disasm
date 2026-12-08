# Bomb Chain Unlimited (BOMB CHAIN UNLIMITED)

Markers used below: *(observed)* = seen in `myac220emu` with the user's own dump; *(code)* = read
from the disassembly, with CPU addresses in the bank named; *(inferred)* = a conclusion not
checked directly.

## Overview

| | |
|---|---|
| Catalog number | 277 |
| Program ID | 0x31 |
| Flash bank | 3 |
| Menu path | Mini Game → PUZZLE, entry 24 of 36 ([docs/game-list.md](../../docs/game-list.md#mini-game--puzzle)) |
| Start it | `myac220emu ROM -c 277` |

A bomb-placing puzzle: the player has a few red bombs in a tray and a board with green bombs near
its corners; the name suggests that bombs are placed so that one blast sets off the others in a
chain *(inferred; no bomb was placed or set off in the runs)*. Program 0x31 also runs
[Silversphere](272-silversphere.md), [Seven](280-seven.md), [Move Squares](281-move-squares.md),
[Puzzle Ball](287-puzzle-ball.md), [Hell Marksman](269-hell-marksman.md),
[Anti Gravity Robo](274-anti-gravity-robo.md), [IQ Cow](271-iq-cow.md),
[Water Rescue](273-water-rescue.md) and other Mini Games.

Code entry points *(code, bank 3)*:

- `main` case 277 at 0x0B3BF7 calls **`bombchainunlimited_main` (0x0A0000)**, then the battery
  icon routine, sets 0x1FEE and calls `wait_frames` with argument 1 (call at 0x0B3C00).
- The twin case 377 at 0x0B3C05 reads the return catalog from [0x2161] and calls
  `exit_to_catalog`.

## Gameplay

*(observed)*

- Top left: a cartoon man with yellow hair and a pink top, holding a lit black bomb and covering
  his mouth, above **level 01**.
- Below him a narrow tray (2 columns × 5 rows) holding three round red/purple bombs marked "1".
- The board is a 10 × 10 grey-and-white checkerboard in a dark frame with a notch in the middle of
  each side. Level 1 has four green bombs marked "1", one near each corner. (Earlier play counted
  10 × 10; the code keeps a **9 × 9** board at 0x1607 *(code, bank 3)*; the count above was not
  rechecked.)
- A white glove starts in the tray. A on a red bomb made the glove carry it; Left/Right/Up/Down
  then moved the glove and bomb within the tray, and the bombs were shuffled around the tray.
  The glove did not leave the tray in the runs, so no bomb reached the board. The code limits the
  glove only to the screen area 8–232, so it can be moved onto the board *(code,
  `bombchainunlimited_move_glove` 0x0A040F)*.
- *(code, bank 3)* A over the tray picks up a bomb or puts the held one back; A over an empty
  board cell places the bomb and **starts the chain** at once. A bomb's number is its blast
  reach along its row and column (`bombchainunlimited_blast_cells` 0x0A0CFD); bombs hit by a
  blast go off in turn, one step every 3 frames. After the chain, any target bomb left on the
  board fails the level, which is replayed after 0x50 frames; otherwise the next level loads.
  There are **13 levels**; after the last an all-clear banner shows and the game returns to the
  menu.
- In the generic run two tray bombs marked "1" became one bomb marked "2" (around frame 1 100–
  1 200), so bombs may combine *(observed once; cause not isolated)*.

## Controls

| Button | Action |
|--------|--------|
| D-pad | move the glove (within the tray in the runs) *(observed)* |
| A | pick up / put down a tray bomb *(observed)*; over an empty board cell, place the bomb and start the chain *(code)* |
| B | not determined |
| Back | the shared "paused" box *(observed)* |

## Screens and modes

Play starts at once *(observed)*. No detonation, level clear or failure was seen in play; in
code: play → chain → level clear (next of 13) or failed (replay) → all clear → menu *(code)*.

## Graphics

*(observed)* Flat slate-blue interface, a glossy cartoon character, small shiny bomb sprites with
coloured fuses and numbers.

## Sound

*(observed with `MYAC_SPU_TRACE=1`, 2 400 frames)* 74–99 sample starts per 300 frames, 17
distinct waves; none while the pause box was up.

## Unused content

None found by the dead-code/table scan ([tools/find_unused.py](../../tools/find_unused.py), 2026-12-08).

## Notes for ports

- 1-frame wait *(code)*.

### Code map

*(code, bank 3)*

| Routine or RAM | Address | Role |
|---|---|---|
| `bombchainunlimited_main` / `bombchainunlimited_init` | 0x0A0000 / 0x0A005B | per-frame handler / set-up on entry (music 7) |
| `bombchainunlimited_update` | 0x0A016E | per frame: input, board, result banners |
| `bombchainunlimited_load_level` | 0x0A028A | board (13 level records) and tray (table 0x00A838) |
| `bombchainunlimited_move_glove` | 0x0A040F | D-pad; glove x/y kept in 8.0–232.0 |
| `bombchainunlimited_handle_a` | 0x0A0917 | pick up / put back / place and start the chain |
| `bombchainunlimited_update_chain` / `_blast_cells` | 0x0A0AE2 / 0x0A0CFD | blasts along row and column by the number |
| `bombchainunlimited_check_result` | 0x0A1021 | targets left → failed, else clear |
| `bombchainunlimited_exit` | 0x0A026A | leave to the menu |
| [0x1600] | RAM | level 0–12 |
| 0x1607 | RAM | board, 9 × 9 cells (0xFF empty) |
| 0x1658 | RAM | tray, 10 slots |
| [0x1605] / [0x1606] | RAM | held bomb's value / its tray slot |
| [0x166B] / [0x166C] | RAM | chain running / result (0 play, 1 clear, 2 failed, 3 all clear) |

## Open questions

- What "Unlimited" refers to, and whether tray bombs really combine (seen once). Carrying,
  numbers and the chain start are settled above *(code)*.

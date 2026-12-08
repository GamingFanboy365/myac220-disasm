# Chess (CHESS)

Markers used below: *(observed)* = seen in `myac220emu` with the user's own dump; *(code)* = read
from the disassembly, with CPU addresses in the bank named; *(inferred)* = a conclusion not
checked directly.

## Overview

| | |
|---|---|
| Catalog number | 233 |
| Program ID | 0x22 |
| Flash bank | 2 |
| Menu path | Mini Game → PUZZLE, entry 20 of 36 ([docs/game-list.md](../../docs/game-list.md#mini-game--puzzle)) |
| Start it | `myac220emu ROM -c 233` |

Chess against the computer: the player has white, at the bottom *(observed)*. Program 0x22 also
runs [Space Sword](265-space-sword.md), [Save The Fallen](267-save-the-fallen.md),
[Tanks PK](262-tanks-pk.md), [Palace Guardian](263-palace-guardian.md), Eat Bean, Nimble Stone
and Bombman.

Code entry points *(code, bank 2)*:

- `main` case 233 at 0x0802A8 calls **`chess_main` (0x08650F)**, then the battery icon routine,
  sets 0x1FEE and calls `wait_frames` with argument 1 (call at 0x0802B1): logic every frame.
- The twin case 333 at 0x0802B6 reads the return catalog from [0x215B] and calls
  `exit_to_catalog`.

## Gameplay

*(observed)*

- The board appears at once in the usual starting position. Panel at the right, under a gold
  crown: **PLAYER Y:000 W:000** and **COM Y:000 W:000** (the meaning of Y and W was not
  determined; win counts are likely *(inferred)*).
- A white glove moves one square per D-pad press. A on a white pawn lifts it (the piece is drawn
  raised under the glove); moving the glove two squares up and pressing A put it down: the king's
  pawn went two squares forward.
- About 25 frames later the computer answered by moving one of its pawns forward. No thinking
  indicator was seen.

## Controls

| Button | Action |
|--------|--------|
| D-pad | move the glove one square *(observed)* |
| A | pick up a piece / put it down on the target square *(observed)* |
| B | no effect seen *(observed)* |
| Back | the shared "paused" box *(observed)* |

## Screens and modes

Play only *(observed)*. Check, mate, illegal-move handling and any result screen were not
reached in play. The code has them: the game state [0x1602] is 3 new game (board set-up and
screen), 5 start banner (180 frames), 6 play, 7 result and 10 a short pause before returning to play.
In play a status value [0x160F] of 1–5 plays a sound; 1 and 2 blink a message for 45
frames, 3–5 end the game (state 7), whose result message blinks for 180 frames; A (key code 6) then
starts a new game *(code, bank 2, `chess_status_message` 0x020BA3, `chess_result_message` 0x020C97,
`chess_wait_restart` 0x020CF9)*. Which status means check, mate or stalemate was not mapped.

## Graphics

*(observed)* A dark room with a blurred chess table, the board in a heavy carved wooden frame,
light and dark wood squares, glossy black and white Staunton-style pieces; the score panel has a
gold baroque border.

## Sound

*(observed with `MYAC_SPU_TRACE=1`, 2 400 frames)* 38–48 sample starts per 300 frames, 16
distinct waves; none while the pause box was up.

## Unused content

None found by the dead-code/table scan ([tools/find_unused.py](../../tools/find_unused.py), 2026-12-08).

## Notes for ports

- 1-frame wait *(code)*. The computer's reply came within about 25 frames of the player's move
  in the emulator *(observed)*.
- Move legality goes through one dispatcher on the piece type (0–5) with from/to row and column;
  type 2 is the knight (1+2 step test) and type 4 the king (one step, otherwise a further check,
  probably castling *(inferred)*) *(code)*. The other types were not mapped.

### Code map

*(code, bank 2)*

| Routine or RAM | Address | Role |
|---|---|---|
| `chess_main` | 0x08650F | per-frame handler |
| `chess_new_game_setup` | 0x020422 | state 3: clears move/score variables, glove start, king squares |
| `chess_pool_init` | 0x083C4F | 90 ten-word nodes at 0x190A in a free list (search work area *(inferred)*) |
| `chess_move_glove` | 0x020615 | state 6: D-pad (press, or repeat after 12 frames held) moves the glove 20 px with wrap-around; A picks/places |
| `chess_check_piece_move` | 0x020D24 | legality dispatcher by piece type; result in [0x161C] |
| `chess_check_knight_move` / `chess_check_king_move` | 0x02137E / 0x0216BE | per-piece checks |
| `chess_status_message` / `chess_result_message` | 0x020BA3 / 0x020C97 | in-game and final messages |
| [0x1602] | RAM | game state (3, 5, 6, 7, 10) |
| [0x1608]/[0x1609] | RAM | glove x/y |
| [0x160B]/[0x160C] | RAM | glove row/column |
| [0x160F] | RAM | status 1–5 |
| [0x1629]–[0x162C] | RAM | king squares |

## Open questions

- Meaning of Y and W; which status number means check, mate or draw; does the game enforce all
  rules (castling looks handled in the king check *(inferred)*; en passant, promotion)? No
  difficulty selection was found in the state machine above (states 3–10 only) *(code)*.

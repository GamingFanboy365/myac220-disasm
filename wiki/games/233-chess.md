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
| B | no effect seen *(observed)*; an undo routine looks for it but reads the wrong RAM word (Unused content) |
| Back | the shared "paused" box *(observed)* |

## Screens and modes

Play only *(observed)*. Check, mate, illegal-move handling and any result screen were not
reached in play. The code has them: the game state [0x1602] is 3 new game (board set-up and
screen), 5 start banner (180 frames), 6 play, 7 result and 10 a short pause before returning to play.
In play a status value [0x160F] of 1–5 plays a sound; 1 and 2 blink a message for 45
frames, 3–5 end the game (state 7), whose result message blinks for 180 frames; A (key code 6) then
starts a new game *(code, bank 2, `chess_status_message` 0x020BA3, `chess_result_message` 0x020C97,
`chess_wait_restart` 0x020CF9)*. Two status values are now mapped from `chess_play_turn` (0x0207CE):
**2** = the player's move left their own king attacked and was taken back, and **5** = the player
has no legal move left (`chess_player_has_legal_move` 0x024B30), which ends the game *(code)*.
*(Eighth pass, code.)* After every move `chess_detect_mate` (0x02203C) lists the pieces giving
check and tests the king's escapes, capturing the checking piece and blocking it; with none left
it sets status **4** when the player is mated (counters [0x1613] and [0x1615] + 1) or **3** when
the computer is mated ([0x1612] and [0x1616] + 1). Status **5** is also set by
`chess_detect_draw` (0x022925) for a **draw**: the same move repeated three times in the history
(nodes n, n + 4, n + 8), two bare kings, a bare king against king and knight or king and bishop,
and king and bishop against king and bishop with both bishops on squares of one colour (draw
counters [0x1614] / [0x1617]). So 5 covers both "no legal move" and these draws. What 1 is was not
mapped.

### Rules in the code

*(code, bank 2)*

- Board: piece type per square at 0x1885 + row × 8 + column (**0 pawn, 1 rook, 2 knight, 3 bishop,
  4 king, 5 queen**, the case order of `chess_check_piece_move`), side per square at 0x18C5 (1 the
  player, 2 the computer, 0 empty).
- **Castling** is implemented: a two-square king move is allowed when neither the king nor that
  rook has moved and the squares between are empty, and the rook is moved with it
  (`chess_check_castling` 0x021800, `chess_record_move_effects` 0x021D28).
- **Promotion**: a pawn reaching the last rank opens a choice of four pieces; the player picks
  with Left/Right and A, the computer cycles its own choice (`chess_promotion` 0x0219EE, state 8).
- **En passant** is likely: the pawn check reads the move history (`chess_check_pawn_move`
  0x020E08) *(inferred)*.
- **The computer's move** *(sixth pass)*: `chess_play_turn` tries, in order, a move prepared
  after the player's move (`chess_take_ready_move`), then lists both sides' captures
  (`chess_ai_list_captures` 0x023105) and tries: a **safe capture**, one that leaves its king safe
  and after which no player piece can take on the target square (`chess_ai_try_safe_capture`
  0x0234D2); a **defence** of its most valuable threatened piece through nine move finders
  (`chess_ai_try_defend` 0x023937; "defence" *inferred* from the threat list it starts from:
  with one attacker it first tries to capture it (0x0266FF); for one threatened piece it captures
  with it where that is safe (0x026AC0), gives up if every attacker is worth at least the piece and
  each square is guarded (0x026D1C), else flees to a safe empty square (0x026FC1) or makes any safe
  capture (0x02721A); with several threats it lists the unguarded ones (0x027375) and tries the
  same for each (0x0275F1, 0x02787B, 0x027B18); the flee step for several threats walks the wrong
  list, see [unused content](../unused-content-games.md#chess-a-defence-step-that-walks-the-wrong-list-bank-2)); any
  **capture** that keeps its king safe, most valuable first (`chess_ai_try_capture` 0x023B6D); a
  **mate in one**, a move after which no player reply leaves the player's king safe
  (`chess_ai_try_mate` 0x024651, *inferred* as checkmate); and last a **fallback**, five more move
  finders and then a random legal move that keeps its king safe (`chess_ai_fallback_move`
  0x023F2F). Each try plays trial moves on the board and takes them back. The king counts as 6 in
  the piece values. What the fourteen move finders look for was not traced.
- Moves are kept in a history of ten-word nodes from the pool at 0x190A (`chess_history_push`
  0x083CDA, `chess_history_undo` 0x083D7C), which the move checks and the computer's search use.

## Graphics

*(observed)* A dark room with a blurred chess table, the board in a heavy carved wooden frame,
light and dark wood squares, glossy black and white Staunton-style pieces; the score panel has a
gold baroque border.

## Sound

*(observed with `MYAC_SPU_TRACE=1`, 2 400 frames)* 38–48 sample starts per 300 frames, 16
distinct waves; none while the pause box was up.

## Unused content

**An undo key that cannot be pressed.** `chess_undo_key` (0x083E5C) is called every frame by
`chess_main` (0x08654A). On the player's turn, with moves in the history, it takes back two moves
(the player's and the computer's, `chess_history_undo` twice) with sfx 2 when
`input_get_key(0x42)` returns 3 (newly pressed). 0x42 is the virtual-key code of B, but
`input_get_key` indexes the key-state array (base 0x2022 in this bank), so the test reads RAM
0x2064, a palette shadow word *(code)*. In a 1 500-frame run that word was written only during the
fade-in and then stayed 0x4105; it never held 3, and B (pressed at frame 600) did nothing
*(observed with `MYAC_WATCH=2064`)*. So the undo cannot happen in play: probably an undo on B
that was wired to the wrong key call *(inferred)*. Also listed in
[the games' unused content](../unused-content-games.md).

The dead-code/table scan ([tools/find_unused.py](../../tools/find_unused.py), 2026-12-08) found
nothing else.

## Notes for ports

- 1-frame wait *(code)*. The computer's reply came within about 25 frames of the player's move
  in the emulator *(observed)*.
- Move legality goes through one dispatcher on the piece type (0–5) with from/to row and column
  (types listed under Rules in the code) *(code)*.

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
| `chess_check_pawn_move` / `_rook_move` / `_bishop_move` / `_queen_move` | 0x020E08 / 0x02113F / 0x02140B / 0x0217A2 | per-piece checks |
| `chess_check_castling` | 0x021800 | castling test |
| `chess_play_turn` | 0x0207CE | the player's move, checks, the computer's reply |
| `chess_king_attacked` / `chess_player_has_legal_move` | 0x021EC4 / 0x024B30 | status 2 / status 5 |
| `chess_ai_list_captures` | 0x023105 | captures of both sides (0x16CD computer, 0x1655 player) |
| `chess_ai_try_safe_capture` / `_try_defend` / `_try_capture` / `_try_mate` / `_fallback_move` | 0x0234D2 / 0x023937 / 0x023B6D / 0x024651 / 0x023F2F | the computer's move choices, in order; the move goes to [0x160B]–[0x160E] |
| `chess_promotion` | 0x0219EE | state 8: choice of four pieces |
| `chess_history_push` / `chess_history_undo` | 0x083CDA / 0x083D7C | move history |
| `chess_undo_key` | 0x083E5C | unreachable undo (Unused content) |
| `chess_status_message` / `chess_result_message` | 0x020BA3 / 0x020C97 | in-game and final messages |
| [0x1602] | RAM | game state (3, 5, 6, 7, 8 promotion, 10) |
| 0x1885 / 0x18C5 | RAM | piece type / side per square |
| [0x1906] | RAM | side to move (1 player, 2 computer) |
| [0x1608]/[0x1609] | RAM | glove x/y |
| [0x160B]/[0x160C] | RAM | glove row/column |
| [0x160F] | RAM | status 1–5 (2 own king left attacked, 3 computer mated, 4 player mated, 5 no legal move or draw) |
| `chess_detect_mate` / `chess_detect_draw` | 0x02203C / 0x022925 | mate test after every move / repetition and material draws |
| [0x1612]–[0x1617] | RAM | result counters (computer mated, player mated, draws) |
| [0x1629]–[0x162C] | RAM | king squares |

## Open questions

- Meaning of Y and W; what status 1 is (3 and 4 are mate, 5 no legal move or a draw *(code)*); whether
  en passant is allowed. No difficulty selection was found in the state machine (states 3–10
  only) *(code)*. (Answered: castling and promotion are implemented.)

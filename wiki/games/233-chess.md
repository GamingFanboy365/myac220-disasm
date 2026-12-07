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
reached.

## Graphics

*(observed)* A dark room with a blurred chess table, the board in a heavy carved wooden frame,
light and dark wood squares, glossy black and white Staunton-style pieces; the score panel has a
gold baroque border.

## Sound

*(observed with `MYAC_SPU_TRACE=1`, 2 400 frames)* 38–48 sample starts per 300 frames, 16
distinct waves; none while the pause box was up.

## Unused content

None found; not searched.

## Notes for ports

- 1-frame wait *(code)*. The computer's reply came within about 25 frames of the player's move
  in the emulator *(observed)*.

## Open questions

- Meaning of Y and W; does the game enforce all rules (castling, en passant, promotion)? Is
  there a difficulty setting?

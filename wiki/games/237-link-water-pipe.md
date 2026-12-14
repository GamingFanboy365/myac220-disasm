# Link Water Pipe (LINK WATER PIPE)

Markers used below: *(observed)* = seen in `myac220emu` with the user's own dump; *(code)* = read
from the disassembly, with CPU addresses in the bank named; *(inferred)* = a conclusion not
checked directly.

## Overview

| | |
|---|---|
| Catalog number | 237 |
| Program ID | 0x23 |
| Flash bank | 2 |
| Menu path | Mini Game → PUZZLE, entry 21 of 36 ([docs/game-list.md](../../docs/game-list.md#mini-game--puzzle)) |
| Start it | `myac220emu ROM -c 237` |

A pipe-rotating puzzle: a field of pipe pieces (bends, straights, tees) lies between a valve
inlet at the top left and an outlet pipe above a duckling at the bottom; A turns the piece under
the cursor *(observed)*. The aim is presumably to turn the pieces until water can flow from the
valve to the outlet *(inferred)*. Program 0x23 also runs [Classic Tangram](238-classic-tangram.md),
[Trampoline](253-trampoline.md), [Fishing](254-fishing.md), [Spring Mice](235-spring-mice.md),
[Rope Skipping](236-rope-skipping.md), [Brain Age Test](239-brain-age-test.md),
[Flag Match](242-flag-match.md), Block Construction, Fruit Family and Wonderful Pompon.

Code entry points *(code, bank 2)*:

- `main` case 237 at 0x080300 calls **`linkwaterpipe_main` (0x053D35)**, then the battery icon
  routine, sets 0x1FEE and calls `wait_frames` with argument 1 (call at 0x080309).
- The twin case 337 at 0x08030E reads the return catalog from [0x215B] and calls
  `exit_to_catalog`.

## Gameplay

*(observed)*

- A "level 1" plaque appears over the board. HUD on wooden plates: **level 1** and **Score 0**.
- The board is a tiled pool in a riveted steel frame. A grey valve wheel sits on a vertical pipe
  at the top left; an outlet pipe comes down at the bottom left, where a yellow duckling walks to
  and fro along the bottom ledge. Two red-and-white lifebuoys at the bottom right (lives?
  *(inferred)*).
- Level 1's pieces fill roughly the left half of the pool; the right half is empty.
- The cursor is a white glove with four small corner marks (blinking red and white) around the
  current cell. A turned the piece under it by a quarter turn.

### Rules *(code, bank 2, eighth pass)*

- **10 levels** (board size and outlet per level from the table at 0xD032). The pieces start in
  random turns each level (`linkwaterpipe_random_turn` 0x05428E).
- **Turning.** A on a piece turns it a quarter (sfx 1). A on the **valve wheel** (the top-left
  cell) opens it and starts the water (`linkwaterpipe_press_a` 0x054AB5). There is no time limit:
  the water only runs once the valve is turned.
- **Flow.** The water fills one piece after another. Reaching the outlet completes the level
  (+200 score); after the last level a final plaque shows and the game returns to the menu
  (`linkwaterpipe_msg_final_then_exit` 0x05421E). Running off the board or into a piece with no
  opening on that side is a **leak** (`linkwaterpipe_flow_step` 0x054F51): sfx 0xF, then the
  level starts again, presumably with the score cleared *(inferred from the state that follows,
  `linkwaterpipe_msg_leak` 0x055715)*.

## Controls

| Button | Action |
|--------|--------|
| D-pad | move the glove 1 px per frame, anywhere on the screen; the corner marks show the cell under it *(code, `linkwaterpipe_read_input` 0x054439; observed: Right held for 21 frames moved the glove x [0x16C6] from 0xA0 to 0xB5, one pixel a frame, and a 1-frame press moved it 1 px)*. An earlier note said "one cell" per press; that was wrong. |
| A | rotate the piece under the cursor *(observed)*; on the valve wheel, start the water *(code)* |
| B | no visible effect *(observed)* |
| Back | the shared "paused" box *(observed)* |

## Screens and modes

level n → play *(observed)*. A completed pipe, a time limit and the lifebuoys' use were not seen.

## Graphics

*(observed)* Shiny grey ribbed pipes, a teal tiled pool with a blurred underwater look, steel
frame with rivets, a cartoon duckling; brown wooden HUD plates with green digits.

## Sound

*(observed with `MYAC_SPU_TRACE=1`, 2 400 frames)* 49–63 sample starts per 300 frames, 16
distinct waves; none while the pause box was up.

## Unused content

None found by the dead-code/table scan ([tools/find_unused.py](../../tools/find_unused.py), 2026-12-08).

## Notes for ports

- 1-frame wait *(code)*.

### Code map

*(code, bank 2)*

| Routine or RAM | Address | Role |
|---|---|---|
| `linkwaterpipe_main` | 0x053D35 | per-frame handler; state [0x1601] |
| `linkwaterpipe_read_input` / `linkwaterpipe_press_a` | 0x054439 / 0x054AB5 | glove 1 px a frame; A turns a piece or opens the valve |
| `linkwaterpipe_random_turn` | 0x05428E | random start turn of a piece |
| `linkwaterpipe_flow_step` | 0x054F51 | water into the next cell: outlet, leak or fill |
| `linkwaterpipe_msg_leak` / `linkwaterpipe_msg_final_then_exit` | 0x055715 / 0x05421E | leak, then retry / final plaque and exit |
| [0x1601] / [0x1602] / [0x16C3] | RAM | state (10 banner, 0 play, 5/7/8 flowing, 1 outlet, 2 level done, 4 all done, −1 leak, −2 retry) / level 0–9 / score |
| 0x1619 + row × 8 + col | RAM | board (piece kind 1–9, −1 none); row 0 col 0 is the valve |
| [0x16C6] / [0x16C7] | RAM | glove x / y in pixels; cells 24 px from (0x3C, 0x22) |

## Open questions

- What do the lifebuoys count? (Answered: no time limit; the water runs after A on the valve
  *(code)*.)

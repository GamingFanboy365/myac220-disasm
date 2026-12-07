# Pocket Change (POCKET CHANGE)

Markers used below: *(observed)* = seen in `myac220emu` with the user's own dump; *(code)* = read
from the disassembly, with CPU addresses in the bank named; *(inferred)* = a conclusion not
checked directly.

## Overview

| | |
|---|---|
| Catalog number | 80 |
| Program ID | 0x12 |
| Flash bank | 1 |
| Menu path | Mini Game → PUZZLE, entry 14 of 36 ([docs/game-list.md](../../docs/game-list.md#mini-game--puzzle)) |
| Start it | `myac220emu ROM -c 80` |

A coin-counting puzzle against the clock: each task asks for a sum made with an exact number
of coins, and the player drops coins from a tray onto a blackboard *(observed)*. Program 0x12
also runs [Big Shot Checker](064-big-shot-checker.md), [Sea Fight](067-sea-fight.md),
[Brain Challenge](082-brain-challenge.md), [Robot War](056-robot-war.md),
[West Cowboy](061-west-cowboy.md), [Cups Changing](058-cups-changing.md),
[Polar Slot Machine](081-polar-slot-machine.md), [Mini Soccer](083-mini-soccer.md) and other
Mini Games.

Code entry points *(code, bank 1)*:

- `main` case 80 at 0x0C3BE5 calls **`pocketchange_main` (0x0BA541)**, then the battery icon
  routine, sets 0x1FEE and calls `wait_frames` (0x0CB886) with argument 2 (call at 0x0C3BEE).
- The twin case 180 at 0x0C3BF3 runs no game; it reads the return catalog from [0x215B] and
  calls `exit_to_catalog` ([docs/menu.md](../../docs/menu.md)).

## Gameplay

*(observed)*

- Top left: **Level 1** on a light-bulb arrow sign. A blue sign shows the current task, for
  example **1 / Coin Totaling / $ 50**. Below it a list of the level's tasks with the current
  one highlighted: 1 × $50, 1 × $10, 2 × $11, 2 × $11, 2 × $11, 2 × $15, 2 × $11.
- A green digital timer starts at **0:34** and counts down at about real time; it runs on
  across tasks (no time was added when a task was done).
- A wooden tray holds five coins marked 1, 5, 10, 20 and 50. A white hand points at one.
  The blackboard shows the running total (**$ 0**) and the coin count (**0 Coins**).
- A drops the pointed coin onto the board. The right coin finishes the task at once: $50 with
  the 50 coin, then $10 with the 10 coin, and the sign moved on to "2 Coin Totaling $ 11".
- Dropping more coins than the task allows shows **SORRY! YOU'VE BEYOND THE NUMBER OF COINS
  LIMIT.** in orange over the board.
- B clears the board back to $ 0 / 0 Coins.

## Controls

| Button | Action |
|--------|--------|
| Left / Right | move the hand along the coin tray *(observed)* |
| A | drop the pointed coin on the board *(observed)* |
| B | clear the board *(observed)* |
| Back | the shared "paused" box *(observed)* |

## Screens and modes

Play starts at once *(observed)*. The end of the level (all tasks done) and time-up were not
seen: the timer reached 0:01 at frame 2 100 of the generic run, when the pause box was opened.

## Graphics

*(observed)* Photo-style blackboard in a light wooden frame on a brown wooden desk; coin
pictures with a portrait-like relief; a dot-matrix timer in a green box.

## Sound

*(observed with `MYAC_SPU_TRACE=1`, 2 400 frames)* 118–142 sample starts per 300 frames, 20
distinct waves; none while the pause box was up.

## Unused content

None found; not searched.

## Notes for ports

- 2-frame wait *(code)*; the timer still showed real seconds *(observed)*.

## Open questions

- What happens at 0:00 and after the seventh task? How many levels are there, and does the
  timer change?

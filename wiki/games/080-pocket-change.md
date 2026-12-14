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

### Rules

*(code, bank 1)*

- **10 levels** ([0x1603] 0–9). Each level has its own time, from the table at 0xC252: **35, 45,
  65, 55, 75, 70, 85, 80, 105, 100 seconds** for levels 1–10. Level 1's 35 s matches the 0:34 seen
  just after the start.
- **Timer:** [0x1622] counts 30 game frames (one second at the 2-frame wait), then the seconds
  left [0x1623] go down by 1; each of the last 8 seconds plays sfx 0x10
  (`pocketchange_update_timer` 0x0BA319). The time is for the whole level, not per task.
- **Tasks:** the level's tasks get random amounts (`pocketchange_make_task_values` 0x0B9B3B,
  task kinds 0–6). A drops a coin from the hand position (sfx 0x37); when the total [0x160A] and
  the coin count [0x160B] both match the task, the board is cleared 20 frames later for the next
  task (`pocketchange_update_coins` 0x0B9E72).
- **Time up** (0:00): sprite set 0x5A, sfx 5, and after 60 frames state 2, which stops the music,
  fades out and **leaves to the catalog** (`pocketchange_draw_messages` 0x0BA35E,
  `pocketchange_main` 0x0BA570). There is no retry.
- **Level clear:** sprite set 0x57 with the level number and sfx 4; after level 10 set 0x58
  instead. The SORRY! ... COINS LIMIT message is one of the sets 0x5B/0x5C *(inferred)*.

## Controls

| Button | Action |
|--------|--------|
| Left / Right | move the hand along the coin tray *(observed)* |
| A | drop the pointed coin on the board *(observed)* |
| B | clear the board *(observed)* |
| Back | the shared "paused" box *(observed)* |

## Screens and modes

Play starts at once *(observed)*. All tasks done → level clear → next level (10 levels); 0:00 →
time-up message → exit to the menu *(code)*. Neither was seen in the emulator: the timer reached
0:01 at frame 2 100 of the generic run, when the pause box was opened.

## Graphics

*(observed)* Photo-style blackboard in a light wooden frame on a brown wooden desk; coin
pictures with a portrait-like relief; a dot-matrix timer in a green box.

## Sound

*(observed with `MYAC_SPU_TRACE=1`, 2 400 frames)* 118–142 sample starts per 300 frames, 20
distinct waves; none while the pause box was up.

## Unused content

None found by the dead-code/table scan ([tools/find_unused.py](../../tools/find_unused.py), 2026-12-08).

## Notes for ports

- 2-frame wait *(code)*; the timer still showed real seconds *(observed)*.

### Code map

*(code, bank 1)*

| Routine or RAM | Address | Role |
|---|---|---|
| `pocketchange_main` / `pocketchange_init` | 0x0BA541 / 0x0B9A2F | per-frame handler / set-up on entry (music 0x15) |
| `pocketchange_start` | 0x0B9D80 | state 0: play starts at once |
| `pocketchange_play` | 0x0BA47F | state 1: board, coins, HUD, result check |
| `pocketchange_setup_tasks` | 0x0B9D21 | the level's task list (random values) |
| `pocketchange_read_input` | 0x0B9D8A | Left/Right hand, A drops a coin, B clears the board |
| `pocketchange_draw_hud` | 0x0B9FF8 | numbers and the minutes:seconds timer |
| `pocketchange_do_pending_fade` | 0x0B9A03 | fade request in [0x1600] (100 in, 101 out) |
| [0x1601] | RAM | state |
| [0x1603] | RAM | level |
| [0x1607] | RAM | hand position |
| `pocketchange_update_coins` | 0x0B9E72 | dropping coins; task done test |
| `pocketchange_update_timer` | 0x0BA319 | seconds left; warning sfx |
| `pocketchange_draw_messages` | 0x0BA35E | time up, SORRY messages, level clear |
| `pocketchange_make_task_values` | 0x0B9B3B | random task amounts by task kind |
| [0x1608] | RAM | current task |
| [0x160A] / [0x160B] | RAM | board total / coin count |
| [0x1623] | RAM | seconds left |

## Open questions

- What follows the last level's clear banner (probably the exit *(inferred)*). (Answered: 10
  levels with their own times; 0:00 ends the game *(code)*.)

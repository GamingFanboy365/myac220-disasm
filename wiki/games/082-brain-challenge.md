# Brain Challenge (BRAIN CHALLENGE)

Markers used below: *(observed)* = seen in `myac220emu` with the user's own dump; *(code)* = read
from the disassembly, with CPU addresses in the bank named; *(inferred)* = a conclusion not
checked directly.

## Overview

| | |
|---|---|
| Catalog number | 82 |
| Program ID | 0x12 |
| Flash bank | 1 |
| Menu path | Mini Game → PUZZLE, entry 15 of 36 ([docs/game-list.md](../../docs/game-list.md#mini-game--puzzle)) |
| Start it | `myac220emu ROM -c 82` |

A quick arithmetic puzzle: on a 3 × 3 grid of numbers, walk a route from the highlighted
number where each step adds a fixed amount *(observed)*. The run showed only a round titled
**MATH**; whether other kinds of round follow was not determined. Program 0x12 also runs
[Pocket Change](080-pocket-change.md), [Big Shot Checker](064-big-shot-checker.md),
[Sea Fight](067-sea-fight.md), [Robot War](056-robot-war.md), [West Cowboy](061-west-cowboy.md),
[Cups Changing](058-cups-changing.md), [Polar Slot Machine](081-polar-slot-machine.md) and other
Mini Games.

Code entry points *(code, bank 1)*:

- `main` case 82 at 0x0C3C11 calls **`brainchallenge_main` (0x09D304)**, then the battery icon
  routine, sets 0x1FEE and calls `wait_frames` (0x0CB886) with argument 2 (call at 0x0C3C1A).
- The twin case 182 at 0x0C3C1F reads the return catalog from [0x215B] and calls
  `exit_to_catalog`.

## Gameplay

*(observed)*

- A title card **MATH** on a blue swirl background, then the puzzle screen: a black clock at
  top left starting at **1:00** and counting down at about real time, **MATH** at top right.
- The task line reads **Calculate the route +6** (the step changes per puzzle: +6, +1, +2 were
  seen). Below, nine number tiles; the current tile is gold, with small yellow arrows towards
  its neighbours.
- First puzzle: from 16, Down to 22, Down to 28, Left to 34, Up to 40 (each +6). After the fifth
  number a new puzzle appeared (+1, starting at 81).
- A step to a tile that is not current + step (82 → 85 on a +1 puzzle; 12 → 12 on a +2 puzzle)
  ended the puzzle at once and a new one appeared. No score, right/wrong mark or life counter
  was seen.

## Controls

| Button | Action |
|--------|--------|
| D-pad | step to the neighbouring tile *(observed)* |
| A, B | no effect seen *(observed)* |
| Back | the shared "paused" box *(observed)* |

## Screens and modes

MATH title → puzzles until the clock runs out *(observed up to 0:31 left)*.

In code *(bank 1)* a session is **three one-minute rounds**. Each round starts at a title card
and A picks one of three puzzle types at random: **LOGIC** ("Choose the result."), **MATH** (the
route puzzle above) or **MEMORY** ("Which tile is missing?"). When the clock reaches 0 the next
round's title follows; after the third round a **Summary** screen shows Correct, Incorrect,
Accuracy (correct × 100 / answered) and an **IQ Score**. Each solved puzzle adds 5, 4, 3, 2 or 1
IQ points when solved within 30, 60, 90, 120 or 160 counts of its own counter (nothing slower),
and the total is divided by 4 at the end. On the Summary A plays again and B leaves
(`brainchallenge_results` 0x09D05D). The clock drops one second every 31 calls, i.e. every 62
frames at the 2-frame wait: real time, as observed. The emulator reached the results screen at
frame 11 750 *(code and emulator)*.

*(code, bank 1, tenth pass)* The three puzzle types:

- **MATH:** a 3 × 3 grid; the route is one of 36 five-cell patterns (table 0xC40E, `brainchallenge_math_new_puzzle`
  0x09C0A8), and the step can be negative. Four right steps solve it (a right mark for 30 frames,
  Correct + 1, IQ points); a wrong step marks the wrong cell and shows a wrong mark for 30 frames,
  counts as Incorrect and ends the puzzle (`brainchallenge_math_show_result` 0x09BB37). The
  marks were not noticed in the observed run.
- **MEMORY:** a row of 2 tiles at first, 3 after 4 answered puzzles, 4 after 8 and 5 after 13
  (`brainchallenge_memory_new_puzzle` 0x09C50E). The row is shown for 30 frames, one tile is
  taken out, and the missing one is picked from three choices with Left/Right and A
  (`brainchallenge_memory_play` 0x09C18B).
- **LOGIC:** two puzzle makers: a chain of six symbols, each the last + 7 (+ 8 when that is a
  multiple of 6), the sixth to be chosen (`brainchallenge_logic_make_chain` 0x09C861); or two
  columns of three, each a symbol followed by +1 and +6 (or +6 and +1), the last to be chosen
  (`brainchallenge_logic_make_pairs` 0x09CA49).

## Graphics

*(observed)* Glossy light-blue tiles with white digits on a blue abstract background (curves and
a stylised DNA-like ribbon); italic white headings.

## Sound

*(observed with `MYAC_SPU_TRACE=1`, 2 400 frames)* 53–59 sample starts per 300 frames, 14
distinct waves; none while the pause box was up.

## Unused content

None found by the dead-code/table scan ([tools/find_unused.py](../../tools/find_unused.py), 2026-12-08).

## Notes for ports

- 2-frame wait *(code)*; clock at about real time *(observed)*.

### Code map

*(code, bank 1)*

| Routine or RAM | Address | Role |
|---|---|---|
| `brainchallenge_main` / `brainchallenge_init` | 0x09D304 / 0x09CD23 | per-frame handler (table 0xC69C) / set-up on entry |
| `brainchallenge_title` | 0x09CEAD | state 0: title card; A starts a random puzzle type |
| `brainchallenge_logic_puzzle` | 0x09CCE3 | state 1: LOGIC |
| `brainchallenge_math_puzzle` | 0x09C122 | state 2: MATH |
| `brainchallenge_memory_puzzle` | 0x09C58B | state 3: MEMORY |
| `brainchallenge_math_new_puzzle` / `brainchallenge_math_show_result` | 0x09C0A8 / 0x09BB37 | route from 36 patterns / right or wrong step |
| `brainchallenge_memory_new_puzzle` / `brainchallenge_memory_play` | 0x09C50E / 0x09C18B | 2–5 tiles / pick the missing tile |
| `brainchallenge_logic_make_chain` / `brainchallenge_logic_make_pairs` | 0x09C861 / 0x09CA49 | +7 chain / +1, +6 pairs |
| `brainchallenge_update_clock` | 0x09CFD4 | 1-minute clock; three rounds, then results |
| `brainchallenge_add_iq_points` | 0x09CF79 | IQ +5 … +1 by solving time |
| `brainchallenge_results` | 0x09D05D | state 4: Summary; A again, B leave |
| [0x1601] | RAM | state 0–5 |
| [0x1613] / [0x1614] | RAM | clock seconds / sub-counter (31 calls per second) |
| [0x160C] / [0x160D] | RAM | IQ points / time spent on the current puzzle |
| [0x1615] / [0x1616] / [0x1617] / [0x1618] | RAM | correct / incorrect / answered / accuracy % |
| [0x161C] | RAM | rounds played (3 per session) |

## Open questions

- None of the earlier questions is left: wrong answers are counted (Incorrect, lowering the
  Accuracy) but cost no time or points; the categories are LOGIC, MATH and MEMORY; the clock ends
  each round *(code)*. Still open: what unit the per-puzzle counter for IQ points uses.

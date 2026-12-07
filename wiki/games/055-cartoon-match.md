# Cartoon Match (CARTOON MATCH)

Markers used below: *(observed)* = seen in `myac220emu` with the user's own dump; *(code)* = read
from the disassembly, with CPU addresses in the bank named; *(inferred)* = a conclusion not
checked directly.

## Overview

| | |
|---|---|
| Catalog number | 55 |
| Program ID | 0x21 |
| Flash bank | 2 |
| Menu path | Mini Game → RELAX, entry 8 of 25 ([docs/game-list.md](../../docs/game-list.md#mini-game--relax)) |
| Start it | `myac220emu ROM -c 55` |

A stacking-and-matching puzzle with drum-shaped pieces, each printed with a cartoon animal face,
piled on five pedestals. The matching rule was not worked out. Program 0x21 also runs
[Homeward Journey](031-homeward-journey.md), [Minibee](053-minibee.md),
[Pirate Landing](255-pirate-landing.md) and other Mini Games.

Code entry points *(code, bank 2)*: case 55 of the program's main switch, at 0x080292, calls
**`cartoonmatch_main` (0x062C2A)**, then the frame wait with argument 2 (call at 0x08029B).

## Gameplay

*(observed)*

- "LEVEL 01" over five empty round pedestals. HUD in a tall golden panel at the left:
  **LEVEL 01**, **GOAL 1000**, **SCORE 0**, **TIME 1:30**.
- Stacks of drum pieces stand on the pedestals. Each drum shows one animal: a grey rhino or
  elephant face on red, an orange tiger or fox face on blue, and others.
- A yellow warning triangle appears above a pedestal before new drums drop on to it from the top.
  The stacks grow over time.
- A white arrow cursor points at a drum in a stack. The drums were seen moving between stacks
  (a single drum hovering above a stack and dropping on another), so pieces can be lifted and
  moved *(observed in the scripted run)*.
- No match was made: SCORE stayed 0 in 3 000 frames. The clock ran at real time (1:30 at frame
  250, 0:46 at frame 2 875). What happens at 0:00 or when a stack is too tall was not seen.

## Controls

| Button | Action |
|--------|--------|
| Left / Right | move the cursor between stacks *(observed)* |
| Up / Down | move the cursor up and down a stack *(observed)* |
| A | pick up / drop a drum *(inferred from the moving drums)* |
| B | not determined |
| Back (port C bit 11) | pause box with resume / exit; exit returns to the main menu (frame 1 078) *(observed)* |

## Screens and modes

LEVEL 01 → play *(observed)*. Goal, time-out and game over were not reached.

## Graphics

*(observed)* A jungle hut with a thatched roof, a toucan, tiki carvings and a stone head behind
five golden pedestals; glossy drum pieces; a golden totem-style HUD panel.

## Sound

*(observed with `MYAC_SPU_TRACE=1`)* About 200–290 sample starts per 500 frames through the whole
run; the idle run was almost the same (1 399 against 1 418), so most of it is music and timed
effects *(inferred)*.

## Unused content

None found.

## Notes for ports

- Frame wait argument 2 *(code)*.

## Open questions

- The match rule (how many drums of the same animal, in a stack or across stacks), points per
  match, and the fail condition.

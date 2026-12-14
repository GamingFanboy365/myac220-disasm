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

### Matching *(code, bank 2, seventh pass)*

- Each drum is one **part** of an animal. A stack makes a complete drum figure when one animal's
  parts 2, 1 and 0 lie in order from the bottom up; animals 6 and 7 have only two parts (1, 0)
  (`cartoonmatch_check_new_piece_match` 0x075ADE). The completed parts blink (sfx 0x17) and are
  removed.
- **Points:** a three-part figure scores **150**, a two-part one **100**. A figure completed by a
  drum the player dropped scores **200** instead while the chain flag [0x175D] is set; a drop that
  makes no match clears the flag (0x0739C6, 0x073B5C, 0x073CDA, 0x073E6C, 0x075C09).
- New drums are picked from rand(table 0x9B49 by level) + 1, so later levels bring more animals
  (0x063B06).
- **Moving drums.** Held drums move with the cursor, kept within x 0x3F–0x135 and y 0x0A–0xE5
  (`cartoonmatch_move_held_pieces` 0x075E0E). Released drums slide into the column of the target
  stack (x 0x59 + 0x34 per stack) and fall or rise into place, each one 0x10 higher than the last
  (`cartoonmatch_held_pieces_fall` 0x075F28, `cartoonmatch_held_pieces_rise` 0x076016,
  `cartoonmatch_update_dropped_pieces` 0x0760B4). When they meet a falling drum ([0x1757] = 1, set
  at 0x0638EC) they are pushed up ten times as fast (`cartoonmatch_held_pieces_rise_fast`
  0x076065).

## Controls

| Button | Action |
|--------|--------|
| Left / Right | move the cursor between stacks *(observed)* |
| Up / Down | move the cursor up and down a stack *(observed)* |
| D-pad held | the cursor speeds up: 3 pixels a frame, then 4, 6, 8 and 10 once held more than 10, 15, 20 and 25 frames *(code, `cartoonmatch_handle_input` 0x0635CE, sixth pass)* |
| A | pick up / drop a drum *(inferred from the moving drums)* |
| B | not determined (no named input routine was found for this game) |
| Back (port C bit 11) | pause box with resume / exit; exit returns to the main menu (frame 1 078) *(observed)* |

## Screens and modes

LEVEL 01 → play *(observed)*. Goal, time-out and game over were not reached in play. From the code
*(bank 2)*:

- The level is cleared as soon as the score [0x1605] reaches the goal [0x1604]
  (`cartoonmatch_check_goal` 0x073FE6).
- The clock [0x1603] counts down once a second (sound 0x30 near the end); at 0 the time-up message
  (sound 0x31) is followed by GAME OVER and the menu (`cartoonmatch_play` 0x062F1B,
  `cartoonmatch_msg_time_up` 0x063A09).
- The game is also over when all five stacks are higher than 12 drums (counting the drums about to
  fall) (`cartoonmatch_check_all_stacks_high` 0x064028), or, it seems, when the stacks can no longer
  take the new drums (`cartoonmatch_check_stacks_full` 0x063ECE *(inferred)*).
- **16 levels**: after the sixteenth clear a final message returns to the menu
  (`cartoonmatch_msg_level_clear` 0x063143). The state [0x1601] is 0 set-up, 1 banner, 2 play, 3
  level clear, 4 final, 5 time up, 6 game over.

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

### Code map

*(code, bank 2)*

| Routine or RAM | Address | Role |
|---|---|---|
| `cartoonmatch_main` | 0x062C2A | per-frame handler |
| `cartoonmatch_level_setup` | 0x062CF1 | state 0: HUD, pedestals, drums |
| `cartoonmatch_play` | 0x062F1B | state 2: clock, stacks, cursor |
| `cartoonmatch_check_goal` | 0x073FE6 | score ≥ goal → level clear |
| `cartoonmatch_check_all_stacks_high` | 0x064028 | all stacks > 12 → game over |
| `cartoonmatch_msg_level_clear` | 0x063143 | state 3; final after level 16 |
| `cartoonmatch_move_held_pieces` | 0x075E0E | held drums follow the cursor, within limits |
| `cartoonmatch_held_pieces_fall` / `_rise` / `_rise_fast` | 0x075F28 / 0x076016 / 0x076065 | released drums travel to the target stack |
| `cartoonmatch_update_dropped_pieces` | 0x0760B4 | steps released drums, puts them on the stack on arrival |
| [0x1601] | RAM | state 0–6 |
| [0x1602] | RAM | level, 0-based (16 levels) |
| [0x1603] | RAM | time left in seconds |
| [0x1604] / [0x1605] | RAM | goal / score |
| [0x172A]–[0x172E] | RAM | heights of the five stacks |
| [0x172F] | RAM | drums about to drop *(inferred)* |
| `cartoonmatch_handle_input` / `cartoonmatch_draw_cursor` | 0x0635CE / 0x0738D7 | the cursor at ([0x1738], [0x1739]); hold count [0x173A] |

## Open questions

- What sets the chain flag [0x175D] (it doubles points from the player's drops). (Answered: a match
  is one animal's parts stacked in order, 150 or 100 points; the fail conditions are the clock and
  the stack heights *(code)*.)

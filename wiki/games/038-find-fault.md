# Find Fault (FIND FAULT)

Markers used below: *(observed)* = seen in `myac220emu` with the user's own dump; *(code)* = read
from the disassembly, with CPU addresses in the bank named; *(inferred)* = a conclusion not
checked directly.

## Overview

| | |
|---|---|
| Catalog number | 38 |
| Program ID | 0x01 (the menu program itself) |
| Flash bank | 0 |
| Menu path | Mini Game → RELAX, entry 4 of 25 ([docs/game-list.md](../../docs/game-list.md#mini-game--relax)) |
| Start it | `myac220emu ROM -c 38` |

A spot-the-difference game: two nearly identical pictures are shown side by side and the player
points at the changes (the puzzle type was checked with a web search:
[Wikipedia, "Spot the difference"](https://en.wikipedia.org/wiki/Spot-the-difference)). Like
[Black Jack](039-black-jack.md), Mine and [Boxing](045-boxing.md), it runs inside the menu
program (program 0x01) without a bank switch.

Code entry points *(code, bank 0)*: the menu's screen dispatcher sends screen 38 to 0x0A1898,
which calls **`findfault_main` (0x0A134B)**, then the battery icon routine, then the frame wait
0x0A6E50 with argument 2 (call at 0x0A18A4).

## Gameplay

*(observed)*

- "LEVEL 01", then "START!". The two pictures are the two pages of an open book on a yellow
  background; the first level shows a red-roofed house with an arched window and white chimneys
  against a blue sky.
- HUD: **LEVEL 01** and **SCORE 00000** at top left, **LIVES 05** at top right; under the book a
  magnifying glass with **05** (the hints, see B below) and a long pink bar (a timer: it was
  slowly turning purple from the right over the 3 000-frame idle run *(observed)*).
- A pointer (a pink-tipped stylus) moves over the right-hand page. Pressing A where there is no
  difference costs a life: in the scripted run LIVES went 05 → 04 → 02 → 01 → 00 with A pressed on
  wrong spots, then **GAME OVER!**, then the main menu (log exit at frame 1 076).
- No difference was found in the runs, so the score for a find and the number of differences per
  picture were not seen.
- With no input, nothing was lost in 3 000 frames: the timer had not run out by then.
- **B is a hint** *(observed)*: B at frame 500 on level 1 put the magnifier on the arched window,
  the difference was then circled on both pages, and the magnifier count went 05 → 04 ([0x160B]
  5 → 4 at frame 501, the difference mask [0x160C] 0x9B → 0x9A, found count [0x1606] 0 → 1). The
  score stayed 00000. A at frame 700 on a wrong spot then took a life ([0x1609] 5 → 4 at frame
  759, LIVES 04).

### Rules

*(code, bank 0, fourth pass, unless marked)*

- **Differences:** each picture has a set of difference spots; at the start of a level some of them
  are chosen at random (rand(1000)) and kept as a bit mask [0x160C] (`findfault_pick_differences`
  0x0A0F04; how many are kept was not pinned). The observed mask 0x9B on level 1 has 5 bits set.
- **A** on a difference still to find clears its bit, adds **100** to the score (capped at 99999),
  plays sfx 0x0B and circles it (`findfault_mark_spot` 0x06F945); elsewhere it costs a life
  *(observed)*.
- **B** uses a hint when one is left: it marks the first difference not yet found, without score
  (`findfault_use_hint` 0x06FCF1). At the end of a level the differences not found are shown the
  same way (`findfault_reveal_rest` 0x0A1288).
- **Timer:** the bar shrinks one step every [0x160A] ticks, 0x20, 0x24, 0x28, 0x2C or 0x30 by the
  level number mod 10 (`findfault_set_timer_speed` 0x0A0FF7), with warning sounds near the end; when
  it runs out the level ends with a message (`findfault_update_timer` 0x07D706). The level end
  then takes **one life for each difference not found**, one every 20 ticks; at 0 lives the
  game-over message follows (`findfault_take_missed_lives` 0x0A12B8, sixth pass). The bar is
  drawn whole at the level start (`findfault_draw_time_bar` 0x07D63B) and taken away piece by
  piece.
- **Time bonus:** a level won in time gives a bonus that is counted into the score 10 points at a
  time (`findfault_count_time_bonus` 0x07E3CC; the bonus formula in `findfault_set_time_bonus`
  0x0A1116 was not pinned).

## Controls

| Button | Action |
|--------|--------|
| D-pad | move the pointer *(observed)* |
| A | mark the spot under the pointer *(observed: wrong spots cost a life)* |
| B | hint: the magnifier shows one difference, the count drops by one *(observed; code, `findfault_use_hint` 0x06FCF1)* |
| Back (port C bit 11) | pause box with resume / exit; exit returns to the main menu (frame 1 078) *(observed)* |

## Screens and modes

LEVEL 01 → START! → play → GAME OVER! → main menu *(observed)*. Level clear and time-out were not
reached in play. From the code *(bank 0)*:

- The game state [0x1600] is 0 level set-up, 1 play (sub-state 0 the LEVEL/START! intro, 1 play),
  2 messages (with sounds 0x48, 0x13, 0x12; game over leaves to the settings slot, catalog + 100), 3
  level end (`findfault_state_message` 0x0A11B9, `findfault_state_level_end` 0x0A130C).
- **10 levels**: after level 10 a final message is shown (`findfault_next_level` 0x0A117E).
- At the start of a game two random orders of the pictures 0–9 are drawn into 0x1623[0..19]; each
  level takes its picture from table 0x98B5 through that order (`findfault_shuffle_pictures`
  0x0A0DB9, `findfault_level_init` 0x0A1030). So a game shows ten pictures in random order, from a
  set of at least ten *(inferred from the table index)*.
- Both HUD counters start at 5: lives [0x1609] and the magnifier (hint) count [0x160B]
  (`findfault_new_game` 0x0A0EE9). *(Corrected: this note had the two words the other way round;
  the B and A test under Gameplay shows [0x160B] falling with a hint and [0x1609] with a wrong
  mark.)*

## Graphics

*(observed)* An open book with a grey border on a bright yellow background; painted scene
pictures; rainbow "LEVEL 01" / "START!" / "GAME OVER!" lettering.

## Sound

*(observed with `MYAC_SPU_TRACE=1`)* About 50–85 sample starts per 500 frames, 10 distinct waves
in the idle run.

## Unused content

None found.

## Notes for ports

- Runs in program 0x01; frame wait argument 2 *(code)*.
- A wrong mark costs one life *(observed)*.
- The pointer speed [0x1622] grows from 1 to 5 the longer the D-pad is held ([0x1621]) *(code,
  `findfault_input`)*. The pointer starts each level at (0xE8, 0x7E).

### Code map

*(code, bank 0)*

| Routine or RAM | Address | Role |
|---|---|---|
| `findfault_main` | 0x0A134B | per-frame handler (screen 38) |
| `findfault_new_game` / `findfault_shuffle_pictures` | 0x0A0EE9 / 0x0A0DB9 | counters, picture order |
| `findfault_level_init` | 0x0A1030 | state 0: picture, pointer, level data |
| `findfault_state_play` | 0x0A114F | state 1 |
| `findfault_input` / `findfault_move_pointer` | 0x06FEB9 / 0x06F894 | A mark, B hint, D-pad |
| `findfault_mark_spot` / `findfault_use_hint` | 0x06F945 / 0x06FCF1 | +100 per difference; hint |
| `findfault_pick_differences` | 0x0A0F04 | random choice of the picture's spots → mask [0x160C] |
| `findfault_set_timer_speed` / `findfault_update_timer` | 0x0A0FF7 / 0x07D706 | timer bar speed by level; time up |
| `findfault_count_time_bonus` | 0x07E3CC | time bonus into the score, 10 at a time |
| `findfault_state_message` | 0x0A11B9 | state 2 |
| `findfault_next_level` | 0x0A117E | level + 1; final after 10 |
| [0x1600] / [0x1603] | RAM | game state / sub-state |
| [0x1601] | RAM | level, 0-based (10 levels) |
| [0x1602] | RAM | picture number |
| [0x1607]/[0x1608] | RAM | pointer x/y |
| [0x1609] / [0x160B] | RAM | lives / magnifier (hint) count |
| [0x160C] / [0x1606] | RAM | differences still to find (bit mask) / found count |
| [0x1646]/[0x1647] | RAM | score (32-bit, at most 99999) |
| 0x1623[0..19] | RAM | picture order |
| `findfault_take_missed_lives` | 0x0A12B8 | time up: one life per difference not found |
| `findfault_draw_time_bar` / `findfault_draw_lives` / `findfault_draw_hints` | 0x07D63B / 0x07DA7C / 0x07DB14 | timer bar; LIVES digits; magnifier and its count |
| `findfault_draw_found_marks` / `findfault_animate_circle` / `findfault_animate_miss` | 0x07E48E / 0x07E69E / 0x07E53D | marks of found differences; the growing circle; the wrong-mark animation |
| `findfault_delay_tick` | 0x0A1332 | holds the tick at 0 while a message delay [0x1612] runs |
| [0x1620] | RAM | effect flags: bit 4 miss, bits 2–3 circle, bit 5 lives redraw, bit 6 hints redraw |
| [0x1614] | RAM | differences not found when the time ran out |

## Open questions

- How many differences each level keeps (five bits were set on level 1 in one run), and the
  time-bonus formula. (Answered: 100 points per find; B is a hint; the timer speed by level.)
- How many pictures there are in all (a game uses ten).

# Polar Bear (POLAR BEAR)

Markers used below: *(observed)* = seen in `myac220emu` with the user's own dump; *(code)* = read
from the disassembly, with CPU addresses in the bank named; *(inferred)* = a conclusion not
checked directly.

## Overview

| | |
|---|---|
| Catalog number | 439 |
| Program ID | 0x52 |
| Flash bank | 5 |
| Menu path | Mini Game → RELAX, entry 24 of 25 ([docs/game-list.md](../../docs/game-list.md#mini-game--relax)) |
| Start it | `myac220emu ROM -c 439` |

A whack-a-mole game on the ice: bears pop up out of holes in the snow and are hit with a wooden
mallet. The arcade Whac-A-Mole works the same way, with moles popping up at random to be hit with
a mallet (checked with a web search: [Wikipedia, "Whac-A-Mole"](https://en.wikipedia.org/wiki/Whac-A-Mole));
no link between the two was checked. Program 0x52 also runs [Fish Killer](430-fish-killer.md),
[Icecream](435-icecream.md), [Pinball](438-pinball.md),
[Color Stone Loops](442-color-stone-loops.md) and other Mini Games.

Code entry points *(code, bank 5)*: case 439 of the program's main switch, at 0x08FD19, calls
**`polarbear_main` (0x095A06)**, then the frame wait with argument 2 (call at 0x08FD22).

## Gameplay

*(observed)*

- "START!". HUD: **Score 0000** at top left, **Level 1** at top right, and an alarm clock with a
  long green time bar along the bottom that shrinks.
- A snowfield with **four** blue ice holes (top, left, right and bottom) and blue crystals. Bears
  in scarves pop out of the holes and sink back. An earlier version of this article counted "about
  seven" holes; the code keeps four hole records (`polarbear_reset_holes` 0x067A4B gives each of
  the 4 holes a random start delay) and the emulator screens show four *(code, observed)*.
- A red-and-brown wooden mallet stands over one hole at a time. Hitting a bear shows a dazed bear
  with **+100**; SCORE went up by 100 per hit (0900 after 2 875 frames in the scripted run).
- A run with D-pad moves but no A press at all kept SCORE at 0000 for 1 500 frames, so A strikes
  *(observed)*.
- The time bar was about a third gone at frame 2 875. The end of level 1 was not reached.

### Rules

*(code, bank 5)*

- **8 levels.** A level is cleared when the score reaches the level's target, read from the table
  at 0xE2A9: 1000, 2000, 3000, 4000, 5000, 6000, 7000, then 9800 for level 8 (compare at
  0x068127). The score starts again from 0 on each new level (0x066FB3 in `polarbear_level_clear`).
- A hit scores +100 when word +1 of the pop-up's record is 0xA0, else +150 (0x068114–0x068125; what that word holds was not followed). One pop-up kind takes
  100 away instead, but only while the score is above 99 (0x068200–0x068209); this answers the old
  question whether some pop-ups must not be hit.
- **Time.** The level time [0x1602] counts one per game frame (the loop waits 2 video frames, so 30
  game frames per second, *inferred* from the frame wait). Time is up when [0x1602] divided by the
  level's value from the table at 0xE308 passes 184 (`polarbear_update_clock` 0x066C7B); the values
  are 20, 20, 30, 30, 35, 40, 35, 30, so level 1 lasts about 185 × 20 = 3 700 game frames, about two
  minutes *(inferred from the frame wait)*. The time-up state 4 plays sfx 0x43 and leaves to the
  catalog after 7 banner frames (`polarbear_time_up` 0x06706A).
- Timed effects [0x1608] from some pop-ups last 200 game frames: while effect 7 runs the clock
  stops (sprite 0x8C is shown), and while effect 9 runs A strikes all four holes at once
  (`polarbear_strike` 0x06737C). Which pop-up gives which effect was not followed.
- After level 8 the game loads palette set 0x27, hides the play field and exits to the catalog
  (`polarbear_level_clear` 0x066F1C) *(code; the ending was not reached in the emulator)*.

## Graphics

*(observed)* A painted snowfield with turquoise ice holes, ice cubes and violet crystals, a wooden
signpost at top right, large cartoon bears, and purple pill-shaped HUD panels.

## Sound

*(observed with `MYAC_SPU_TRACE=1`)* About 140–190 sample starts per 500 frames through the
3 000-frame runs.

## Unused content

None found.

## Notes for ports

- Frame wait argument 2 *(code)*.

### Code map

*(code, bank 5)* One small frame-loop engine shared with the other games of this group (Polar Bear,
Icecream, Happy Smile, Funny Face, Earn Stars): on entry the game RAM 0x1600.. (0x97 words) is
cleared and the random generator seeded from the frame counter [0x2044]; then every frame the
screen set-up (only while [0x1600] is 0), input, update and drawing run.

| Routine or RAM | Address | Role |
|---|---|---|
| `polarbear_main` | 0x095A06 | per-frame handler |
| `polarbear_init` | 0x095A31 | RAM clear, srand, music 15 |
| `polarbear_screen_setup` | 0x066936 | palette, TEXT layer 0 map, start-up routines, fade-in |
| `polarbear_read_input` | 0x0669D8 | reads the D-pad and A |
| `polarbear_update` | 0x066A72 | game logic step *(inferred from its place in the frame)* |
| `polarbear_draw` | 0x066997 | sprite drawing |
| [0x1600] | RAM | frame counter (0 = set up the screen) |
| `polarbear_start_wait` | 0x066DCD | state 0: banner frames to 12, then play |
| `polarbear_play` | 0x066CDC | state 1: clock, then the hole and hit updates (0x0673FA, 0x067EE2) |
| `polarbear_update_clock` | 0x066C7B | level time and the end of the timed effects |
| `polarbear_level_clear` | 0x066F1C | state 3: next level, or the ending after level 8 |
| `polarbear_time_up` | 0x06706A | state 4: exit to the catalog |
| `polarbear_strike` | 0x06737C | A: hit the chosen hole (all four with effect 9) |
| `polarbear_reset_holes` | 0x067A4B | clears the hole records 0x160B.., random start delays |
| `polarbear_draw_time_bar` | 0x066AE4 | the time bar and clock |
| [0x1602] | RAM | level time (game frames) |
| [0x1603] | RAM | level − 1 (0–7) |
| [0x1604] | RAM | score |
| [0x1605] | RAM | play state |
| [0x1608] / [0x1609] | RAM | timed effect and its timer |
| [0x160A] | RAM | hole chosen with the D-pad (0–3) |

## Open questions

- Which pop-up kinds give +100, +150, −100 and the timed effects 6, 7 and 9; what effect 6 does.
- The ending after level 8 has not been seen in the emulator.

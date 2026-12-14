# Benthal Jewel (BENTHAL JEWEL)

Markers used below: *(observed)* = seen in `myac220emu` with the user's own dump; *(code)* = read
from the disassembly, with CPU addresses in the bank named; *(inferred)* = a conclusion not
checked directly.

## Overview

| | |
|---|---|
| Catalog number | 17 |
| Program ID | 0x02 |
| Flash bank | 0 (the menu bank) |
| Menu path | Mini Game → RELAX, entry 1 of 25 ([docs/game-list.md](../../docs/game-list.md#mini-game--relax)) |
| Start it | `myac220emu ROM -c 17` |

A falling-jewel puzzle under the sea: columns of three coloured jewels drop into a well. The
set-up is that of Sega's Columns (1990), where a falling column of three jewels is arranged so
that three or more of one colour line up and vanish (checked with a web search:
[Wikipedia, "Columns (video game)"](https://en.wikipedia.org/wiki/Columns_(video_game))); no link
between the two was checked. Program 0x02 also runs the carousel's [Tennis](010-tennis.md) and
[Golf](012-golf.md), and Shudu, Move Box, 100 Floor and [Linking Pet](018-linking-pet.md).

Code entry points *(code, bank 0)*: the menu's screen dispatcher sends screen 17 to 0x0A16FB,
which calls **`benthaljewel_main` (0x044650)**, then the battery icon routine, then the frame wait
0x0A6E50 with argument 1 (call at 0x0A170A).

## Gameplay

*(observed)*

- "LEVEL 1", then "START". HUD on the left: **LEVEL 1** and **SCORE 00000**. On the right: a
  framed **next piece** preview (three jewels) and, at the bottom, a blue capsule with a count
  (**× 0**).
- A tall well framed in white pipes fills the centre. Columns of three jewels (pink, purple, red,
  blue, green) fall slowly from the top; the order of the three changes while falling.
- In the scripted run (Left held often) the jewels piled up in the left-hand columns; no group of
  three lined up, so no clear and no score change was seen in 3 000 frames.
- With no input the columns piled up in the middle.

## Controls

| Button | Action |
|--------|--------|
| Left / Right | move the falling column *(observed)* |
| Left / Right (held) | repeat every 7 ticks after 8 *(code)* |
| A | cycle the three jewels of the falling column (sfx 9) *(code, `benthaljewel_rotate_column` 0x0470F8; the order changed during the runs)* |
| Down (held) | speeds up the fall *(code: shortens the fall timer [0x1602])* |
| B | use a capsule, when one is left *(code, `benthaljewel_use_capsule` 0x04721D)* |
| Up | not read in play *(code, `benthaljewel_play_input` 0x047965)* |
| Back (port C bit 11) | pause box "paused" with resume / exit; resume continues (seen at frame 900), exit returns to the main menu (frame 1 078) *(observed)* |

## Screens and modes

LEVEL 1 → START → play *(observed)*. Line clears, level-up and game over were not reached.

*(code, bank 0, fourth pass)* The falling column drops 5 pixels each time the fall timer runs out
(`benthaljewel_drop_column` 0x045DC4); the fall interval comes from a table by the level [0x1D50]
(`benthaljewel_fall_interval` 0x047954). On landing the lines through each landed jewel are checked
(`benthaljewel_land_column` 0x046F43). New columns get random colours (rand(6)) plus rare extras
chosen by rand(100) (`benthaljewel_make_next_column` 0x0460CB). B uses one capsule from a stock of
at most 8 ([0x1D4E]); its effect is one of two kinds chosen at random (rand(100) > 49), with sfx
0x0C or 0x0D. That [0x1D4E] is the HUD "× n" count is *inferred*.

*(code, bank 0, ninth pass)*

- **Scoring:** +10 per cleared jewel, capped at 99 999 (`benthaljewel_update_board` 0x0451B5).
- **Earning capsules:** every 5 cleared jewels fill one step of the capsule gauge ([0x1D4D]), and
  20 steps (100 jewels) give one capsule, up to 8, with sfx 0x0B (0x0451B5).
- **What a capsule does:** a sweeper crosses the fullest of the bottom three rows (rows 11–13; a
  tie between rows is settled by rand) at 2 pixels a frame and clears every jewel it passes, with
  sfx 0x0E (`benthaljewel_use_capsule` 0x04721D, `benthaljewel_update_capsule_sweep` 0x047327).
  The two random "effect kinds" are the two directions it comes from: leftward from x 0x14A or
  rightward from x −0x50.
- **The crossing creature:** from time to time a creature crosses one of the bottom four rows
  (row 13 − rand(4)), from either side at random, with sfx 0x0F. The next crossing comes
  (rand(30) + 10 + level / 2) seconds later. As it passes, each normal jewel has a 60 % chance of
  turning into a special jewel (7 for colours 0–1, 8 for 2–3, 9 for 4–5), with sfx 0x10, up to a
  count per level (`benthaljewel_start_creature` 0x0474D6, `benthaljewel_update_creature`
  0x0475C5). The crossings per level and the jewels each may change come from the table at
  0xBF89 (`benthaljewel_level_param` 0x044ECA).
- **Level goal:** the count of cleared jewels needed to finish a level comes from the table at
  0xBFD9 (`benthaljewel_level_goal` 0x044BE6); reaching it starts the next level.

## Graphics

*(observed)* An underwater scene (blue water, rocks, seaweed, a sunken skeleton) behind a
translucent well; faceted gem sprites; rainbow-coloured HUD lettering.

## Sound

*(observed with `MYAC_SPU_TRACE=1`)* About 180–205 sample starts per 500 frames through the run,
only 12–13 distinct waves: probably a looping tune *(inferred)*.

## Unused content

None found. The capsule counter (× 0) was never used, so the item it counts was not seen.

## Notes for ports

- Runs inside the menu bank; frame wait argument 1 *(code)*.

### Code map

*(code, bank 0)*

| Routine or RAM | Address | Role |
|---|---|---|
| `benthaljewel_main` | 0x044650 | per-frame handler (screen 17) |
| `benthaljewel_state_setup` | 0x044B0C | state 0, background and board, [0x1603] = 12, then state 1 |
| `benthaljewel_state_play` | 0x04517A | state 1, play routines every frame |
| `benthaljewel_play_queued_sfx` / `benthaljewel_sfx_timers` | 0x0487C1 / 0x0487F7 | six-channel sound queue (pending 0x1D86[n], sound 0x1D92[n], busy 0x1D80[n], timer 0x1D8C[n]) |
| [0x1600] | RAM | state (0 set-up, 1 play) |
| `benthaljewel_play_input` | 0x047965 | Left/Right, Down, A rotate, B capsule |
| `benthaljewel_rotate_column` / `benthaljewel_move_column` / `benthaljewel_drop_column` | 0x0470F8 / 0x045C1D / 0x045DC4 | falling column |
| `benthaljewel_use_capsule` | 0x04721D | B: one capsule (max 8); sweeps the fullest of rows 11–13 from a random side |
| `benthaljewel_update_board` | 0x0451B5 | every frame: board, +10 per jewel, capsule gauge (5 jewels a step, 20 steps a capsule) |
| `benthaljewel_update_capsule_sweep` | 0x047327 | the sweeper, 2 pixels a frame, clears what it passes |
| `benthaljewel_start_creature` / `benthaljewel_update_creature` | 0x0474D6 / 0x0475C5 | crossing creature, turns jewels into specials 7–9 |
| `benthaljewel_level_param` / `benthaljewel_level_goal` | 0x044ECA / 0x044BE6 | per-level crossings and changes (0xBF89) / jewels to clear (0xBFD9) |
| [0x1D4E] / [0x1D50] | RAM | capsules / level |
| [0x1D4D] / [0x1D52] / [0x1D54] | RAM | capsule gauge steps (0–19) / score / jewels cleared toward the goal |

## Open questions

- The fall intervals per level (the table read by `benthaljewel_fall_interval` 0x047954 was not
  read). (Answered: A rotates, Down speeds up the fall, B uses a capsule *(code)*; scoring, how
  capsules are earned and what they do *(code, ninth pass)*.)

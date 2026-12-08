# Sound (SOUND)

Markers used below: *(observed)* = seen in `myac220emu` with the user's own dump; *(code)* = read
from the disassembly, with CPU addresses in the bank named; *(inferred)* = a conclusion not
checked directly.

## Overview

| | |
|---|---|
| Catalog number | 460 |
| Program ID | 0x63 |
| Flash bank | 6 |
| Menu path | Main menu carousel → Education, entry 11 of 41 ([docs/game-list.md](../../docs/game-list.md#education)) |
| Start it | `myac220emu ROM -c 460` |

A listening quiz: an animal sound is played and the player picks the animal that makes it from
four pictures *(observed)*. It runs in bank 6 with its own copy of the quiz flow of
[Find The Largest Number](450-find-the-largest-number.md) (bank 7): same tick and cross strip,
fade and "paused" box, but bank-6 sound effects.

Program 0x63 also runs [What Goes Together](461-what-goes-together.md), [Learning School](492-learning-school.md), [Learning Stationery](493-learning-stationery.md), [Learning Colors](494-learning-colors.md) and [Learning Shape](495-learning-shape.md). Bank 6 has a single `main` whose switch holds the cases of all its program IDs (0x61, 0x62 and 0x63) *(code)*.

Code entry points *(code, bank 6)*: case 460 of the bank's main switch, at 0x034996, calls
**`sound_main` (0x032D2A)**, then `menu_draw_battery`, sets 0x1FEE and calls `wait_frames` (0x03ADB4) with
argument 2 (call at 0x03499F): the game logic runs every second frame. The twin case 560
at 0x0349A4 runs no game; it sets the next catalog from [0x215B] and calls `exit_to_catalog`.

## Gameplay

*(observed; idle and scripted-press runs)*

- Four animal pictures in rounded frames in a 2 × 2 grid over a meadow, with a speaker button in
  the middle. When a question starts, an animal sound begins on SPU channel 1 and the speaker shows
  sound waves; the sound was heard again during the question (for example 0x0D8F72 at frames 628 and
  728).
- Questions seen: dog, cat, panda, cow; elephant, cat, dog, frog; chick, rabbit, rooster, frog;
  sheep, tiger, panda, cow; elephant, tiger, dog, pig. A pink frame marks the chosen picture.
- A right answer (the tiger, fifth question) showed the tiger large on the pink balloon card also
  used by [Find The Differences](459-find-the-differences.md); the four wrong ones gave the cross.

## Controls

| Button | Action |
|--------|--------|
| Left / Right / Up / Down | move the frame; Left from the top-left picture went to the top-right one *(observed for Right, Down, Left)* |
| A | choose *(observed)* |
| Back | "paused" box *(observed)* |

## Screens and modes

Title card → questions *(observed)*. The "Achievement" screen was not reached in play.

In code *(bank 6)* the game has **3 units of 8 questions** (unit [0x1602] 0–2, question [0x1603]
0–7). Each right answer sets one bit in [0x1610 + unit]; after a unit the "Achievement" screen
shows one row per unit with a star per right answer, A (after 20 ticks) closes it, and after the
last unit the game returns to the menu (`sound_quiz_achievement` 0x038BC2, `sound_quiz_exit`
0x038E40). A wrong answer moves on to the next question with the cross; there is no retry
(`sound_quiz_next_question` 0x03980E). The question sub-state [0x1607] is 0 draw, 1 sound and
cursor, 2 check, 3 right-answer card, 4 record and next, 5 wrong.

## Graphics

*(observed)* Hills, trees and flowers behind pale frames; cartoon animals; a round pink speaker
button.

## Sound

*(observed with `MYAC_SPU_TRACE=1`)* 19–27 sample starts per 250 idle frames, no drop-out. Channel 1
carries the animal calls (0x0D746E, 0x0D8184, 0x0D8F72, 0x0D97A2, 0x0D5C8A, one per question).
Channel-0 effects differ from bank 7's: move 0x0DD204, choose 0x04ADB0, pause 0x03E8E6.

## Unused content

None found by the dead-code/table scan ([tools/find_unused.py](../../tools/find_unused.py), 2026-12-08).

## Notes for ports

- Logic every second frame (wait argument 2) *(code)*.
- Left/Right toggle the column and Up/Down the row of the 2 × 2 grid (so Left from the top-left
  picture reaches the top-right one) *(code, `sound_quiz_input` 0x0399D9)*. Key 0x0D (the exit key
  of the learning engines) fades out and leaves the game.
- This game and [What Goes Together](461-what-goes-together.md) are two copies of one picture-quiz
  engine; the Sound copy's routines are named `sound_quiz_*` to keep them apart from the SPU
  wrappers.

### Code map

*(code, bank 6)*

| Routine or RAM | Address | Role |
|---|---|---|
| `sound_main` | 0x032D2A | per-frame handler |
| `sound_quiz_question_update` | 0x032E92 | question sub-states 0–5 |
| `sound_quiz_play_sound` | 0x032F43 | speaker animation, animal sound every 40 ticks |
| `sound_quiz_input` | 0x0399D9 | grid cursor, A, exit key |
| `sound_quiz_check_answer` | 0x032F16 | answer field of the 5-word question record at 0x935E |
| `sound_quiz_achievement` | 0x038BC2 | star screen |
| [0x1600] | RAM | mode (0 title, then question rounds) |
| [0x1602] / [0x1603] | RAM | unit 0–2 / question 0–7 |
| [0x1605] / [0x1606] | RAM | 0x41 when A chose / chosen picture |
| [0x1607] | RAM | question sub-state |
| [0x160E] / [0x160F] | RAM | overlay (0x3F2 right, 0x3F3 wrong, 0x3F4 achievement) / overlay tick |
| [0x1610]–[0x1612] | RAM | right answers per unit, one bit per question |

## Open questions

- (Answered by the code: the sound replays by itself every 40 ticks while SPU channel 1 is idle;
  the input routine has no key for the speaker (`sound_quiz_play_sound`, `sound_quiz_input`).)

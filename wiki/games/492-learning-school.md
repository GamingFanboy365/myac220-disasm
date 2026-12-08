# Learning School (LEARNING SCHOOL)

Markers used below: *(observed)* = seen in `myac220emu` with the user's own dump; *(code)* = read
from the disassembly, with CPU addresses in the bank named; *(inferred)* = a conclusion not
checked directly.

## Overview

| | |
|---|---|
| Catalog number | 492 |
| Program ID | 0x63 |
| Flash bank | 6 |
| Menu path | Main menu carousel → Education, entry 38 of 41 ([docs/game-list.md](../../docs/game-list.md#education)) |
| Start it | `myac220emu ROM -c 492` |

A picture-card viewer with ten cards: classroom, library, sports field, hall, playground, math, science, music, language, art *(observed)*. It works exactly like
[Learning Fruits](481-learning-fruits.md), which describes the screen, controls and sound; only
the title card, the cards and the background differ.

Program 0x63 also runs [Sound](460-sound.md), [What Goes Together](461-what-goes-together.md), [Learning Stationery](493-learning-stationery.md), [Learning Colors](494-learning-colors.md) and [Learning Shape](495-learning-shape.md). Bank 6 has a single `main` whose switch holds the cases of all its program IDs (0x61, 0x62 and 0x63) *(code)*.

Code entry points *(code, bank 6)*: case 492 of the bank's main switch, at 0x034AB4, calls
**`learningschool_main` (0x036661)**, then `menu_draw_battery`, sets 0x1FEE and calls `wait_frames` (0x03ADB4) with
argument 2 (call at 0x034ABD): the game logic runs every second frame. The twin case 592
at 0x034AC2 runs no game; it sets the next catalog from [0x215B] and calls `exit_to_catalog`.

## Gameplay

*(observed, `-c 492 -f 1650` with A, 25 Right presses 50 frames apart, Left and Back)*

- Title card "Learning School" until about frame 175, then the ten cards in the order above; Right after the
  tenth gives the first again, Left steps back.
- Each card starts its own word sample on SPU channel 0 when it appears, as in Learning Fruits.
- The card labelled **language** shows a speech cloud with the Chinese characters 你好 *(observed,
  frame 650)*, which mean "hello" ([ChinesePod dictionary](https://chinesepod.com/dictionary/你好)).

## Controls

As in [Learning Fruits](481-learning-fruits.md#controls): Right next card, Left previous card, A
repeats the word, Back opens the "paused" box *(observed)*.

## Screens and modes

Title card → card viewer, wrapping round *(observed)*.

## Graphics

*(observed)* Background: purple stripes with faint school objects. Frame, word bar and arrow buttons as in Learning Fruits.

## Sound

*(observed with `MYAC_SPU_TRACE=1`)* Background music through the whole run; arrow click 0x04ADB0
and pause sound 0x03E8E6 as in Learning Fruits.

## Unused content

None found by the dead-code/table scan ([tools/find_unused.py](../../tools/find_unused.py), 2026-12-08).

## Notes for ports

- Logic every second frame (wait argument 2) *(code)*.

### Code map

*(code, bank 6)* This game's copy of the Learning card engine; RAM layout and sub-states as in
[Learning Fruits](481-learning-fruits.md#code-map). Up acts like Left and Down like Right; B is not
read *(code)*.

| Routine | Address | Role |
|---|---|---|
| `learningschool_main` | 0x036661 | per-frame handler |
| `learningschool_title` | 0x036707 | state 0: title card |
| `learningschool_viewer` | 0x036769 | state 1: card viewer |
| `learningschool_input` | 0x036943 | arrows, A, exit key |
| `learningschool_card_update` | 0x0367C2 | card sub-states 0–4 |

## Open questions

- See [Learning Fruits](481-learning-fruits.md#open-questions).

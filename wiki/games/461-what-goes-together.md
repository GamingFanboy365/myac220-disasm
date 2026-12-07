# What Goes Together (WHAT GOES TOGETHER)

Markers used below: *(observed)* = seen in `myac220emu` with the user's own dump; *(code)* = read
from the disassembly, with CPU addresses in the bank named; *(inferred)* = a conclusion not
checked directly.

## Overview

| | |
|---|---|
| Catalog number | 461 |
| Program ID | 0x63 |
| Flash bank | 6 |
| Menu path | Main menu carousel → Education, entry 12 of 41 ([docs/game-list.md](../../docs/game-list.md#education)) |
| Start it | `myac220emu ROM -c 461` |

An association quiz: an object is shown and the player picks, from three, the thing that goes with
it (for example a cap with a head) *(observed; the pairing rule inferred)*. Bank-6 sister of the
bank-7 quizzes; flow and feedback as in [Find The Largest Number](450-find-the-largest-number.md),
effects as in [Sound](460-sound.md).

Program 0x63 also runs [Sound](460-sound.md), [Learning School](492-learning-school.md), [Learning Stationery](493-learning-stationery.md), [Learning Colors](494-learning-colors.md) and [Learning Shape](495-learning-shape.md). Bank 6 has a single `main` whose switch holds the cases of all its program IDs (0x61, 0x62 and 0x63) *(code)*.

Code entry points *(code, bank 6)*: case 461 of the bank's main switch, at 0x0349AC, calls
**`whatgoestogether_main` (0x031723)**, then `menu_draw_battery`, sets 0x1FEE and calls `wait_frames` (0x03ADB4) with
argument 2 (call at 0x0349B5): the game logic runs every second frame. The twin case 561
at 0x0349BA runs no game; it sets the next catalog from [0x215B] and calls `exit_to_catalog`.

## Gameplay

*(observed; idle and scripted-press runs)*

- A large picture in a pink scalloped frame at the top, three choices in cloud bubbles at the
  bottom, a sunny sky and a hill. A white glove points at the chosen bubble.
- Questions seen: a cap (hand, head, foot); a microphone (a small microphone or toothbrush, nose,
  lips); a foot (socks,
  jeans, bow); eyes (shirt and tie, sunglasses, cap); musical notes (kite, ear, eyes).
- In a run pressing A every 120 frames, foot → socks, tooth → toothbrush and hand → mittens were
  marked right (tick on the purple strip; no big card). Unit 1 has eight objects (cap, microphone,
  foot, eyes, notes, tooth, jeans, hand); then the same "Achievement" star screen as in bank 7, and
  unit 2 shows an animal with three choices in a column at the right (cat → fish was right; monkey,
  pig, penguin, sheep, rabbit, panda followed).

## Controls

| Button | Action |
|--------|--------|
| Right | move the glove to the next bubble *(observed; a second Right 30 frames later was ignored)* |
| Left | back to the previous bubble *(inferred; the only Left press fell in a fade)* |
| Down | not determined (pressed only during a fade) |
| A | choose *(observed)* |
| Back | "paused" box *(observed)* |

## Screens and modes

Title card → 8 questions → "Achievement" → unit 2 *(observed)*.

## Graphics

*(observed)* Bright blue sky with sun rays, white clouds, a grassy hill; pictures in pink and
lilac scalloped frames.

## Sound

*(observed with `MYAC_SPU_TRACE=1`)* 38–47 sample starts per 250 idle frames, no drop-out. A press of
A starts 0x0DD204 and then 0x04ADB0 14 frames later; pause 0x03E8E6.

## Unused content

None found; not searched.

## Notes for ports

- Logic every second frame (wait argument 2) *(code)*.

## Open questions

- How many units are there?

# Colors (COLORS)

Markers used below: *(observed)* = seen in `myac220emu` with the user's own dump; *(code)* = read
from the disassembly, with CPU addresses in the bank named; *(inferred)* = a conclusion not
checked directly.

## Overview

| | |
|---|---|
| Catalog number | 458 |
| Program ID | 0x72 |
| Flash bank | 7 |
| Menu path | Main menu carousel → Education, entry 9 of 41 ([docs/game-list.md](../../docs/game-list.md#education)) |
| Start it | `myac220emu ROM -c 458` |

A colour quiz: an object is shown in a speech-bubble frame and the player picks its colour from
paint swatches *(observed)*. Flow, feedback and "Achievement" screen as in
[Find The Largest Number](450-find-the-largest-number.md). Not to be confused with
[Learning Colors](494-learning-colors.md), a card viewer.

Program 0x72 also runs [Find The Differences](459-find-the-differences.md), [Learning Rhythm](462-learning-rhythm.md), [Learning Time](463-learning-time.md), [Matching](464-matching.md), [Find The Word](465-find-the-word.md) and [Find The Law](466-find-the-law.md). Bank 7 has a single `main` whose switch holds the cases of all its program IDs (0x71, 0x72 and 0x73) *(code)*.

Code entry points *(code, bank 7)*: case 458 of the bank's main switch, at 0x034BE3, calls
**`colors_main` (0x025EE8)**, then `menu_draw_battery`, sets 0x1FEE and calls `wait_frames` (0x03D83F) with
argument 2 (call at 0x034BEC): the game logic runs every second frame. The twin case 558
at 0x034BF1 runs no game; it sets the next catalog from [0x215B] and calls `exit_to_catalog`.

## Gameplay

*(observed; idle, scripted-press and A-every-120-frames runs as for
[Find The Largest Number](450-find-the-largest-number.md#gameplay))*

- A large object in a pink speech-bubble shape at the left, and a column of three white buttons at
  the right, each with a brush stroke of one colour; a pink pencil marks the chosen one.
- Unit 1 objects: apple (blue, red, pink), watermelon (green, yellow, purple), balloon (red, blue,
  brown), banana, onion, ink bottle, cloud, peach. The answers looked for are the obvious ones: a
  cloud with white chosen gave a tick *(observed)*.
- After the "Achievement" screen, unit 2 shows two-coloured clothes (red dress with white dots,
  purple-and-green scarf, brown striped socks, shoes, mittens, hoodie, shirt, cap) with **four**
  swatches. Whether one or both colours must be picked was not determined (one tick seen, for the
  socks).

## Controls

| Button | Action |
|--------|--------|
| Up / Down, Left / Right | move the pencil; Left from the top wraps to the bottom *(observed)* |
| A | choose *(observed)* |
| Back | "paused" box *(observed)* |

## Screens and modes

Title card → 8 questions → "Achievement" → unit 2 with four swatches *(observed)*.

## Graphics

*(observed)* Pastel sky with a rainbow, clouds and curly vines; the object sits in a pink bubble;
swatches are rough brush strokes.

## Sound

*(observed with `MYAC_SPU_TRACE=1`)* 38–47 sample starts per 250 idle frames, no drop-out; move
0x0480B7, choose 0x04820B, pause 0x047565.

## Unused content

None found; not searched.

## Notes for ports

- Logic every second frame (wait argument 2) *(code)*.

## Open questions

- In unit 2, must the player pick both colours of a two-coloured object?

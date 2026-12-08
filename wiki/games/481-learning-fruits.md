# Learning Fruits (LEARNING FRUITS)

Markers used below: *(observed)* = seen in `myac220emu` with the user's own dump; *(code)* = read
from the disassembly, with CPU addresses in the bank named; *(inferred)* = a conclusion not
checked directly.

## Overview

| | |
|---|---|
| Catalog number | 481 |
| Program ID | 0x62 |
| Flash bank | 6 |
| Menu path | Main menu carousel → Education, entry 27 of 41 ([docs/game-list.md](../../docs/game-list.md#education)) |
| Start it | `myac220emu ROM -c 481` |

A picture-card viewer: one fruit at a time in a big frame with its English name below, spoken
when the card appears *(observed)*. There is no quiz and no score. The eleven Learning games of
program 0x62 and the four of program 0x63 (Learning School, Stationery, Colors, Shape) use the same
screen layout and controls (see the table at the end); this article describes it once.

Program 0x62 also runs [Learning Food](482-learning-food.md), [Learning Animals](483-learning-animals.md), [Learning Clothes](484-learning-clothes.md), [Learning Sports](485-learning-sports.md), [Learning Vegetables](486-learning-vegetables.md), [Learning Body](487-learning-body.md), [Learning Toys](488-learning-toys.md), [Learning Family](489-learning-family.md), [Learning Occupation](490-learning-occupation.md) and [Learning Transportation](491-learning-transportation.md). Bank 6 has a single `main` whose switch holds the cases of all its program IDs (0x61, 0x62 and 0x63) *(code)*.

Code entry points *(code, bank 6)*: case 481 of the bank's main switch, at 0x0349C2, calls
**`learningfruits_main` (0x034B28)**, then `menu_draw_battery`, sets 0x1FEE and calls `wait_frames` (0x03ADB4) with
argument 2 (call at 0x0349CB): the game logic runs every second frame. The twin case 581
at 0x0349D0 runs no game; it sets the next catalog from [0x215B] and calls `exit_to_catalog`.

## Gameplay

*(observed, `-c 481 -f 1650` with A, 25 Right presses 50 frames apart, Left and Back)*

- A title card ("Learning Fruits", fruit around a cloud) shows until about frame 175, then the
  first card: a white picture frame with a zigzag border, the fruit in the middle, and a purple
  bar below with the word between a left-arrow and a right-arrow button.
- **10 cards**, in this order: apple, banana, pear, peach, orange, grapes, watermelon,
  strawberry, pineapple, lemon. Right after lemon gives apple again; Left steps back (grapes →
  orange).
- Each new card starts its own word sample on SPU channel 0 about 40 frames after the press (apple
  0x041B66, banana 0x0427B8, orange 0x04509C ...); ten different samples repeat with the cards,
  so these are the spoken names *(inferred; the audio was not listened to)*.
- About 15 frames after a press the screen is dimmed and the pressed arrow button is lit green,
  then the new card appears.
- With no input the first card stays; no automatic advance in a 2 000-frame idle run.

## Controls

| Button | Action |
|--------|--------|
| Right | next card *(observed)* |
| Left | previous card *(observed)* |
| A | plays the word again *(observed: the apple sample restarted at frame 220)* |
| Up / Down | Up acts like Left (previous card), Down like Right (next card) *(code, `learningfruits_input` 0x034E40)* |
| B | not read *(code)* |
| Back | "paused" box with **resume** and **exit** *(observed, frame 1 580)* |

## Screens and modes

Title card → card viewer, wrapping round *(observed)*. No quiz, menu or end screen.

## Graphics

*(observed)* Background of broad horizontal bands in purple, orange, yellow and green with faint
fruit shapes; the picture frame is white with a red and green zigzag border and grey corner
pieces; the word in a dark serif type on the purple bar.

## Sound

*(observed with `MYAC_SPU_TRACE=1`)* Background music through a 2 000-frame idle run (34–59 sample
starts per 250 frames; nearly the same per-window counts as [Find The Largest Number](450-find-the-largest-number.md),
so probably the same tune stored again in bank 6 *(inferred)*). Channel 0: the word samples, the
arrow click 0x04ADB0 on each press and 0x03E8E6 when the pause box opens.

## Unused content

None found by the dead-code/table scan ([tools/find_unused.py](../../tools/find_unused.py), 2026-12-08).

## Notes for ports

- Logic every second frame (wait argument 2) *(code)*.
- The input routine works on virtual-key codes (`key_read_vk`): A, or key 0x0D (the port C bit 12
  key), sets the replay word; 0x0D alone also sets the exit request [0x1607], which leaves through
  `exit_to_catalog` *(code, `learningfruits_input`, `learningfruits_exit` 0x034E34)*. Which
  physical key gives 0x0D on the unit was not checked.

### Code map

*(code, bank 6)* Each of the fifteen Learning games has its own copy of this engine at its own
addresses (listed in each article); the RAM layout is the same in all.

| Routine or RAM | Address | Role |
|---|---|---|
| `learningfruits_main` | 0x034B28 | per-frame handler |
| `learningfruits_title` | 0x034BCE | state 0: title card for 60 ticks |
| `learningfruits_viewer` / `learningfruits_viewer_setup` | 0x034C2F / 0x034C4E | state 1 |
| `learningfruits_input` | 0x034E40 | arrows, A, exit key |
| `learningfruits_card_update` | 0x034C88 | card sub-states 0–4 |
| [0x1600] | RAM | frame counter (wraps 0x7D00 → 1) |
| [0x1601] | RAM | game state (0 title, 1 viewer) |
| [0x1602] / [0x1604] | RAM | animation frame / animation timer |
| [0x1603] | RAM | card 0–9 (wraps) |
| [0x1605] | RAM | card sub-state: 0 draw and fade in, 1 word sample, 2 animate and handle input, 3 light the arrow, 4 next card and fade out |
| [0x1606] | RAM | direction (0 previous, 1 next) |
| [0x1607] / [0x1608] / [0x1609] | RAM | exit request / replay word / change card |

## Shared engine: the Learning games

All fifteen have the same layout, frame, arrow bar and controls *(observed in each)*; they differ
in the card set, background colours and title card:

| Catalog | Game | Program | Cards |
|---|---|---|---|
| 481 | this game | 0x62 | apple, banana, pear, peach, orange, grapes, watermelon, strawberry, pineapple, lemon |
| 482 | [Learning Food](482-learning-food.md) | 0x62 | rice, hamburger, cake, bread, sausage, noodle, sandwich, cheese, cookies, pizza |
| 483 | [Learning Animals](483-learning-animals.md) | 0x62 | cat, dog, monkey, elephant, pig, sheep, cow, tiger, zebra, frog |
| 484 | [Learning Clothes](484-learning-clothes.md) | 0x62 | hat, shirt, dress, scarf, trousers, socks, shoes, glove, coat, T-shirt |
| 485 | [Learning Sports](485-learning-sports.md) | 0x62 | football, basketball, tennis, bowling, race, swimming, skiing, surfing, baseball, table tennis |
| 486 | [Learning Vegetables](486-learning-vegetables.md) | 0x62 | tomato, potato, mushroom, bean, pepper, onion, radish, eggplant, cucumber, pumpkin |
| 487 | [Learning Body](487-learning-body.md) | 0x62 | ear, eyes, nose, lip, tooth, hand, fist, elbow, leg, foot |
| 488 | [Learning Toys](488-learning-toys.md) | 0x62 | doll, balloon, yo-yo, robot, kite, ball, scooter, puzzle, blocks, popgun |
| 489 | [Learning Family](489-learning-family.md) | 0x62 | uncle, aunt, mother, father, son, daughter, grandmother, grandfather, brother, sister |
| 490 | [Learning Occupation](490-learning-occupation.md) | 0x62 | teacher, student, farmer, worker, driver, doctor, policeman, singer, nurse, waiter |
| 491 | [Learning Transportation](491-learning-transportation.md) | 0x62 | car, bus, jeep, bike, motorcycle, train, ship, truck, plane, taxi |
| 492 | [Learning School](492-learning-school.md) | 0x63 | classroom, library, sports field, hall, playground, math, science, music, language, art |
| 493 | [Learning Stationery](493-learning-stationery.md) | 0x63 | pen, pencil, pencil-box, eraser, paper, book, bag, ruler, notebook, ink |
| 494 | [Learning Colors](494-learning-colors.md) | 0x63 | red, black, white, green, yellow, blue, purple, gray, brown, pink |
| 495 | [Learning Shape](495-learning-shape.md) | 0x63 | triangle, rectangle, square, rhombus, trapezoid, circle, ellipse, sector, ring, heart |

## Open questions

- Which physical key produces virtual-key code 0x0D (exit request) on the unit. (Up, Down and B
  are settled above *(code)*.)

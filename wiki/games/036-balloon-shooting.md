# Balloon Shooting (BALLOON SHOOTING)

Markers used below: *(observed)* = seen in `myac220emu` with the user's own dump; *(code)* = read
from the disassembly, with CPU addresses in the bank named; *(inferred)* = a conclusion not
checked directly.

## Overview

| | |
|---|---|
| Catalog number | 36 |
| Program ID | 0x21 |
| Flash bank | 2 |
| Menu path | Mini Game → TABLE, entry 4 of 27 ([docs/game-list.md](../../docs/game-list.md#mini-game--table)) |
| Settings screen | none |
| Start the game directly | `myac220emu ROM -c 36` |

A shooting gallery by the sea: balloons drift across the sky and a boy behind a fence fires pellets
up at them *(observed)*.

Program 0x21 is shared with 13 other games: [Homeward Journey](031-homeward-journey.md), [Bubble Destroyer](032-bubble-destroyer.md), [Hare Fighter](033-hare-fighter.md), [Parking Lot](046-parking-lot.md), [Dogs](047-dogs.md), [Maze Combination](048-maze-combination.md), [Precipice](049-precipice.md), [Monkeys](051-monkeys.md), [Minibee](053-minibee.md), [Rolling Box](054-rolling-box.md), [Cartoon Match](055-cartoon-match.md), [Pool Party](243-pool-party.md), [Pirate Landing](255-pirate-landing.md). Games in one program share
its code and library routines *(code: one `main` dispatches all of them)*.

Code entry points *(code, bank 2)*:

- `main` case 36 at 0x0801DF calls **`balloonshooting_main` (0x05D4F7)**, then `menu_draw_battery`, sets
  0x1FEF and 0x1FEE (commit flags, [docs/memory-map.md](../../docs/memory-map.md)) and calls `wait_frames` (0x085C3C) with argument 1: game logic runs every frame (60 times a second).
- The twin case 136 at 0x0801F0 runs no game; it reads the return catalog from [0x215B] and calls
  `exit_to_catalog` ([docs/menu.md](../../docs/menu.md)).

## Gameplay

*(observed)*

- HUD: five red hearts (top left), **LEVEL 1** (top right), a counter **0/300** (bottom right).
- Green balloons and yellow balloons with pink stars float in from the sides. A fires a small red pellet
  upward from the boy. After one balloon burst the counter read **10/300**, so it counts points toward a
  level target of 300 *(inferred)*.
- Other falling objects were seen: an alarm clock and a red gift box.
- One heart turned blue during the scripted run (about frame 900); what took it was not seen.
- The [Denver GMP-270C games overview](https://cdn-reichelt.de/documents/datenblatt/E910/DENVER_GMP-270_GAMES.pdf) (a PDF on cdn-reichelt.de for another handheld that carries the same game titles) says the same: shoot the balloons coming from both sides; enough must burst to go on.

## Controls

| Button | Action |
|--------|--------|
| Left / Right | walk *(observed)* |
| A | shoot *(observed)* |
| B, Up, Down | no effect seen *(observed)* |
| Back (port C bit 11) | the shared "paused" box with resume / exit; Back at frame 800 opened it and A at 870 resumed play *(observed)* |

## Screens and modes

Play starts at once *(observed)*. Level end and game over were not reached.

## Graphics

*(observed)* Beach town: palm trees, a stone tiki head, a city skyline across the water, white fence along the bottom.

## Sound

*(observed with `MYAC_SPU_TRACE=1`, `-c 36 -f 2400`, no input)* Sample starts per 300 frames: 40, 53, 48, 48, 47, 46, 50, 77;
8 distinct waves; most started: 0x150DD1, 0x136037, 0x12D4F1. The starts never stop, so the music keeps going through the run (no drop-out).

## Unused content

None found; not searched.

## Notes for ports

- Logic every frame (wait argument 1) *(code)*.

## Open questions

- What the clock and the gift box do, and what costs a heart.
- Scores per balloon colour.

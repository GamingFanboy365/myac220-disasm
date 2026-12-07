# Bubble Destroyer (BUBBLE DESTROYER)

Markers used below: *(observed)* = seen in `myac220emu` with the user's own dump; *(code)* = read
from the disassembly, with CPU addresses in the bank named; *(inferred)* = a conclusion not
checked directly.

## Overview

| | |
|---|---|
| Catalog number | 32 |
| Program ID | 0x21 |
| Flash bank | 2 |
| Menu path | Mini Game → TABLE, entry 3 of 27 ([docs/game-list.md](../../docs/game-list.md#mini-game--table)) |
| Settings screen | none |
| Start the game directly | `myac220emu ROM -c 32` |

A ball-splitting game in a jungle: a girl at the bottom shoots a rope straight up, and a bouncing ball
that is hit splits into two smaller balls *(observed)*. This is the scheme of Mitchell's Pang / Buster
Bros. (1989), where harpooned balloons split into smaller ones (checked with a web search:
[Wikipedia, "Buster Bros."](https://en.wikipedia.org/wiki/Buster_Bros.)); no link between the two was
checked.

Program 0x21 is shared with 13 other games: [Homeward Journey](031-homeward-journey.md), [Hare Fighter](033-hare-fighter.md), [Balloon Shooting](036-balloon-shooting.md), [Parking Lot](046-parking-lot.md), [Dogs](047-dogs.md), [Maze Combination](048-maze-combination.md), [Precipice](049-precipice.md), [Monkeys](051-monkeys.md), [Minibee](053-minibee.md), [Rolling Box](054-rolling-box.md), [Cartoon Match](055-cartoon-match.md), [Pool Party](243-pool-party.md), [Pirate Landing](255-pirate-landing.md). Games in one program share
its code and library routines *(code: one `main` dispatches all of them)*.

Code entry points *(code, bank 2)*:

- `main` case 32 at 0x0801B3 calls **`bubbledestroyer_main` (0x066721)**, then `menu_draw_battery`, sets
  0x1FEE (commit flags, [docs/memory-map.md](../../docs/memory-map.md)) and calls `wait_frames` (0x085C3C) with argument 1: game logic runs every frame (60 times a second).
- The twin case 132 at 0x0801C1 runs no game; it reads the return catalog from [0x215B] and calls
  `exit_to_catalog` ([docs/menu.md](../../docs/menu.md)).

## Gameplay

*(observed)*

- HUD: **LEVEL 1** (left), score (centre), **LIVES 5** (right). "READY", then "GO!".
- One red ball bounces across the screen. A shoots a dotted rope with an arrow head straight up from the
  girl. When it hit the red ball, the ball became two small yellow balls and the score went 0 → 100
  (scripted run, about frame 500); a second hit gave 200.
- A ball touching the girl costs a life: LIVES 5 → 4 (about frame 840) → 3 (about frame 1 700).
- The [Denver GMP-270C games overview](https://cdn-reichelt.de/documents/datenblatt/E910/DENVER_GMP-270_GAMES.pdf) (a PDF on cdn-reichelt.de for another handheld that carries the same game titles) describes the same: burst all the bubbles with the rope; big bubbles leave more small ones.

## Controls

| Button | Action |
|--------|--------|
| Left / Right | walk *(observed)* |
| A | shoot the rope *(observed)* |
| B, Up, Down | no effect seen *(observed)* |
| Back (port C bit 11) | the shared "paused" box with resume / exit; Back at frame 800 opened it and A at 870 resumed play *(observed)* |

## Screens and modes

READY → GO! → play *(observed)*. Level clear and game over were not reached in 2 000 frames.

## Graphics

*(observed)* Painted rain-forest background, grass strip at the bottom; small girl sprite in a blue cap; the rope is a dotted pink line.

## Sound

*(observed with `MYAC_SPU_TRACE=1`, `-c 32 -f 2400`, no input)* Sample starts per 300 frames: 51, 56, 56, 55, 58, 54, 58, 56;
10 distinct waves; most started: 0x150DD1, 0x12C713, 0x152849. The three most started waves are the same as in [Precipice](049-precipice.md) (same program), so they probably share a tune *(inferred)*. No drop-out.

## Unused content

None found; not searched.

## Notes for ports

- Logic every frame (wait argument 1) *(code)*.

## Open questions

- How many splits a ball has, and how many balls a level holds.
- Are there items (none seen)?

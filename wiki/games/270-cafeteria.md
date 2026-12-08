# Cafeteria (CAFETERIA)

Markers used below: *(observed)* = seen in `myac220emu` with the user's own dump; *(code)* = read
from the disassembly, with CPU addresses in the bank named; *(inferred)* = a conclusion not
checked directly.

## Overview

| | |
|---|---|
| Catalog number | 270 |
| Program ID | 0x31 |
| Flash bank | 3 |
| Menu path | Mini Game → VENTURE, entry 16 of 21 ([docs/game-list.md](../../docs/game-list.md#mini-game--venture)) |
| Start it | `myac220emu ROM -c 270` |

A routing puzzle in a restaurant: diners walk in from the top, each with a bubble showing the
dish they want, and the player sets arrow switches on the floor so that they reach the table
serving that dish. Program 0x31 also runs [Water Rescue](273-water-rescue.md),
[Heroboy](276-heroboy.md), [IQ Cow](271-iq-cow.md), [Throw the Coins](285-throw-the-coins.md) and
other Mini Games (Silversphere, Bomb Chain Unlimited, Seven, Move Squares, Puzzle Ball, Hell
Marksman, Anti Gravity Robo, Airborne Alien, Gliding Apple Girl, Block Squad, Overmaze, Four
Boxes, Piggy Golf, Horse Racing).

Code entry points *(code, bank 3)*: case 270 of the program's main switch, at 0x0B3B5D, calls
**`cafeteria_main` (0x0A3225)**, then the frame wait with argument 2 (call at 0x0B3B66).

## Gameplay

*(observed)*

- A tiled restaurant floor seen from above. In the four corners are tables where chefs or
  diners sit with a dish: a pie/cake, a ham or steak, a cream cake and a roast fish (top left,
  top right, bottom left, bottom right). A kitchen counter with a **SCORE 000** panel is at the
  bottom.
- Three orange arrow tiles stand in a row across the middle of the room, at the ends of three
  walkways; each points up, down, left or right.
- Girls in aprons walk in through the door at the top centre, each with a bubble showing one of the
  dishes, and follow the walkways and the arrows.
- A diner who reaches the right table adds 1 to SCORE (with no input the arrows' starting
  directions happened to send three diners to the right tables: SCORE 003).
- The game ends with a blue oval **GAME OVER** sign (frame about 2 500 with no input, about
  1 375 in the scripted run with SCORE 000), then returns to the main menu (log: frame 2 598 and
  1 492). What triggers it (a wrong delivery, a number of misses, or a time limit) was not
  determined.

## Controls

| Button | Action |
|--------|--------|
| D-pad / A | the arrow tiles changed direction during the scripted D-pad and A presses *(observed)*; which button turns which arrow was not determined |
| B | no effect seen *(observed)* |
| Back (port C bit 11) | pause box with resume / exit; exit returns to the main menu (frame 1 078) *(observed)* |

## Screens and modes

Play → GAME OVER → main menu *(observed)*. No title or level screen was seen.

## Graphics

*(observed)* A busy pixel-art restaurant: turquoise checked floor, potted plants, tables with
food, a counter with plates, cups and a till at the bottom; small chibi diners with food bubbles.

## Sound

*(observed with `MYAC_SPU_TRACE=1`)* About 120–160 sample starts per 500 frames during play, 42
distinct waves in the scripted run (after GAME OVER the menu and other games' sounds are mixed
in).

## Unused content

None found.

## Notes for ports

- Frame wait argument 2 *(code)*.

### Code map

*(code, bank 3)*

| Routine or RAM | Address | Role |
|---|---|---|
| `cafeteria_main` / `cafeteria_init` | 0x0A3225 / 0x0A232E | per-frame handler / set-up on entry (music 0) |
| `cafeteria_setup_level` | 0x0A22A3 | state 399: next level, variables, state 400 |
| `cafeteria_state_play` | 0x0A2FB9 | state 400: game update (0x0A2CA2), banners, HUD |
| `cafeteria_handle_fade_request` | 0x0A223A | fade request in [0x1600] (0xBE in, 0xBF out) |
| [0x1601] | RAM | state (399 set-up, 400 play) |
| [0x1608] | RAM | level |

## Open questions

- The exact input mapping for the arrows; the game-over rule; whether speed or the number of
  diners rises with the score.

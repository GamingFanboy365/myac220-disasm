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
  1 492). It is triggered by **one wrong delivery**: in the no-input run the state [0x1601] went
  405 (play, frame 97) → 403 (wrong dish, frame 2 357, written in `cafeteria_diner_at_table`) →
  404 (GAME OVER, frame 2 477) → 406 (leave, frame 2 577) *(observed with `MYAC_WATCH=1601`)*.

### Rules

*(code, bank 3)*

- A diner who reaches a table: the right one adds 1 to SCORE [0x160B]; the wrong one plays sfx 4
  and ends the game (states 403 → 404 → 406) (`cafeteria_diner_at_table` 0x0A268F).
- When SCORE reaches the level's goal (table 0x8AB8) sfx 5 plays and the level is clear (state
  401, then set-up of the next level); after level 10 state 402 shows the all-clear banner and the
  game leaves to the menu. There are **10 levels**.
- Diners start at the door with a random dish after a random delay (`cafeteria_spawn_diner`
  0x0A258E) and turn at the arrows [0x1624]–[0x1626] (`cafeteria_move_diner` 0x0A27EB, sfx 6).

## Controls

| Button | Action |
|--------|--------|
| Up / Down | turn arrows 1 and 2 together, both up or both down (sfx 7) *(code; Up at frame 200 set [0x1625] and [0x1626] to 0x3E8 (up), observed)* |
| Left / Right | turn arrow 0 left or right *(code; Left at frame 300 set [0x1624] to 0x3EA (left), observed)* |
| A | not read by the play input routine *(code, `cafeteria_handle_input` 0x0A2F23)*; the earlier scripted run that saw arrows turn pressed the D-pad as well |
| B | no effect seen *(observed)* |
| Back (port C bit 11) | pause box with resume / exit; exit returns to the main menu (frame 1 078) *(observed)* |

## Screens and modes

LEVEL 1 banner (a blue oval in the middle of the room, frames 1–96) → play → GAME OVER → main
menu *(observed)*. No title screen.

In code the state [0x1601] (main's table 0x8BAA) is 399 level set-up, 400 level intro (the level
banner with its number, then 405), 401 level clear, 402 last level cleared, 403 wrong dish (a
banner, then 404), 404 GAME OVER, 405 play and 406 leave to the menu *(code; 399, 400, 405, 403,
404, 406 observed in that order)*.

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
| `cafeteria_state_level_intro` | 0x0A2FB9 | state 400: the scene and the level banner, then state 405 (was named `cafeteria_state_play`) |
| `cafeteria_state_run` | 0x0A320C | state 405: per-frame play (input, diners, drawing) |
| `cafeteria_handle_input` | 0x0A2F23 | Up/Down arrows 1 and 2, Left/Right arrow 0 |
| `cafeteria_update_diners` / `cafeteria_move_diner` | 0x0A2A98 / 0x0A27EB | diners walk and turn |
| `cafeteria_diner_at_table` | 0x0A268F | right table +1, wrong table → game over, level goal |
| `cafeteria_draw_scene` | 0x0A2CA2 | SCORE digits, diners, dishes, arrows |
| `cafeteria_state_level_clear` / `_all_clear` / `_wrong_dish` / `_game_over` | 0x0A30B4 / 0x0A310D / 0x0A315E / 0x0A31B6 | states 401–404 |
| `cafeteria_handle_fade_request` | 0x0A223A | fade request in [0x1600] (0xBE in, 0xBF out) |
| [0x1601] | RAM | state 399–406 (earlier listed as 399 set-up, 400 play) |
| [0x1608] | RAM | level |
| [0x160B] | RAM | SCORE |
| [0x1624]–[0x1626] | RAM | arrows 0–2 (0x3E8 up, 0x3E9 down, 0x3EA left, 0x3EB right) |

## Open questions

- Whether speed or the number of diners rises with the level; the level goals in table 0x8AB8.
  (Answered: Up/Down turn arrows 1 and 2, Left/Right arrow 0; one wrong delivery ends the game.)

# Super Pizza (SUPER PIZZA)

Markers used below: *(observed)* = seen in `myac220emu` with the user's own dump; *(code)* = read
from the disassembly, with CPU addresses in the bank named; *(inferred)* = a conclusion not
checked directly.

## Overview

| | |
|---|---|
| Catalog number | 227 |
| Program ID | 0x41 |
| Flash bank | 4 |
| Menu path | Mini Game → TABLE, entry 18 of 27 ([docs/game-list.md](../../docs/game-list.md#mini-game--table)) |
| Settings screen | none |
| Start the game directly | `myac220emu ROM -c 227` |

A copying game in a pizza shop: a finished pizza is shown on the right and a plain base on the left;
the player is to put the same toppings on the base before time runs out *(observed; the aim is from the
Denver list)*.

Program 0x41 is shared with 16 other games: [Cake Party](215-cake-party.md), [Cartoon Puzzle](216-cartoon-puzzle.md), [Good Fisherman](218-good-fisherman.md), [Jumping Eggs](219-jumping-eggs.md), [Motocross](220-motocross.md), [Open Gold Box](221-open-gold-box.md), [Seize Jewelry](222-seize-jewelry.md), [Super Brick](223-super-brick.md), [X Training](224-x-training.md), [Super Porter](225-super-porter.md), [Gas Station](226-gas-station.md), [Dodgeball](228-dodgeball.md), [Greedy Girl](229-greedy-girl.md), [Panda Labyrinth](230-panda-labyrinth.md), [Beach Volleyball](231-beach-volleyball.md), [Cake Store](232-cake-store.md). Games in one program share
its code and library routines *(code: one `main` dispatches all of them)*.

Code entry points *(code, bank 4)*:

- `main` case 227 at 0x08E44F calls **`superpizza_main` (0x084422)**, then `menu_draw_battery`, sets
  0x1FEE (commit flags, [docs/memory-map.md](../../docs/memory-map.md)) and calls `wait_frames` (0x03FFB8) with argument 2: game logic runs every second frame (30 times a second).
- The twin case 327 at 0x08E45D runs no game; it reads the return catalog from [0x215B] and calls
  `exit_to_catalog` ([docs/menu.md](../../docs/menu.md)).

## Gameplay

*(observed)*

- HUD: **LEVEL 1** (top left), **SCORE 0000** (top right), **TIME** with a pink bar that shrinks (bottom
  left), and a tray of eight slots (bottom right): shrimp and cheese, the rest marked "?".
- The model pizza on the right carries shrimps and cheese pieces. "START".
- A white glove cursor moves slowly with the D-pad. In the scripted runs no topping was picked up or
  placed (A on the tray and on the base had no visible effect), so placing toppings was not seen.
- The time bar emptied slowly (about a third gone after 1 300 frames).
- The [Denver GMP-270C games overview](https://cdn-reichelt.de/documents/datenblatt/E910/DENVER_GMP-270_GAMES.pdf) (a PDF on cdn-reichelt.de for another handheld that carries the same game titles) gives the D-pad to move, A to confirm and B to return; the closer the copy, the higher the
  score.

*(code, bank 4, tenth pass)*

- The D-pad moves the hand; A over the left pizza with a topping held places it (sfx 0x35)
  (`superpizza_hand_input` 0x083CAC, `superpizza_place_topping` 0x083E41). Once all are placed the
  result is counted up (`superpizza_count_result` 0x0841A3).

*(code, bank 4, eleventh pass)*

- **Trays.** The topping panel is seven trays plus one fixed sprite (0x84); each tray shows its
  count, and a tray with none left is drawn as the "?" sprite (0x83) (`superpizza_draw_trays`
  0x083B29; patched out, the panel at the bottom right goes *(observed)*). So the "?" slots are
  empty trays; on level 1 only the shrimp and cheese trays have toppings, which fits the panel
  seen.
- **Rating.** The result counts the similarity up as a 0–100 rating, drawn with a sign that is
  probably a percent sign *(inferred)*; 60 or more clears the level (banner 0x65, or 0x66 after
  level 8), less gives banner 0x68 (`superpizza_draw_rating` 0x084057).

## Controls

| Button | Action |
|--------|--------|
| D-pad | move the cursor *(observed)* |
| A | pick/place a topping, per the Denver list; not achieved here |
| B | return, per the Denver list; no effect seen *(observed)* |
| Back (port C bit 11) | the shared "paused" box with resume / exit; Back at frame 800 opened it and A at 870 resumed play *(observed)* |

## Screens and modes

START → play *(observed)*. Level end was not reached.

## Graphics

*(observed)* Shop counter with bottles behind, pink awning, chequered floor; two large pizza sprites; pink tray with topping icons.

## Sound

*(observed with `MYAC_SPU_TRACE=1`, `-c 227 -f 2400`, no input)* Sample starts per 300 frames: 48, 46, 47, 48, 49, 50, 48, 42;
13 distinct waves; most started: 0x18782D, 0x16FA85, 0x16FFD7. The starts never stop, so the music keeps going through the run (no drop-out).

## Unused content

None found by the dead-code/table scan ([tools/find_unused.py](../../tools/find_unused.py), 2026-12-08).

## Notes for ports

- Logic every second frame (wait argument 2) *(code)*.

### Code map

*(code, bank 4; Gold Miner template)* `superpizza_main` (0x084422) is the per-frame handler;
`superpizza_init` (0x08D724) runs on entry (music 0x0C); `superpizza_play_frame` (0x084403) is
state 0 of [0x1601]; `superpizza_handle_fade_request` (0x08D800) runs fades from [0x1600]. The
topping and scoring routines have not been named.

*(code, tenth pass)*

| Routine or RAM | Address | Role |
|---|---|---|
| `superpizza_hand_input` / `superpizza_place_topping` / `superpizza_count_result` | 0x083CAC / 0x083E41 / 0x0841A3 | hand / A places a held topping / result count |
| `superpizza_draw_trays` / `superpizza_draw_rating` | 0x083B29 / 0x084057 | seven trays, "?" when empty / the 0–100 rating, 60 to clear |
| [0x1619] / [0x160D] | RAM | selected tray / rating 0–100 |

## Open questions

- How a topping is picked up and how the similarity is scored. (Answered: the "?" slots are
  empty trays, and a rating of 60 or more clears the level *(code)*.)

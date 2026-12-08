# Hell Marksman

Markers used below: *(observed)* = seen in `myac220emu` with the user's own dump; *(code)* = read
from the disassembly, with CPU addresses in the bank named; *(inferred)* = a conclusion not
checked directly.

## Overview

| | |
|---|---|
| Catalog number | 269 |
| Program ID | 0x31 |
| Flash bank | 3 |
| Menu path | Mini Game → ACTION, entry 20 of 32 ([docs/game-list.md](../../docs/game-list.md)) |
| Settings screen | none |
| Start the game directly | `myac220emu ROM -c 269` |

A single-screen platform game in a haunted castle: a pink-haired archer shoots arrows at
jack-o'-lanterns that patrol stone ledges *(observed)*.

Program 0x31 is shared with 18 other games: Cafeteria, Iq Cow, Silversphere, Water Rescue, [Anti Gravity Robo](274-anti-gravity-robo.md), [Piggy Golf](275-piggy-golf.md), Heroboy, Bomb Chain Unlimited, Block Squad, Overmaze, Seven, Move Squares, Four Boxes, [Airborne Alien](283-airborne-alien.md), [Gliding Apple Girl](284-gliding-apple-girl.md), Throw The Coins, [Horse Racing](286-horse-racing.md), Puzzle Ball. Games in one program share
its code and library routines *(code: one `main` dispatches all of them)*.

Code entry points *(code, bank 3)*:

- `main` case 269 at 0x0B3B47 calls **`hellmarksman_main` (0x040000)**, then `menu_draw_battery`, sets
  0x1FEE (commit flags, [docs/memory-map.md](../../docs/memory-map.md)) and calls `wait_frames` (0x0AFF98) with argument 2: game logic runs every second frame (30 times a second).
- The twin case 369 at 0x0B3B55 runs no game; it reads the return catalog from [0x2161] and calls
  `exit_to_catalog` ([docs/menu.md](../../docs/menu.md)).

## Gameplay

*(observed)*

- "LEVEL 1". HUD at the top left: the archer's portrait, four hearts and a counter at 0. (Earlier
  play counted four hearts; the code draws **three** hearts, full or half, from a health of 0–6
  half hearts (`hellmarksman_draw_hearts` 0x03967A) *(code, bank 3)*, so the count above was
  probably the portrait frame or a miscount.)
- The room has a purple misty background with bare trees, rows of brown and lilac stone blocks
  held up by white columns, gravestones, cobwebs and dangling spiders. Pumpkins walk back and
  forth on the ledges.
- An arrow fired at a wall stays stuck in it as a thin line *(observed: after A at frame 300 a
  line stayed in the wall to the right at the archer's height)*.
- No pumpkin was hit and no heart was lost in 2 700 frames, so scoring and damage were not seen
  in play.
- *(code, bank 3)* The counter is the **score**: each enemy hit by an arrow adds a value by enemy
  type (table 0x00B47F) and may drop an item. Items: +100, +50 or +500 points, two timed effects
  (1 000 and 600 frames; the 600-frame one is drawn round the archer), and one half heart back (up
  to 6). An enemy touch costs half a heart and gives a short hurt time; with no health left the
  archer dies and the game is over (no lives). A level is cleared when every enemy is dead and no
  item is left on screen; there are **8 levels** (levels 4–8 scroll), then an all-clear banner and
  the menu.
- *(code)* Arrows: there are **11 arrow records**, reused in turn, so at most 11 arrows can stick
  at once and the twelfth shot takes the oldest. The archer's fall routine tests stuck arrows as
  floor (`hellmarksman_player_fall` 0x045C7A, `hellmarksman_check_arrow_footing` 0x0421F0), so
  the archer can stand on them.

the [Denver GMP-270C games overview](https://cdn-reichelt.de/documents/datenblatt/E910/DENVER_GMP-270_GAMES.pdf) (a PDF on cdn-reichelt.de for another handheld that carries the same game titles) gives the D-pad to move and A to shoot, and says the arrows both kill the devils and
help the player reach places that cannot otherwise be reached. The stuck arrows seen in the
emulator fit that, and the code confirms that they are footholds (see above).

## Controls

| Button | Action |
|--------|--------|
| Left / Right | walk *(observed)* |
| Up | jump *(observed: Up at frames 420–440 lifted the archer)* |
| A | shoot an arrow in the facing direction *(observed)* |
| B | no visible effect *(observed)* |
| Back | the shared "paused" box *(observed)* |

## Screens and modes

LEVEL 1 → play *(observed)*. In code: LEVEL n → play → level clear → next level (8 levels) → all
clear → menu; death → GAME OVER → menu *(code)*.

## Graphics

*(observed)* A gothic purple palette with stone tiles in two colours, columns, webs; small
sprites for the archer, pumpkins, spiders and arrows.

## Sound

*(observed with `MYAC_SPU_TRACE=1`)* 66–81 sample starts per 300 frames throughout. Most started
waves: 0x1D13D0, 0x1B5974, 0x1B5544.

## Unused content

Nothing confirmed. The dead-code/table scan ([tools/find_unused.py](../../tools/find_unused.py), 2026-12-08) lists one unreached 222-word routine in bank 3 (0x039900) that draws sprites and uses variables 0x19E3–0x19EE *(code)*. None of it was run, so whether it draws anything is not known; see [Games: unused content](../unused-content-games.md).

## Notes for ports

- Logic every second frame (wait argument 2).
- Bank 3 keeps the return catalog in RAM 0x2161 (bank 3 is shifted by 6 words,
  [docs/memory-map.md](../../docs/memory-map.md)).

### Code map

*(code, bank 3)*

| Routine or RAM | Address | Role |
|---|---|---|
| `hellmarksman_main` / `hellmarksman_init` | 0x040000 / 0x040051 | per-frame handler (table 0x00B53F) / set-up on entry |
| `hellmarksman_state_load_level` / `hellmarksman_load_level` | 0x0400BE / 0x0405D5 | state 5: level 0–7 maps and start |
| `hellmarksman_reset_level` | 0x0400EF | enemies, platforms, HUD from the level data |
| `hellmarksman_state_level_banner` | 0x0391FB | state 2: LEVEL n |
| `hellmarksman_state_play` / `hellmarksman_player_input` | 0x0408FB / 0x040B6B | state 1: play; A fires, Up jumps |
| `hellmarksman_update_arrows` / `hellmarksman_player_fall` | 0x03D958 / 0x045C7A | arrows; floor test incl. stuck arrows |
| `hellmarksman_arrow_hit_enemies` | 0x047B89 | score by enemy type; may drop an item |
| `hellmarksman_check_player_hit` / `hellmarksman_player_death` | 0x0473B4 / 0x03F4ED | half heart lost / death → game over |
| `hellmarksman_apply_item` | 0x044FAE | item effects (types 1–6) |
| `hellmarksman_check_level_clear` | 0x044053 | all enemies dead, no items left |
| `hellmarksman_state_level_clear` / `_all_clear` / `_game_over` | 0x0392EF / 0x03937A / 0x03926F | states 3, 4, −1 |
| [0x1601] | RAM | state (5 load, 2 banner, 1 play, 3 clear, 4 all clear, −1 game over) |
| [0x1602] / [0x1603] / [0x1605] | RAM | score / health in half hearts (0–6) / level 0–7 |
| [0x19EA] / [0x19EB] / [0x19EC] | RAM | player x / y / facing |
| 0x1646 / 0x19F6 / 0x1ADA | RAM | enemy records / 11 arrow records (next [0x1617]) / 8 item records |

## Open questions

- What the two timed items do (types 4 and 5 in `hellmarksman_apply_item`). (Arrows as footholds,
  the 11-arrow limit and the score counter are settled above *(code)*.)

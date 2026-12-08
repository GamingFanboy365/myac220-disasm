# Elvish Boy

Markers used below: *(observed)* = seen in `myac220emu` with the user's own dump; *(code)* = read
from the disassembly, with CPU addresses in the bank named; *(inferred)* = a conclusion not
checked directly.

## Overview

| | |
|---|---|
| Catalog number | 250 |
| Program ID | 0x11 |
| Flash bank | 1 |
| Menu path | Mini Game → ACTION, entry 17 of 32 ([docs/game-list.md](../../docs/game-list.md)) |
| Settings screen | none |
| Start the game directly | `myac220emu ROM -c 250` |

A side-scrolling platform game: a red-haired boy in green runs and jumps across tall chequered
pillars by the sea, shooting at birds *(observed)*.

Program 0x11 is shared with 10 other games: [Rally](041-rally.md), [GT Racing](042-gt-racing.md), Pair Match, [Jumping Mary](044-jumping-mary.md), Brick Blaster, [Gather Eggs](052-gather-eggs.md), Herculean Guy, Forest Adventure, [Japanese Sumo](260-japanese-sumo.md), Paper Planes. Games in one program share
its code and library routines *(code: one `main` dispatches all of them)*.

Code entry points *(code, bank 1)*:

- `main` case 250 at 0x0C3D90 calls **`elvishboy_main` (0x0CB8C7)**, then `menu_draw_battery`, sets
  0x1FED and 0x1FEE (commit flags, [docs/memory-map.md](../../docs/memory-map.md)) and calls `wait_frames` (0x0CB886) with argument 1: game logic runs every frame.
- The twin case 350 at 0x0C3DA1 runs no game; it reads the return catalog from [0x215B] and calls
  `exit_to_catalog` ([docs/menu.md](../../docs/menu.md)).

## Gameplay

*(observed)*

- HUD: **LIFE 3** with three hearts at the top left and **SCORE 0000** at the top right.
- The ground is a row of tall pink-and-blue chequered pillars with gaps between them, decorated
  with sunflowers and red flowers; a city skyline and the sea lie behind. The view scrolls right
  as the boy advances.
- Dark birds swoop in; a yellow spinning star sits on one pillar; a coin was seen floating.
- A heart was lost at about frame 2200 and LIFE went from 3 to 2 at about frame 2350, after
  which the hearts were full again. In code the hearts are hit points within one life: an enemy
  touch costs a heart and gives a short invulnerability; with no hearts left the boy dies and a
  life is lost; falling into a gap (Y > 0x12C) costs a life at once. No lives left → GAME OVER and
  the menu *(code, bank 1, `elvishboy_player_hit` 0x0A5AB9, `elvishboy_player_dying` 0x0A4A7F,
  `elvishboy_check_fall` 0x0A4E6B)*. The observed life loss after a single heart was probably a
  fall *(inferred)*.
- Items *(code, `elvishboy_pickup_items` 0x0A5927)*: an extra life (up to 8), points (score up to
  9 999), a power-up, and a heart (up to 5).
- The score stayed at 0; no level end was reached.

the [Denver GMP-270C games overview](https://cdn-reichelt.de/documents/datenblatt/E910/DENVER_GMP-270_GAMES.pdf) (a PDF on cdn-reichelt.de for another handheld that carries the same game titles) gives the D-pad to move, A to jump and B to shoot.

## Controls

| Button | Action |
|--------|--------|
| Left / Right | walk *(observed)* |
| A | jump *(observed: the boy was in the air during the A presses)* |
| B | shoot: a small blue ring flies forward *(observed at frames 1600 and 1700)* |
| Back | the shared "paused" box *(observed)* |

## Screens and modes

Play starts at once *(observed)*.

## Graphics

*(observed)* Bright blue sky with large white clouds, chequered pillars, a far-off city and
sea; small sprites with dark outlines.

## Sound

*(observed with `MYAC_SPU_TRACE=1`)* 95–112 sample starts per 300 frames throughout. Wave
0x1C18EF started most often (291 times).

## Unused content

None found by the dead-code/table scan ([tools/find_unused.py](../../tools/find_unused.py), 2026-12-08).

## Notes for ports

- Logic every frame (wait argument 1). The `main` case sets all three commit flags.

### Code map

*(code, bank 1; the six-state level frame shared with Forest Adventure, Magnet Boy, Paper Planes
and Highway Racing)*

| Routine or RAM | Address | Role |
|---|---|---|
| `elvishboy_main` / `elvishboy_init` | 0x0CB8C7 / 0x0CB8FC | per-frame handler / set-up on entry |
| `elvishboy_run_state` | 0x0CB968 | state switch (table 0xA106) |
| `elvishboy_setup_level` / `elvishboy_level_intro` | 0x0C900C / 0x0C30CB | states 0 and 1 |
| `elvishboy_read_keys` / `elvishboy_player_update` | 0x0C6038 / 0x0A46D9 | state 2: keys, move, jump, fall |
| `elvishboy_player_hit` / `elvishboy_player_land` | 0x0A5AB9 / 0x0A4A2D | heart lost; no hearts → dying |
| `elvishboy_player_dying` / `elvishboy_check_fall` | 0x0A4A7F / 0x0A4E6B | life lost; none left → state 3 |
| `elvishboy_pickup_items` | 0x0A5927 | extra life, points, power-up, heart |
| `elvishboy_game_over_exit` / `elvishboy_level_clear` / `elvishboy_all_clear_exit` | 0x0C313E / 0x0C31B9 / 0x0C323D | states 3, 4, 5 |
| [0x1600] / [0x1602] | RAM | state 0–5 / level |
| [0x19CD] | RAM | player action (5 dying, 6 respawn) |
| [0x19D2] / [0x19D3] / [0x19D4] | RAM | lives (max 8) / hearts (max 5) / score (max 9 999) |
| [0x19D5]–[0x19D8] | RAM | screen X/Y, map X/Y |
| [0x19DD] | RAM | invulnerability count after a hit |

## Open questions

- Do shot birds score, or only point items (which do *(code)*)? How long is a level, and how many
  levels are there?

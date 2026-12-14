# Robot War

Markers used below: *(observed)* = seen in `myac220emu` with the user's own dump; *(code)* = read
from the disassembly, with CPU addresses in the bank named; *(inferred)* = a conclusion not
checked directly.

## Overview

| | |
|---|---|
| Catalog number | 56 |
| Program ID | 0x12 |
| Flash bank | 1 |
| Menu path | Mini Game → ACTION, entry 3 of 32 ([docs/game-list.md](../../docs/game-list.md)) |
| Settings screen | none |
| Start the game directly | `myac220emu ROM -c 56` |

A top-down tank battle in a closed metal arena: the player's white tank fights green enemy tanks
that enter from the edges *(observed)*.

Program 0x12 is shared with 14 other games: 30 Degree, [Cups Changing](058-cups-changing.md), Paopao, [West Cowboy](061-west-cowboy.md), Big Shot Checker, Happy Night, Bumper Balls, Sea Fight, [Highway Racing](068-highway-racing.md), [Track Racing](069-track-racing.md), Pocket Change, [Polar Slot Machine](081-polar-slot-machine.md), Brain Challenge, [Mini Soccer](083-mini-soccer.md). Games in one program share
its code and library routines *(code: one `main` dispatches all of them)*.

Code entry points *(code, bank 1)*:

- `main` case 56 at 0x0C3ADA calls **`robotwar_main` (0x03D98B)**, then `menu_draw_battery`, sets
  0x1FEE (commit flags, [docs/memory-map.md](../../docs/memory-map.md)) and calls `wait_frames` (0x0CB886) with argument 2: game logic runs every second frame (30 times a second).
- The twin case 156 at 0x0C3AE8 runs no game; it reads the return catalog from [0x215B] and calls
  `exit_to_catalog` ([docs/menu.md](../../docs/menu.md)).

## Gameplay

*(observed)*

- "STAGE 1" is shown over the arena. HUD: **STAGE** with a small bar at the top left, **SCORE
  0000** in the middle, **LIFE 3** at the top right.
- The arena is a blue tiled floor with dark walls, two grey blocks and a pair of cyan pads near
  the middle. Enemy tanks enter from gates in the walls and fire orange shells.
- Each enemy tank destroyed gave **5** points (0005, 0010, 0015 in the generic run).
- When the player's tank is hit it explodes and a new one appears at the bottom gate; LIFE goes
  down by one. An early run reported play going on at LIFE 0 and no game over; later runs and the
  code show otherwise: LIFE 0 is the last tank, and losing it sets the game-over flag, shows
  GAME OVER and returns to the menu *(code, `robotwar_player_hit` 0x03C8F3 and
  `robotwar_stage_banners` 0x03D5D8, bank 1; emulator, no input: lives 3 → 2 → 1 → 0 → −1 at
  frames 893, 1311, 1681, 1955, menu at frame 2236)*.

the [Denver GMP-270C games overview](https://cdn-reichelt.de/documents/datenblatt/E910/DENVER_GMP-270_GAMES.pdf) (a PDF on cdn-reichelt.de for another handheld that carries the same game titles) gives the D-pad as moving the tank and A as shooting, and the aim as defeating every
soldier or boss of each level.

## Controls

| Button | Action |
|--------|--------|
| D-pad | move the tank; it turns to face the direction pressed *(observed: Up, then Right)* |
| A | fire in the facing direction *(observed: A at frame 420 fired right and destroyed a tank, +5)* |
| B | no visible effect *(observed)* |
| Back | the shared "paused" box *(observed)* |

## Screens and modes

STAGE 1 → play → GAME OVER → main menu *(observed; see Sound)*. No stage clear was reached in
play. In code there are **4 stages** ([0x1618] 1–4, each with its own parameters); after a stage
clear the banner blinks for 0x78 frames and the next stage starts, and after stage 4 the game
leaves to the menu *(code, bank 1)*.

*(Ninth pass, code.)* A stage sends **20** enemy tanks on stage 1 and **25** on stages 2–4, at most
3 on the arena at a time, entering at free gates; destroyed tanks are replaced until all have been
sent (`robotwar_enemies_update` 0x037C6C, [0x1624] sent / [0x1604] per stage). Then the stage's
last fight starts (`robotwar_play_b`), and when that opponent is destroyed the stage-clear banner
follows (`robotwar_play_b_frame` 0x03BA4B). Each tank destroyed gives +5
(`robotwar_enemy_shell_hits` 0x032936); tanks fire every 85–234 frames
(`robotwar_enemy_fire_timer` 0x034ADA).

## Graphics

*(observed)* A dark steel frame round a blue grid floor lit from the top left; small tank sprites
in eight facings; orange shells, small and large explosions.

## Sound

*(observed with `MYAC_SPU_TRACE=1`, `-c 56 -f 2700`, no input)* 107–126 sample starts per 300
frames to frame 2100, then 90 and 85: no drop. In this run LIFE was 0 by frame 1800, **GAME OVER**
showed at about frame 2000 and the game went back to the main menu by frame 2200, so the last
windows are mostly the menu music. An earlier emulator build lost the music when a song looped
(6–8 starts per 300 frames from frame 2100 in that run); that was the emulator, not the game, and
is fixed ([docs/spu.md](../../docs/spu.md) §7). Most started waves: 0x1C6F3F, 0x1C503F, 0x1E8E5F.

## Unused content

Nothing confirmed. The dead-code/table scan ([tools/find_unused.py](../../tools/find_unused.py), 2026-12-08) lists five large routines inside the engine in bank 1 (0x0358C2, 7 165 words with a 730-word stack frame; 0x0353F8; 0x034DAC/0x0350D2; 0x0374BF and 0x0376A1, which read the D-pad and A into the game record at [0x218A]) that nothing reaches *(code)*. None of it was run, so whether it draws anything is not known; see [Games: unused content](../unused-content-games.md).

## Notes for ports

- Logic every second frame (wait argument 2).

### Code map

*(code, bank 1; all variables in the record at 0x1600, pointer [0x218A])*

| Routine or RAM | Address | Role |
|---|---|---|
| `robotwar_main` / `robotwar_init` | 0x03D98B / 0x03CB95 | per-frame handler (table 0xB2FA) / set-up on entry |
| `robotwar_stage_setup` | 0x03D359 | once per stage: music, palettes, arena map |
| `robotwar_setup_stage1` … `4` | 0x03D024 … 0x03D282 | per-stage parameters |
| `robotwar_stage1_frame` … `4` | 0x03D88F … 0x03D94C | stage frames (identical bodies) |
| `robotwar_play_a` / `robotwar_play_b` | 0x03820B / 0x03BB4E | play frame; b only when [0x1623] = 1 |
| `robotwar_player_update` / `robotwar_read_dpad` | 0x03CA0C / 0x03BF50 | the player's tank |
| `robotwar_player_fire` | 0x03C536 | A fires a shell |
| `robotwar_player_hit` | 0x03C8F3 | explosion; lives−1, below 0 → game over |
| `robotwar_stage_banners` | 0x03D5D8 | STAGE banners, stage clear, game over |
| `robotwar_enemies_update` / `robotwar_enemy_spawn` | 0x037C6C / 0x030000 | 3 tanks at a time; 20 or 25 per stage |
| `robotwar_enemy_shell_hits` / `robotwar_enemy_fire_timer` | 0x032936 / 0x034ADA | +5 a tank / shots every 85–234 frames |
| `robotwar_play_b_frame` | 0x03BA4B | the stage's last opponent; stage clear |
| [0x1624] / [0x1604] / [0x1623] | RAM | tanks sent / tanks per stage / last-fight flag |
| `robotwar_draw_hud` | 0x03CE0A | STAGE, SCORE, LIFE |
| [0x1618] | RAM | stage 1–4 (5 = leave) |
| [0x160B] | RAM | lives (3) |
| [0x1602] | RAM | game-over flag |

## Open questions

- What the stage's last opponent looks like. (Answered: 20 tanks on stage 1, 25 on stages 2–4,
  then a last fight; LIFE 0 is the last tank; 4 stages *(code)*.)
- Do the cyan pads or grey blocks do anything (cover, power-ups)?

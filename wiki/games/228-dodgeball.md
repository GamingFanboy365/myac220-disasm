# Dodgeball

Markers used below: *(observed)* = seen in `myac220emu` with the user's own dump; *(code)* = read
from the disassembly, with CPU addresses in the bank named; *(inferred)* = a conclusion not
checked directly.

## Overview

| | |
|---|---|
| Catalog number | 228 |
| Program ID | 0x41 |
| Flash bank | 4 |
| Menu path | Mini Game → SPORT, entry 11 of 19 ([docs/game-list.md](../../docs/game-list.md)) |
| Settings screen | none |
| Start the game directly | `myac220emu ROM -c 228` |

A dodgeball match on a sandy court: the player's team of two kids in white at the near end
throws balls at two blue saucer-shaped creatures at the far end *(observed)*.

Program 0x41 is shared with 16 other games: Cake Party, Cartoon Puzzle, [Good Fisherman](218-good-fisherman.md), Jumping Eggs, [Motocross](220-motocross.md), [Open Gold Box](221-open-gold-box.md), [Seize Jewelry](222-seize-jewelry.md), Super Brick, X Training, Super Porter, [Gas Station](226-gas-station.md), Super Pizza, [Greedy Girl](229-greedy-girl.md), Panda Labyrinth, [Beach Volleyball](231-beach-volleyball.md), [Cake Store](232-cake-store.md). Games in one program share
its code and library routines *(code: one `main` dispatches all of them)*.

Code entry points *(code, bank 4)*:

- `main` case 228 at 0x08E465 calls **`dodgeball_main` (0x043768)**, then `menu_draw_battery`, sets
  0x1FEE (commit flags, [docs/memory-map.md](../../docs/memory-map.md)) and calls `wait_frames` (0x03FFB8) with argument 2: game logic runs every second frame (30 times a second).
- The twin case 328 at 0x08E473 runs no game; it reads the return catalog from [0x215B] and calls
  `exit_to_catalog` ([docs/menu.md](../../docs/menu.md)).

## Gameplay

*(observed)*

- "ROUND 01". HUD at the top: the player's portrait with a red bar at the left, a counter
  **120** in the middle that counts down, and a blue creature icon with a blue bar at the right.
  Under each portrait are three stars.
- The court is a sandy rectangle with white lines inside a wooden fence, seen from behind the
  player's team. Orange balls lie along the centre line and get thrown back and forth.
- In 2 700 frames of the generic run the red bar got shorter (the player's team was hit) and the
  blue bar stayed full.
- The counter runs at about real time (120 at frame 100, 110 at 800, 098 at 1500, 080 at 2600).
  The end of the round was not reached.
- *(code, bank 4)* The bars are **team health**: each team starts at 64 and a hit takes 4, 8 or
  16 by the throw (`dodgeball_player_hit` 0x041097). A round ends when a bar is empty (the team
  with the higher bar wins it) or when the counter reaches 0, which **gives the round to the
  computer** (`dodgeball_update_counter` 0x042B47; one step per 30 game frames, i.e. per second
  at the 2-frame wait). The stars count **rounds won**; after three the match is over, won or lost,
  and the game ends (`dodgeball_player_wins_round` 0x041053).

the [Denver GMP-270C games overview](https://cdn-reichelt.de/documents/datenblatt/E910/DENVER_GMP-270_GAMES.pdf) (a PDF on cdn-reichelt.de for another handheld that carries the same game titles) gives the D-pad to move, A to throw the ball and B to switch player.

## Controls

| Button | Action |
|--------|--------|
| D-pad | move the active player *(observed)* |
| A | throw *(from the Denver overview; balls were thrown during A presses but not isolated)* |
| B | switch to the other player *(from the Denver overview; the white ring that marks the active kid was seen on both kids)* |
| Back | the shared "paused" box *(observed)* |

## Screens and modes

ROUND 01 → play *(observed)*. In code: round → result sign → next round, until one side has three
stars → match result → end *(code)*. At the end of a round every player of the winning team takes
pose 5 (cheering) and every player of the losing team pose 6 (dejected) (`dodgeball_team_pose_win`
0x040FDB, `dodgeball_team_pose_lose` 0x040F90). Pose 3 is the **throw**: the ball leaves the hand
on its third animation frame (sixth for the computer's side) with sfx 0x37 and 0x38
(`dodgeball_release_ball` 0x040315); pose 4 is **hit** (`dodgeball_player_hit` 0x041097). In
neither can a player act (`dodgeball_player_can_act` 0x040624) *(code)*. An earlier reading here
called poses 3 and 4 "hit and down"; that was wrong. *(Observed: the computer's first player
[0x163D] took pose 3 at frame 259, `dodgeball_release_ball` ran at frame 296, and the player's
second player [0x16B8] took pose 4 at frame 307, written by `dodgeball_player_hit`.)*

Balls: after a ball goes loose, a countdown of a random 0–9 throws picks a kind 1 or 2 at random
for the player's balls, drawn with sprite sets 0x92 / 0x91 instead of the normal 0x7B
(`dodgeball_ball_reset` 0x04112B, 0x0420AF) *(code; what the two kinds do was not traced)*.
Each round starts with **four balls** of radius 8, two per side, placed 0x50 and 0xA0 in from
the left and right lines at the middle depth (`dodgeball_place_balls` 0x042769) *(code, ninth
pass)*.

## Graphics

*(observed)* A dusty court with a wooden fence, pine trees and a pale sky behind; cartoon kids
with large heads, round blue creatures with arms and a shadow; a white selection ring under the
active kid.

## Sound

*(observed with `MYAC_SPU_TRACE=1`, `-c 228 -f 2700`)* 81–92 sample starts per 300 frames over
the whole run (87, 86, 92, 83, 88, 91, 81, 88, 84). An earlier emulator build lost the music when
a song looped, at about frame 2100 here; that is fixed ([docs/spu.md](../../docs/spu.md) §7). Most
started waves: 0x16ACE9, 0x18782D, 0x16AE51.

## Unused content

None found by the dead-code/table scan ([tools/find_unused.py](../../tools/find_unused.py), 2026-12-08).

## Notes for ports

- Logic every second frame (wait argument 2).
- The court is drawn in perspective: `dodgeball_project` (0x041CF5) subtracts the camera
  [0x160F]/[0x1610]/[0x1611] from a point (x, y, depth) and scales x and y by [0x1612] / depth
  *(code)*.

### Code map

*(code, bank 4)*

| Routine or RAM | Address | Role |
|---|---|---|
| `dodgeball_main` / `dodgeball_init` | 0x043768 / 0x0436F3 | per-frame handler / set-up on entry (music 0x0D) |
| `dodgeball_round_setup` / `dodgeball_team_init` | 0x042BA1 / 0x04291D | state 1: court, teams (bar 64, two players each) |
| `dodgeball_player_team` / `dodgeball_cpu_team` | 0x0406FF / 0x040E4D | player keys / computer team |
| `dodgeball_player_hit` / `dodgeball_bar_empty` | 0x041097 / 0x041080 | bar − 4, 8 or 16 per hit; at 0 the round ends |
| `dodgeball_update_counter` | 0x042B47 | counter − 1 every 30 game frames; 0 → round to the computer |
| `dodgeball_player_wins_round` / `dodgeball_cpu_wins_round` | 0x041053 / 0x041026 | stars; match won / lost after three |
| `dodgeball_result_sign` | 0x0434A9 | round or match result sign |
| `dodgeball_draw_hud` / `_draw_bar` / `_draw_stars` | 0x0431E8 / 0x04307B / 0x043147 | HUD |
| `dodgeball_team_pose_win` / `dodgeball_team_pose_lose` | 0x040FDB / 0x040F90 | poses 5 / 6 for a round's teams |
| `dodgeball_start_pose_anim` | 0x040083 | pose sprite sets: 0x52 stand/walk, 0x3A throw, 0x4A hit, 0x53 cheer, 0x44 dejected |
| `dodgeball_release_ball` | 0x040315 | throw: ball leaves the hand on the release frame, x speed ±12 |
| `dodgeball_ball_reset` | 0x04112B | loose ball; random kind 1 / 2 for the player's balls |
| `dodgeball_place_balls` | 0x042769 | round set-up: four balls, two per side, 0x50 and 0xA0 in from the lines |
| `dodgeball_project` | 0x041CF5 | perspective projection |
| `dodgeball_update_ball` | 0x042180 | ball flight, hits, catches |
| [0x1600] | RAM | state: 1 round set-up, 2 play |
| 0x1687 / 0x162A | RAM | player's / computer's team records (0x5D words; players of 0x1E words, +0x13 pose 0 stand, 1 walk, 3 throw, 4 hit, 5 cheer, 6 dejected) |
| [0x16E2] / [0x1685] | RAM | player's / computer's team bar (64) |
| [0x1606] / [0x1605] | RAM | player's / computer's stars |
| [0x160B] / [0x1604] / [0x1622] | RAM | counter / round number / result event |

## Open questions

- None left from play: bars are team health, stars are rounds won, and counter 0 gives the round
  to the computer *(code)*. Still open: what decides a 4, 8 or 16 hit.

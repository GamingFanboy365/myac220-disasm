# Mini Soccer

Markers used below: *(observed)* = seen in `myac220emu` with the user's own dump; *(code)* = read
from the disassembly, with CPU addresses in the bank named; *(inferred)* = a conclusion not
checked directly.

## Overview

| | |
|---|---|
| Catalog number | 83 |
| Program ID | 0x12 |
| Flash bank | 1 |
| Menu path | Mini Game → SPORT, entry 6 of 19 ([docs/game-list.md](../../docs/game-list.md)) |
| Settings screen | none |
| Start the game directly | `myac220emu ROM -c 83` |

A one-on-one ball game on a jungle pitch: two characters move up and down along their own side
line and kick a football at each other's goal, a wall of rotating yellow slats *(observed)*.

Program 0x12 is shared with 14 other games: [Robot War](056-robot-war.md), 30 Degree, [Cups Changing](058-cups-changing.md), Paopao, [West Cowboy](061-west-cowboy.md), Big Shot Checker, Happy Night, Bumper Balls, Sea Fight, [Highway Racing](068-highway-racing.md), [Track Racing](069-track-racing.md), Pocket Change, [Polar Slot Machine](081-polar-slot-machine.md), Brain Challenge. Games in one program share
its code and library routines *(code: one `main` dispatches all of them)*.

Code entry points *(code, bank 1)*:

- `main` case 83 at 0x0C3C27 calls **`minisoccer_main` (0x09FF67)**, then `menu_draw_battery`, sets
  0x1FEE (commit flags, [docs/memory-map.md](../../docs/memory-map.md)) and calls `wait_frames` (0x0CB886) with argument 1: game logic runs every frame.
- The twin case 183 at 0x0C3C35 runs no game; it reads the return catalog from [0x215B] and calls
  `exit_to_catalog` ([docs/menu.md](../../docs/menu.md)).

## Gameplay

*(observed)*

- HUD: **1P** at the top left with a row of six red hearts and a row of grey football icons; at
  the bottom right the same for **COM**, with five blue hearts.
- The player's pink character runs on a track along the left edge, the computer's dark spiky
  character along the right edge. Behind each is a column of yellow slats that turn between open
  and closed.
- The player starts holding the ball; A kicks it across the pitch (frame 360). The ball rebounds
  off the slats and the side walls.
- Hearts are lost as the ball gets through: the player's red hearts went from 6 to 0 by frame
  2600 and "LOSE..." was shown; the COM hearts went from 5 to 3 in the same run.

the [Denver GMP-270C games overview](https://cdn-reichelt.de/documents/datenblatt/E910/DENVER_GMP-270_GAMES.pdf) (a PDF on cdn-reichelt.de for another handheld that carries the same game titles) gives Up/Down to move, and describes the two characters at the sides with the goal
behind each.

## Controls

| Button | Action |
|--------|--------|
| Up / Down | move along the side line *(observed)* |
| A | kick the ball *(observed)* |
| B | no visible effect *(observed)* |
| Back | the shared "paused" box *(observed)* |

## Screens and modes

Play starts at once → LOSE... *(observed)*. A won match and what follows "LOSE..." were not seen
in play.

In code *(bank 1)* each goal is a point: a banner shows (won sfx 4, lost sfx 5) and play restarts
from a kick-off. The match ends when one side has **3 points** (more than 2 and more than the
other side): "LOSE..." or the win banner blinks and the game returns to the menu
(`minisoccer_banner_point_won_wait` 0x0BC503, `minisoccer_banner_point_lost_wait` 0x0BC572). The
kick-off banner shows the number of goals so far + 1. How the hearts relate to the points was not
traced.

## Graphics

*(observed)* A mossy dark-green pitch with big jungle leaves at the corners, white goal lines,
yellow slat columns; large character sprites and a black-and-white ball.

## Sound

*(observed with `MYAC_SPU_TRACE=1`, `-c 83 -f 2700`)* 82–109 sample starts per 300 frames over
the whole run (84, 83, 87, 103, 109, 95, 92, 82, 88), the same counts as
[Crossing](084-crossing.md) in every window, with the same most started waves, so the two games
play the same tune *(inferred)*. An earlier emulator build lost the music when the song looped
(both games went quiet at about frame 1800); that is fixed ([docs/spu.md](../../docs/spu.md) §7).

## Unused content

None found by the dead-code/table scan ([tools/find_unused.py](../../tools/find_unused.py), 2026-12-08).

## Notes for ports

- Logic every frame (wait argument 1).

### Code map

*(code, bank 1)*

| Routine or RAM | Address | Role |
|---|---|---|
| `minisoccer_main` / `minisoccer_init` | 0x09FF67 / 0x09EED5 | per-frame handler / set-up on entry (music 0x12) |
| `minisoccer_play_reset` / `minisoccer_play_show` | 0x09FC58 / 0x09FE49 | state 0: kick-off set-up, pitch |
| `minisoccer_read_input` | 0x09FEC4 | state 1: A, Up/Down move the player (record 0x1648) |
| `minisoccer_point_to_player` / `minisoccer_point_to_com` | 0x09F760 / 0x09F749 | a point scored |
| `minisoccer_banner_update` | 0x0BC65F | banner states 0–9 (table 0xC6E5) |
| `minisoccer_banner_point_won_wait` / `_point_lost_wait` | 0x0BC503 / 0x0BC572 | match over at 3 points, else next kick-off |
| `minisoccer_banner_match_won_exit` / `_match_lost_exit` | 0x0BC5CF / 0x0BC49B | result banner → menu |
| [0x1600] / [0x1601] | RAM | main state (0 set-up, 1 play, 2 banner) / banner state |
| [0x1621] / [0x1623] | RAM | points: player / COM |

## Open questions

- What are the grey football icons? Probably the points (first to 3 wins *(code)*) *(inferred)*;
  how the hearts relate to them was not traced.
- Do the slats block shots only when closed?

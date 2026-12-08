# Horse Racing

Markers used below: *(observed)* = seen in `myac220emu` with the user's own dump; *(code)* = read
from the disassembly, with CPU addresses in the bank named; *(inferred)* = a conclusion not
checked directly.

## Overview

| | |
|---|---|
| Catalog number | 286 |
| Program ID | 0x31 |
| Flash bank | 3 |
| Menu path | Mini Game → SPORT, entry 17 of 19 ([docs/game-list.md](../../docs/game-list.md)) |
| Settings screen | none |
| Start the game directly | `myac220emu ROM -c 286` |

A side-view flat race: the player's jockey and horse race seven others along a rail past a
grandstand of tents and flags *(observed)*.

Program 0x31 is shared with 18 other games: [Hell Marksman](269-hell-marksman.md), [Cafeteria](270-cafeteria.md), Iq Cow, Silversphere, [Water Rescue](273-water-rescue.md), [Anti Gravity Robo](274-anti-gravity-robo.md), [Piggy Golf](275-piggy-golf.md), [Heroboy](276-heroboy.md), Bomb Chain Unlimited, Block Squad, Overmaze, Seven, Move Squares, Four Boxes, [Airborne Alien](283-airborne-alien.md), [Gliding Apple Girl](284-gliding-apple-girl.md), Throw The Coins, Puzzle Ball. Games in one program share
its code and library routines *(code: one `main` dispatches all of them)*.

Code entry points *(code, bank 3)*:

- `main` case 286 at 0x0B3CBD calls **`horseracing_main` (0x03F8A7)**, then `menu_draw_battery`, sets
  0x1FEE (commit flags, [docs/memory-map.md](../../docs/memory-map.md)) and calls `wait_frames` (0x0AFF98) with argument 1: game logic runs every frame.
- The twin case 386 at 0x0B3CCB runs no game; it reads the return catalog from [0x2161] and calls
  `exit_to_catalog` ([docs/menu.md](../../docs/menu.md)).

## Gameplay

*(observed)*

- **SELECT CHARACTER**: a panel over the course with arrows, a picture of a horse and jockey, and
  eight numbered buttons (1–8). A chooses; the run used horse 1.
- "LEVEL 1" is shown over the start; the horses stand at a starting line with a red flag. HUD:
  three red balls at the top left, a progress line with a small horse icon at the top right, and
  **PACE** and **ENERGY** bars at the bottom.
- In the race the player's horse is marked with a red triangle. The view follows it; flags and
  trees scroll past.
- With A pressed every 12 frames the player's horse pulled ahead of the field; in the generic run
  it fell behind and the others overtook. The three red balls went down to two during the race.
- The finish was not reached in 2 700 frames.
- *(code, bank 3)* The three red balls are **boosts**: A uses one and sets the speed to 84
  (`horseracing_player_control` 0x08FD9A). Right speeds up and uses the horse's energy, Left
  slows down, Up/Down change lane (every 3 frames, unless another runner is in the way). The
  **PACE** bar shows the player's speed and the **ENERGY** bar the energy left (energy / 500).
  At the finish the race is lost if any runner is ahead (0x03FD7F): only a win moves on. There are
  **4 levels**; the rivals run faster each level (around level × 2 + 0x3E). A loss, or winning
  level 4 (all-clear banner), returns to SELECT CHARACTER.
- **Near silence**: only 0–9 sample starts per 300 frames over the whole game, in both runs. Most
  other games here start 60–200. The current emulator build (with the song-loop fix,
  [docs/spu.md](../../docs/spu.md) §7) gives the same: 2–9 per 300 frames. The game never starts
  the music driver, so this looks like the game itself (see Sound).

the [Denver GMP-270C games overview](https://cdn-reichelt.de/documents/datenblatt/E910/DENVER_GMP-270_GAMES.pdf) (a PDF on cdn-reichelt.de for another handheld that carries the same game titles) says there are eight horses to choose from and that A speeds the horse up, usable three
times per level; the three red balls fit that *(inferred)*.

## Controls

| Button | Action |
|--------|--------|
| Left / Right (select) | change horse *(code, `horseracing_select_input` 0x0B6912)* |
| B (select) | leave to the menu *(code)* |
| A | choose *(observed)*; in the race, a boost, three per level *(code; observed: repeated A put the horse in front)* |
| Right / Left (race) | speed up (uses energy) / slow down *(code)* |
| Up / Down | change lane *(code)* |
| Back | the shared "paused" box *(observed)* |

## Screens and modes

SELECT CHARACTER → LEVEL 1 → race *(observed)*. In code: → finish → win: next LEVEL (4 levels) /
lose → SELECT CHARACTER *(code)*.

## Graphics

*(observed)* A green course with a red-white-and-blue rail, a row of white tents and pennant
poles, a forest and mountains behind; detailed horse-and-jockey sprites in several colours.

## Sound

*(observed with `MYAC_SPU_TRACE=1`)* See above: almost no sample starts (wave 0x122951 16 times,
0x10D887 9 times in 2 700 frames). Rerun with the current build (`-c 286 -f 2700`, A at frame 200
and then every 12 frames from frame 400): 2, 3, 9, 3, 2, 3, 3, 3, 3 starts per 300 frames; 0x122951
restarts about every 177 frames and 0x10D887 about every 253 frames.

- No music *(observed)*: a break at `spu_music_start` (bank 3 0x09E51E) is never hit in 2 000
  frames, and the beat counter is never enabled (0x7B84 and 0x7B85 are only ever written 0x0000).
- 0x122951 is the same quiet 8-bit PCM clip as [Ice Hockey](029-ice-hockey.md)'s steady sound
  ([docs/spu.md](../../docs/spu.md) §7) *(observed: same wave address)*. No music by design, with
  a quiet ambience clip *(inferred)*.

## Unused content

None found. Only horse 1 was tried.

## Notes for ports

- Logic every frame (wait argument 1).

### Code map

*(code, bank 3)*

| Routine or RAM | Address | Role |
|---|---|---|
| `horseracing_main` / `horseracing_init` | 0x03F8A7 / 0x03F8E0 | per-frame handler / set-up on entry |
| `horseracing_select_screen` / `horseracing_select_input` | 0x03FE33 / 0x0B6912 | SELECT CHARACTER; B leaves |
| `horseracing_race_screen` | 0x03F928 | banner, countdown, race, finish, next level |
| `horseracing_player_control` | 0x08FD9A | A boost, Right/Left speed, Up/Down lane |
| `horseracing_rivals_start` / `horseracing_rivals_update` | 0x0AD621 / 0x0AD6C2 | rival speeds by level, lane changes |
| `horseracing_blocked_ahead` / `_behind` / `_above` / `_below` | 0x0B270C / 0x0B27C6 / 0x0B2937 / 0x0B2877 | blocking checks |
| `horseracing_scroll_course` | 0x0B249A | scrolling; finish post; places at the finish |
| `horseracing_draw_pace_bar` / `horseracing_draw_energy_bar` | 0x0AD04B / 0x0AD13B | PACE = speed, ENERGY = stamina |
| `horseracing_draw_boosts` | 0x0B2A66 | the three red balls |
| [0x1601] / [0x1602] | RAM | screen (0 select, 1 race) / race phase (−1 banner, 0 count, 1 run, 2 end) |
| [0x1603] / [0x1633] | RAM | horse 1–8 / level 1–4 |
| [0x1649] / 0x163F[8] | RAM | player's speed / per-horse energy |
| [0x1628] | RAM | boosts left (3) |
| [0x1634] | RAM | runners ahead of the player at the finish |

## Open questions

- How the two per-horse stats (tables 0xB7CB / 0xB7D3) differ between the eight horses. (PACE,
  ENERGY and the 4 levels are settled above *(code)*.)

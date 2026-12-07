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
- **Near silence**: only 0–9 sample starts per 300 frames over the whole game, in both runs. Most
  other games here start 60–200. Whether Horse Racing really has no music or the emulator misses
  it was not determined.

the [Denver GMP-270C games overview](https://cdn-reichelt.de/documents/datenblatt/E910/DENVER_GMP-270_GAMES.pdf) (a PDF on cdn-reichelt.de for another handheld that carries the same game titles) says there are eight horses to choose from and that A speeds the horse up, usable three
times per level; the three red balls fit that *(inferred)*.

## Controls

| Button | Action |
|--------|--------|
| Left / Right (select) | change horse *(inferred from the arrows)* |
| A | choose *(observed)*; in the race, speed up *(observed: repeated A put the horse in front)* |
| Up / Down | change lane *(inferred; not isolated)* |
| Back | the shared "paused" box *(observed)* |

## Screens and modes

SELECT CHARACTER → LEVEL 1 → race *(observed)*.

## Graphics

*(observed)* A green course with a red-white-and-blue rail, a row of white tents and pennant
poles, a forest and mountains behind; detailed horse-and-jockey sprites in several colours.

## Sound

*(observed with `MYAC_SPU_TRACE=1`)* See above: almost no sample starts (wave 0x122951 16 times,
0x10D887 9 times in 2 700 frames).

## Unused content

None found. Only horse 1 was tried.

## Notes for ports

- Logic every frame (wait argument 1).

## Open questions

- Is the near-silence real? Repro: `MYAC_SPU_TRACE=1 myac220emu ROM -c 286 -f 2700` and count
  the `spu start` lines.
- What do PACE and ENERGY do, and how many levels are there?

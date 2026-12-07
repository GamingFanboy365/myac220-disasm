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

- "LEVEL 1". HUD at the top left: the archer's portrait, four hearts and a counter at 0.
- The room has a purple misty background with bare trees, rows of brown and lilac stone blocks
  held up by white columns, gravestones, cobwebs and dangling spiders. Pumpkins walk back and
  forth on the ledges.
- An arrow fired at a wall stays stuck in it as a thin line *(observed: after A at frame 300 a
  line stayed in the wall to the right at the archer's height)*.
- No pumpkin was hit and no heart was lost in 2 700 frames, so scoring and damage were not seen.

the [Denver GMP-270C games overview](https://cdn-reichelt.de/documents/datenblatt/E910/DENVER_GMP-270_GAMES.pdf) (a PDF on cdn-reichelt.de for another handheld that carries the same game titles) gives the D-pad to move and A to shoot, and says the arrows both kill the devils and
help the player reach places that cannot otherwise be reached. The stuck arrows seen in the
emulator fit that: they are probably footholds *(inferred)*.

## Controls

| Button | Action |
|--------|--------|
| Left / Right | walk *(observed)* |
| Up | jump *(observed: Up at frames 420–440 lifted the archer)* |
| A | shoot an arrow in the facing direction *(observed)* |
| B | no visible effect *(observed)* |
| Back | the shared "paused" box *(observed)* |

## Screens and modes

LEVEL 1 → play *(observed)*.

## Graphics

*(observed)* A gothic purple palette with stone tiles in two colours, columns, webs; small
sprites for the archer, pumpkins, spiders and arrows.

## Sound

*(observed with `MYAC_SPU_TRACE=1`)* 66–81 sample starts per 300 frames throughout. Most started
waves: 0x1D13D0, 0x1B5974, 0x1B5544.

## Unused content

None found; not searched.

## Notes for ports

- Logic every second frame (wait argument 2).
- Bank 3 keeps the return catalog in RAM 0x2161 (bank 3 is shifted by 6 words,
  [docs/memory-map.md](../../docs/memory-map.md)).

## Open questions

- Can the archer stand on stuck arrows? How many arrows can be in walls at once?
- What does the counter next to the hearts count?

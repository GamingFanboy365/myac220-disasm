# Anti Gravity Robo

Markers used below: *(observed)* = seen in `myac220emu` with the user's own dump; *(code)* = read
from the disassembly, with CPU addresses in the bank named; *(inferred)* = a conclusion not
checked directly.

## Overview

| | |
|---|---|
| Catalog number | 274 |
| Program ID | 0x31 |
| Flash bank | 3 |
| Menu path | Mini Game → ACTION, entry 21 of 32 ([docs/game-list.md](../../docs/game-list.md)) |
| Settings screen | none |
| Start the game directly | `myac220emu ROM -c 274` |

A platform game in space with reversible gravity: a small yellow robot moves over metal blocks
and picks up gems *(observed)*.

Program 0x31 is shared with 18 other games: [Hell Marksman](269-hell-marksman.md), Cafeteria, Iq Cow, Silversphere, Water Rescue, [Piggy Golf](275-piggy-golf.md), Heroboy, Bomb Chain Unlimited, Block Squad, Overmaze, Seven, Move Squares, Four Boxes, [Airborne Alien](283-airborne-alien.md), [Gliding Apple Girl](284-gliding-apple-girl.md), Throw The Coins, [Horse Racing](286-horse-racing.md), Puzzle Ball. Games in one program share
its code and library routines *(code: one `main` dispatches all of them)*.

Code entry points *(code, bank 3)*:

- `main` case 274 at 0x0B3BB5 calls **`antigravityrobo_main` (0x070000)**, then `menu_draw_battery`, sets
  0x1FEE (commit flags, [docs/memory-map.md](../../docs/memory-map.md)) and calls `wait_frames` (0x0AFF98) with argument 1: game logic runs every frame.
- The twin case 374 at 0x0B3BC3 runs no game; it reads the return catalog from [0x2161] and calls
  `exit_to_catalog` ([docs/menu.md](../../docs/menu.md)).

## Gameplay

*(observed)*

- HUD: **LEVEL 1** at the top left, **TIME** counting **up** from 1 in the middle, **SCORE
  00000** at the top right.
- The robot starts on a stack of grey metal blocks at the left. Further blocks form platforms
  along the bottom, one with a spiked tripod on it. An orange hexagonal gem floats in the middle,
  a green orb sits at the right, a red cube at the right edge.
- After A the robot rose off the top of the screen; the screen faded to black and the robot
  restarted at its start point (frames 400–480). Leaving the screen therefore costs a try
  *(inferred)*. The same fade happened at frames 2000 and 2200 in the generic run.
- No item was collected; the score stayed at 0.
- **Clock**: TIME went from 1 at frame 100 to 17 at frame 2600, and in another run one step
  took about 70 frames (4 at frame 300, 7 at frame 559). That is slower than real time, which
  is one of the known clock-rate problems of the emulator (see Open questions).

the [Denver GMP-270C games overview](https://cdn-reichelt.de/documents/datenblatt/E910/DENVER_GMP-270_GAMES.pdf) (a PDF on cdn-reichelt.de for another handheld that carries the same game titles) gives the D-pad to move, A to jump and B to switch the direction of gravity, and
describes collecting treasure while turning the world upside down.

## Controls

| Button | Action |
|--------|--------|
| Left / Right | walk *(observed)* |
| A | the robot rose until it left the screen *(observed)*; probably the gravity switch on this unit *(inferred)* |
| B | no visible effect *(observed, one press)* |
| Back | the shared "paused" box *(observed)* |

The Denver overview puts the gravity switch on B; in the emulator B did nothing visible and A
sent the robot upwards, so the two buttons may be swapped on this unit, as in Hare Fighter.

## Screens and modes

Play starts at once; a fade to black and restart after leaving the screen *(observed)*.

## Graphics

*(observed)* A dark blue starfield, riveted grey metal blocks with yellow stripes; small sprites.

## Sound

*(observed with `MYAC_SPU_TRACE=1`)* 100–130 sample starts per 300 frames throughout. Most
started waves: 0x1AEA66, 0x1AE762, 0x1D13D0.

## Unused content

None found; not searched.

## Notes for ports

- Logic every frame (wait argument 1).
- Bank 3 keeps the return catalog in RAM 0x2161.

## Open questions

- Is A the gravity switch, and is there a jump at all?
- **Clock rate**: about 70–150 emulated frames per TIME step instead of 60. A game feature or
  the emulator's timer problem? Not traced.

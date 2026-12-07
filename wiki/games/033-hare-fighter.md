# Hare Fighter

Markers used below: *(observed)* = seen in `myac220emu` with the user's own dump; *(code)* = read
from the disassembly, with CPU addresses in the bank named; *(inferred)* = a conclusion not
checked directly.

## Overview

| | |
|---|---|
| Catalog number | 33 |
| Program ID | 0x21 |
| Flash bank | 2 |
| Menu path | Mini Game → ACTION, entry 1 of 32 ([docs/game-list.md](../../docs/game-list.md)) |
| Settings screen | none |
| Start the game directly | `myac220emu ROM -c 33` |

A single-screen platform game: a white rabbit on a stack of floating brick ledges fights green
spear-carrying creatures and red round birds *(observed)*.

Program 0x21 is shared with 13 other games: Homeward Journey, Bubble Destroyer, Balloon Shooting, Parking Lot, Dogs, Maze Combination, Precipice, Monkeys, Minibee, Rolling Box, Cartoon Match, [Pool Party](243-pool-party.md), Pirate Landing. Games in one program share
its code and library routines *(code: one `main` dispatches all of them)*.

Code entry points *(code, bank 2)*:

- `main` case 33 at 0x0801C9 calls **`harefighter_main` (0x051EB2)**, then `menu_draw_battery`, sets
  0x1FEE (commit flags, [docs/memory-map.md](../../docs/memory-map.md)) and calls `wait_frames` (0x085C3C) with argument 1: game logic runs every frame.
- The twin case 133 at 0x0801D7 runs no game; it reads the return catalog from [0x215B] and calls
  `exit_to_catalog` ([docs/menu.md](../../docs/menu.md)).

## Gameplay

*(observed)*

- "READY", then "GO!". HUD: **LEVEL 1** at the top left, the score in the middle, **LIVES 3** at
  the top right.
- The screen holds five or six rows of orange-and-grey ledges over a jungle-and-mountain
  background, with a solid floor at the bottom. Green creatures with long spears walk the
  ledges; red round birds move between them.
- The rabbit appears on the floor about frame 318. It throws a spiked black ball that rolls
  along the floor and bursts in an orange explosion a second later.
- Each defeated enemy gave **100** points (0 → 100 → 200 → 300 in the generic run).
- Touching an enemy kills the rabbit: it turns into a black silhouette and a life is lost.
- With 0 lives "GAME OVER" was shown at about frame 2100. The game then left by itself to the
  menu (`bank 2 -> 0 … game=0000` at frame 2234 with `-c 33`).
- Clearing level 1 was not reached, so the level count and any bonus are not known.

the [Denver GMP-270C games overview](https://cdn-reichelt.de/documents/datenblatt/E910/DENVER_GMP-270_GAMES.pdf) (a PDF on cdn-reichelt.de for another handheld that carries the same game titles) describes this title as a rabbit game in the style of the earlier "Snow Brothers"
arcade game, where the rabbit jumps and attacks monsters. That comparison is the document's,
not checked here.

## Controls

| Button | Action |
|--------|--------|
| Left / Right | walk *(observed)* |
| A | throw the spiked ball *(observed: the ball appeared right after A at frame 320)* |
| B | jump up to the ledge above *(observed: B at frame 400 lifted the rabbit one ledge by frame 420)* |
| Up | no visible effect *(observed, held 10 frames)* |
| Back | the shared "paused" box with resume / exit *(observed)* |

The Denver overview gives A as jump and B as attack, the other way round; on this unit the
emulator shows A = attack, B = jump.

## Screens and modes

READY → GO! → play → GAME OVER → back to the menu *(observed)*. No title screen, level-clear
screen or high-score table was seen.

## Graphics

*(observed)* A painted jungle valley with mountains behind; ledges drawn as orange frames with
grey stones; cartoon sprites for the rabbit, enemies, the ball and explosions; a yellow outlined
font for the HUD.

## Sound

*(observed with `MYAC_SPU_TRACE=1`)* 37–62 sample starts per 300 frames for the whole game,
so there is a continuous tune with effects *(inferred)*. Most started waves: 0x12B663,
0x150DD1, 0x12C713, 0x155C19.

## Unused content

None found. The handler was not searched for unused states.

## Notes for ports

- Logic every frame (wait argument 1).
- At game over the game exits on its own; the return catalog comes from RAM 0x215B.

## Open questions

- What ends a level (all enemies defeated?) and how many levels are there?
- Does the spiked ball stun or kill directly, and can it be thrown upwards?

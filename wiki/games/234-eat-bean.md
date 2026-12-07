# Eat Bean (EAT BEAN)

Markers used below: *(observed)* = seen in `myac220emu` with the user's own dump; *(code)* = read
from the disassembly, with CPU addresses in the bank named; *(inferred)* = a conclusion not
checked directly.

## Overview

| | |
|---|---|
| Catalog number | 234 |
| Program ID | 0x22 |
| Flash bank | 2 |
| Menu path | Mini Game → TABLE, entry 19 of 27 ([docs/game-list.md](../../docs/game-list.md#mini-game--table)) |
| Settings screen | none |
| Start the game directly | `myac220emu ROM -c 234` |

A maze-eating game: a blue ball creature runs through a maze of coloured blocks eating dots and fruit
while bugs chase it *(observed)*. The scheme is that of Namco's Pac-Man (1980), where the player clears a
maze of dots while ghosts pursue him (checked with a web search:
[Wikipedia, "Pac-Man"](https://en.wikipedia.org/wiki/Pac-Man)); no link between the two was checked.

Program 0x22 is shared with 7 other games: [Chess](233-chess.md), [Tanks Pk](262-tanks-pk.md), [Palace Guardian](263-palace-guardian.md), [Nimble Stone](264-nimble-stone.md), [Space Sword](265-space-sword.md), [Bombman](266-bombman.md), [Save The Fallen](267-save-the-fallen.md). Games in one program share
its code and library routines *(code: one `main` dispatches all of them)*.

Code entry points *(code, bank 2)*:

- `main` case 234 at 0x0802BE calls **`eatbean_main` (0x058AA0)**, then `menu_draw_battery`, sets
  0x1FEE (commit flags, [docs/memory-map.md](../../docs/memory-map.md)) and calls `wait_frames` (0x085C3C) with argument 2: game logic runs every second frame (30 times a second).
- The twin case 334 at 0x0802CC runs no game; it reads the return catalog from [0x215B] and calls
  `exit_to_catalog` ([docs/menu.md](../../docs/menu.md)).

## Gameplay

*(observed)*

- "STAGE 1". HUD: a gift box with **3** (top left), a clock **02:00** counting down, **LIFE** with three
  icons and **SCORE 00000** (top right).
- The maze is made of red, blue and orange blocks on grass; its paths hold small dots and fruit
  (strawberries, grapes, apples, pears and others). Red bug enemies walk the paths.
- Right held moved the creature along the top row and the score rose as it ate (00010, 00020, 00090 …).
- "POWER UP" text and white rings around the creature or an enemy were seen; what they mean was not
  determined. The gift count dropped from 3 to 2 early in the scripted run.
- With no input the creature lost its lives; "GAME OVER" showed at about frame 1 600 and the main menu
  at about 1 700.
- The [Denver GMP-270C games overview](https://cdn-reichelt.de/documents/datenblatt/E910/DENVER_GMP-270_GAMES.pdf) (a PDF on cdn-reichelt.de for another handheld that carries the same game titles) gives the D-pad to move.

## Controls

| Button | Action |
|--------|--------|
| D-pad | move *(observed)* |
| A, B | no effect seen *(observed)* |
| Back (port C bit 11) | the shared "paused" box with resume / exit; Back at frame 800 opened it and A at 870 resumed play *(observed)* |

## Screens and modes

STAGE 1 → play → GAME OVER → main menu *(observed)*.

## Graphics

*(observed)* Top-down maze of glossy toy-brick blocks on a grass background; small fruit sprites.

## Sound

*(observed with `MYAC_SPU_TRACE=1`, `-c 234 -f 2400`, no input)* Sample starts per 300 frames: 52, 67, 48, 54, 57, 67, 85, 112;
27 distinct waves; most started: 0x12C713, 0x18FED2, 0x16B4F0. The last counts (from about frame 1 700) are the main menu. No drop-out.

## Unused content

None found; not searched.

## Notes for ports

- Logic every second frame (wait argument 2) *(code)*.

## Open questions

- What the gift count and POWER UP do; what happens at 00:00.

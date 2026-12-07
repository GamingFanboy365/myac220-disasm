# Bombman (BOMBMAN)

Markers used below: *(observed)* = seen in `myac220emu` with the user's own dump; *(code)* = read
from the disassembly, with CPU addresses in the bank named; *(inferred)* = a conclusion not
checked directly.

## Overview

| | |
|---|---|
| Catalog number | 266 |
| Program ID | 0x22 |
| Flash bank | 2 |
| Menu path | Mini Game → TABLE, entry 24 of 27 ([docs/game-list.md](../../docs/game-list.md#mini-game--table)) |
| Settings screen | none |
| Start the game directly | `myac220emu ROM -c 266` |

A bomb-laying duel in an arena: the player and a computer opponent each drop bombs among bushes and
crates, blowing up bushes and each other *(observed)*. This is the scheme of Hudson Soft's Bomberman
series, where bombs explode in a cross after a delay and clear soft blocks and enemies (checked with a web
search: [Wikipedia, "Bomberman"](https://en.wikipedia.org/wiki/Bomberman)); no link between the two was
checked.

Program 0x22 is shared with 7 other games: [Chess](233-chess.md), [Eat Bean](234-eat-bean.md), [Tanks PK](262-tanks-pk.md), [Palace Guardian](263-palace-guardian.md), [Nimble Stone](264-nimble-stone.md), [Space Sword](265-space-sword.md), [Save The Fallen](267-save-the-fallen.md). Games in one program share
its code and library routines *(code: one `main` dispatches all of them)*.

Code entry points *(code, bank 2)*:

- `main` case 266 at 0x080443 calls **`bombman_main` (0x04A568)**, then `menu_draw_battery`, sets
  0x1FEE (commit flags, [docs/memory-map.md](../../docs/memory-map.md)) and calls `wait_frames` (0x085C3C) with argument 2: game logic runs every second frame (30 times a second).
- The twin case 366 at 0x080451 runs no game; it reads the return catalog from [0x215B] and calls
  `exit_to_catalog` ([docs/menu.md](../../docs/menu.md)).

## Gameplay

*(observed)*

- HUD: **PLAYER** with three red head icons (top left), **COMPUTER** with three cyan head icons (top
  right).
- The arena is sand with rows of green bushes, flower crates, tyres and TNT barrels. Bushes are destroyed
  by blasts; a bubble with a purple item appeared where one was destroyed.
- The computer character moves and lays bombs without input: in a 2 400-frame run with no input it
  cleared most of the bushes, while the player stayed in the top left corner and was not hit.
- In the generic run the player lost a round ("YOU LOSE!", about frame 400), then another, and "GAME OVER"
  showed at about frame 1 500 after the third. Each round used new character colours (red vs. green,
  yellow vs. purple).
- The [Denver GMP-270C games overview](https://cdn-reichelt.de/documents/datenblatt/E910/DENVER_GMP-270_GAMES.pdf) (a PDF on cdn-reichelt.de for another handheld that carries the same game titles) gives the D-pad to move and A to set a bomb; it compares the game with "bubble hall" games.

## Controls

| Button | Action |
|--------|--------|
| D-pad | move *(observed)* |
| A | set a bomb, per the Denver list; not isolated here |
| B | no effect seen *(observed)* |
| Back (port C bit 11) | the shared "paused" box with resume / exit; Back at frame 800 opened it and A at 870 resumed play *(observed)* |

## Screens and modes

Round → YOU LOSE! → next round … → GAME OVER *(observed)*. A won round was not seen.

## Graphics

*(observed)* Sandy arena seen from above inside a stone wall; round bush sprites; explosion sprites; small helmeted characters.

## Sound

*(observed with `MYAC_SPU_TRACE=1`, `-c 266 -f 2400`, no input)* Sample starts per 300 frames: 100, 102, 102, 98, 93, 98, 93, 97;
18 distinct waves; most started: 0x149CDB, 0x150DD1, 0x12D4F1. The starts never stop, so the music keeps going through the run (no drop-out).

## Unused content

None found; not searched.

## Notes for ports

- Logic every second frame (wait argument 2) *(code)*.

## Open questions

- Item types; how many rounds win the match.

# Balloon Archer

Markers used below: *(observed)* = seen in `myac220emu` with the user's own dump; *(code)* = read
from the disassembly, with CPU addresses in the bank named; *(inferred)* = a conclusion not
checked directly.

## Overview

| | |
|---|---|
| Catalog number | 422 |
| Program ID | 0x51 |
| Flash bank | 5 |
| Menu path | Mini Game → SPORT, entry 19 of 19 ([docs/game-list.md](../../docs/game-list.md)) |
| Settings screen | none |
| Start the game directly | `myac220emu ROM -c 422` |

An archery puzzle: an owl on a floating islet shoots arrows at a large figure made of pink
balloons, with a limited number of arrows per level *(observed)*.

Program 0x51 is shared with 9 other games: Air Defense, [Balance Ball](421-balance-ball.md), Bubble Shooter, Button Jumper, Colorful Box, [Dudu Rush](426-dudu-rush.md), Earn Stars, [Earth Shaker](428-earth-shaker.md), Cylinders. Games in one program share
its code and library routines *(code: one `main` dispatches all of them)*.

Code entry points *(code, bank 5)*:

- `main` case 422 at 0x08FB9D calls **`balloonarcher_main` (0x0959C0)**, then `menu_draw_battery`, sets
  0x1FEE (commit flags, [docs/memory-map.md](../../docs/memory-map.md)) and calls `wait_frames` (0x027FAB) with argument 2: game logic runs every second frame (30 times a second).
- The twin case 522 at 0x08FBAB runs no game; it reads the return catalog from [0x215B] and calls
  `exit_to_catalog` ([docs/menu.md](../../docs/menu.md)).

## Gameplay

*(observed)*

- **Select Level**: 18 square buttons, 01–18, in three rows over a pale landscape. A on 01
  started level 1.
- "Level 01". The balloons form a big numeral "2" on the right of the sky. HUD at the bottom:
  **Level 01**, a normal-arrow icon with a count (**9**), two special-arrow icons (a zigzag
  arrow and a round one, both **0**), and a balloon counter **000/032**.
- An arrow flies in a curve; balloons it touches pop. After two hits the counter showed
  002/032. Each shot took one from the arrow count (9 → 3 by frame 1500).
- When the arrows ran out the game went back to **Select Level** (frame 1600). B on that screen
  left the game for the main menu (`bank 5 -> 0 … game=0000` at frame 1632 with `-c 422`).

the [Denver GMP-270C games overview](https://cdn-reichelt.de/documents/datenblatt/E910/DENVER_GMP-270_GAMES.pdf) (a PDF on cdn-reichelt.de for another handheld that carries the same game titles) gives Left/Right to change the firing direction and A held to set and released to
shoot, and describes popping balloons with few arrows, using special bombs and heavy balls and
controlling the arc of the shot.

## Controls

| Button | Action |
|--------|--------|
| Left / Right | change the aim *(from the Denver overview; the bow was seen at several angles)* |
| A (hold, release) | set power and shoot *(from the Denver overview; shots followed A presses)* |
| A / B (Select Level) | start a level / leave the game *(observed)* |
| Back | the shared "paused" box *(observed)* |

## Screens and modes

Select Level → Level 01 → shooting → (arrows used up) → Select Level → B → main menu *(observed)*.

## Graphics

*(observed)* A bright sky over green hills, a small floating island with the owl, dense
clusters of glossy pink balloons; a blue-and-orange HUD strip.

## Sound

*(observed with `MYAC_SPU_TRACE=1`)* 37–65 sample starts per 300 frames while the game ran. Most
started waves: 0x19838E, 0x1C8EA2, 0x19C05E.

## Unused content

None found. Only level 1 was played; whether levels 2–18 are locked was not checked.

## Notes for ports

- Logic every second frame (wait argument 2).

### Code map

*(code, bank 5)* Only the routines below are named so far; the game logic itself is not yet mapped.

| Routine or RAM | Address | Role |
|---|---|---|
| `balloonarcher_main` | 0x0959C0 | per-frame handler |

## Open questions

- How are the special arrows earned, and do the balloon figures differ per level?

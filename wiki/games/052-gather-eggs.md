# Gather Eggs (GATHER EGGS)

Markers used below: *(observed)* = seen in `myac220emu` with the user's own dump; *(code)* = read
from the disassembly, with CPU addresses in the bank named; *(inferred)* = a conclusion not
checked directly.

## Overview

| | |
|---|---|
| Catalog number | 52 |
| Program ID | 0x11 |
| Flash bank | 1 |
| Menu path | Mini Game → VENTURE, entry 3 of 21 ([docs/game-list.md](../../docs/game-list.md#mini-game--venture)) |
| Start it | `myac220emu ROM -c 52` |

A catching game: three hens on a perch drop eggs and the player catches them before they hit the
floor. Program 0x11 also runs [Pair Match](043-pair-match.md),
[Brick Blaster](050-brick-blaster.md), [Forest Adventure](251-forest-adventure.md),
[Paper Planes](261-paper-planes.md), Jumping Mary, Elvish Boy, Herculean Guy, Rally, GT Racing and
Japanese Sumo.

Code entry points *(code, bank 1)*: the program's main switch calls **`gathereggs_main`
(0x0939D0)** for case 52 at 0x0C3AC4, then the frame wait with argument 1 (call at 0x0C3ACD).

## Gameplay

*(observed)*

- "LEVEL 1" banner. Three white hens sit on a pole across the top of a wooden barn. Eggs drop
  from under them, one at a time.
- The player is an orange cartoon animal holding a green cloth, on the straw floor. A slanted
  plank on the back wall and a rock at bottom right are part of the scenery.
- A caught egg is worth 100 points (SCORE 0 → 100). Three hearts at bottom right turn from red to
  blue, half a heart at a time, as eggs are missed.
- When all hearts are blue: "GAME OVER", then the main menu carousel (frame 1 433 in the
  scripted run, 1 529 with no input after the start).
- With no input the catcher still caught one or two eggs (SCORE 200) that happened to fall where
  it stood.

Level 2 was not reached, so the score needed to clear a level is not known. In code there are
**8 levels** ([0x160D], `gathereggs_level_cleared` 0x092503); after the eighth an all-clear
banner shows and the game returns to the menu *(code, bank 1)*.

## Controls

| Button | Action |
|--------|--------|
| Left / Right | move the catcher along the floor; a stretched, diving pose was seen while held *(observed)* |
| A, B, Up, Down | no effect seen *(observed)* |
| Back (port C bit 11) | pause box with resume / exit; exit returns to the main menu (frame 1 078) *(observed)* |

## Screens and modes

LEVEL 1 → play → GAME OVER → main menu *(observed)*.

## Graphics

*(observed)* One full-screen barn interior (wood planks, a bundle of straw at left, red chilli
strings and a white cloth hanging at right). HUD: "LEVEL 1" top left, "SCORE" top right, hearts
bottom right.

## Sound

*(observed with `MYAC_SPU_TRACE=1`)* About 80–95 sample starts per 500 frames during play, 39
distinct waves in the 3 000-frame run *(observed)*: probably music and effects *(inferred)*.

## Unused content

None found in play. Nothing confirmed. The dead-code/table scan ([tools/find_unused.py](../../tools/find_unused.py), 2026-12-08) lists four unreached routines in bank 1 (0x092989, 0x092A5F, 0x092B61, 0x093980; 696 words); the last plays effects 32, 33 and 34 *(code)*. None of it was run, so whether it draws anything is not known; see [Games: unused content](../unused-content-games.md).

## Notes for ports

- Frame wait argument 1 *(code)*.
- Score per egg 100 *(observed)*; loss of half a heart per missed egg *(inferred from the HUD)*.

### Code map

*(code, bank 1)*

| Routine or RAM | Address | Role |
|---|---|---|
| `gathereggs_main` / `gathereggs_init` | 0x0939D0 / 0x092664 | per-frame handler / set-up on entry |
| `gathereggs_level_reset` / `gathereggs_level_show` | 0x0937F2 / 0x0938A8 | state 0: play variables, scene, HUD |
| `gathereggs_read_input` / `gathereggs_move_player` | 0x0938DC / 0x0928F4 | Left/Right; catcher x kept in 0x0A–0x136 |
| `gathereggs_draw_objects` | 0x093675 | the 10 objects at 0x16F7 (eggs *(inferred)*) |
| `gathereggs_check_lives` | 0x092441 | lives below 0 → GAME OVER, else next life |
| `gathereggs_level_cleared` | 0x092503 | next level, or all clear after level 8 |
| `gathereggs_draw_hud` | 0x0B95BF | LEVEL, SCORE, hearts |
| `gathereggs_banner_update` | 0x0B99CC | banner states 0–7 (brickblaster template) |
| [0x1600] / [0x1601] | RAM | main state (0 set-up, 1 play, 2 banner) / banner state |
| [0x160D] | RAM | level, 0-based (8 levels) |
| [0x160F] | RAM | lives |
| 0x1641 | RAM | player object (x/y at 0x1643/0x1644) |

## Open questions

- Score target per level and whether egg speed rises (8 levels *(code)*).
- Are there other falling objects (bad eggs, bonuses) in later levels?

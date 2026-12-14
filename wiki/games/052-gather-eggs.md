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

Level 2 was not reached in the emulator. In code there are **8 levels** ([0x160D],
`gathereggs_level_cleared` 0x092503); after the eighth an all-clear banner shows and the game
returns to the menu *(code, bank 1)*.

### Rules

*(code, bank 1)*

- **Level targets:** a level is cleared when the score reaches the level's target from the table
  at 0xA075: **1000, 2500, 4000, 5500, 7000, 8500, 10000, 11500** for levels 1–8; the catcher then
  plays its "level done" action (`gathereggs_check_level_target` 0x0924A7). The targets rise with
  the level, so they apply to the running total *(inferred: the score is not cleared between
  levels in the routines named)*.
- **Laying:** the next egg comes after a random delay (rand(100), rand(200) or rand(50)) that
  gets shorter with the level (`gathereggs_set_drop_delay` 0x091DE1). Each new falling object is
  one of five kinds, chosen with rand(100): about 70 % kind 0, 7 % kind 1, 13 % kind 2, 5 % kind 3
  and 5 % kind 4 (`gathereggs_hen_lay` 0x092308; the mapping from the action numbers to the kinds
  is *inferred*). Up to 10 objects fall at once.
- **Hens** *(tenth pass, code)*: 3 hens on levels 1–2, 4 on levels 3–4, 5 on levels 5–6 and 6
  on levels 7–8 (`gathereggs_place_hens` 0x093705). The three hens seen in play are level 1's.
- **Catching** (`gathereggs_catch_object` 0x09317E):

  | Kind | Caught | Missed |
  |---|---|---|
  | 0 | +100 | half a heart |
  | 1 | +200 and half a heart back | half a heart |
  | 2 | −100 and half a heart lost (palette flash); can cost a life | nothing |
  | 3 | +200 | nothing |
  | 4 | +300 | nothing |

  Kind 0 is the plain egg of the +100 seen in play; kind 2 is a bad object to avoid *(inferred
  from the scores)*. A gain plays sfx 0x13, a loss sfx 0x23, and a score popup shows for 20 frames
  (`gathereggs_add_score` 0x092277, `gathereggs_spawn_score_popup` 0x092FAB).
- **Hearts:** a missed kind-0 or kind-1 object adds one missed half-heart [0x161F] (sfx
  0x1D/0x1E) (`gathereggs_update_falling` 0x0934BA). When more than 5 half-hearts are missed (all
  three hearts blue) a life is lost (`gathereggs_check_hearts` 0x092417); with no lives left,
  GAME OVER.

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

None found in play. *(Tenth pass, code.)* The 18 words at 0x093257–0x093268, just before the
common exit of `gathereggs_catch_object` (labelled `gathereggs_catch_object_part2` 0x093269), are
a dead copy of case 0 (+100, popup frame 0): no entry of the switch table 0xA0B7 reaches them.
*(observed)* A break on 0x093257 never stopped in a 3 000-frame run (`-c 52`, Left and Right held
in turn) in which eggs were caught. It changes nothing in play (case 0 has its own live copy); see
[Games: unused content](../unused-content-games.md#switch-states). Otherwise nothing confirmed. The dead-code/table scan ([tools/find_unused.py](../../tools/find_unused.py), 2026-12-08) lists four unreached routines in bank 1 (0x092989, 0x092A5F, 0x092B61, 0x093980; 696 words); the last plays effects 32, 33 and 34 *(code)*. None of it was run, so whether it draws anything is not known; see [Games: unused content](../unused-content-games.md).

## Notes for ports

- Frame wait argument 1 *(code)*.
- Score per egg 100 *(observed)*; half a heart per missed egg *(code, 0x0934BA)*.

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
| `gathereggs_hen_lay` / `gathereggs_set_drop_delay` | 0x092308 / 0x091DE1 | new falling object and its kind; delay by level |
| `gathereggs_update_falling` / `gathereggs_check_catch` | 0x0934BA / 0x09326C | falling objects; catch and miss |
| `gathereggs_catch_object` / `gathereggs_add_score` | 0x09317E / 0x092277 | score by kind |
| `gathereggs_check_level_target` | 0x0924A7 | targets from table 0xA075 |
| `gathereggs_check_hearts` | 0x092417 | more than 5 missed half-hearts → life lost |
| `gathereggs_draw_actors` / `gathereggs_move_actors` | 0x092E00 / 0x092D3E | the 60 actors at 0x1783 |
| 0x16F7 | RAM | 10 falling objects of 14 words (+4 kind) |
| [0x161F] | RAM | missed half-hearts |
| [0x1610]:[0x1611] | RAM | score (32-bit) |

## Open questions

- What each falling kind looks like on screen, and whether egg speed rises. (Answered: the level
  targets and the five object kinds *(code)*.)

# Jumping Mary

Markers used below: *(observed)* = seen in `myac220emu` with the user's own dump; *(code)* = read
from the disassembly, with CPU addresses in the bank named; *(inferred)* = a conclusion not
checked directly.

## Overview

| | |
|---|---|
| Catalog number | 44 |
| Program ID | 0x11 |
| Flash bank | 1 |
| Menu path | Mini Game → ACTION, entry 2 of 32 ([docs/game-list.md](../../docs/game-list.md)) |
| Settings screen | none |
| Start the game directly | `myac220emu ROM -c 44` |

A hopping game on a pyramid of cubes: Mary jumps from cube to cube, and each cube top she lands
on changes colour, while balls and creatures drop onto the pyramid from above *(observed)*.

Program 0x11 is shared with 10 other games: [Rally](041-rally.md), [GT Racing](042-gt-racing.md), Pair Match, Brick Blaster, [Gather Eggs](052-gather-eggs.md), Herculean Guy, [Elvish Boy](250-elvish-boy.md), Forest Adventure, [Japanese Sumo](260-japanese-sumo.md), Paper Planes. Games in one program share
its code and library routines *(code: one `main` dispatches all of them)*.

Code entry points *(code, bank 1)*:

- `main` case 44 at 0x0C3A98 calls **`jumpingmary_main` (0x0CBB0B)**, then `menu_draw_battery`, sets
  0x1FEE (commit flags, [docs/memory-map.md](../../docs/memory-map.md)) and calls `wait_frames` (0x0CB886) with argument 1: game logic runs every frame.
- The twin case 144 at 0x0C3AA6 runs no game; it reads the return catalog from [0x215B] and calls
  `exit_to_catalog` ([docs/menu.md](../../docs/menu.md)).

## Gameplay

*(observed)*

- "LEVEL 01", then "START!". HUD: **LEVEL 01** at the top left, **SCORE 00000** at the top right,
  and a lives counter with Mary's head at the bottom left, starting at **×05**.
- The pyramid is built of grey cubes with blue tops, seven rows deep. Two yellow arrow pads float
  at the left and right edges of the pyramid.
- Mary floats down onto the top cube at about frame 480. A cube top she lands on turns yellow.
- Red mushrooms, orange pumpkin-faced balls and other figures drop in at the top and bounce down
  the pyramid. Lives went from ×05 to ×02 in 2 700 frames of scripted input; the score stayed at
  0, so the points for a cube or for a finished pyramid were not seen.
- No level was finished and no game over was reached.

### Rules *(code, bank 1, eighth pass)*

- **Directions.** Mary hops one cube diagonally while a direction is held: **Left = down-left,
  Down = down-right, Right = up-right, Up = up-left** (`jumpingmary_choose_direction` 0x05A315,
  `jumpingmary_actor_start_hop` 0x05A569). A and B are not read. *(observed by the naming pass with
  `MYAC_WATCH` on Mary's cell word 0x1A85: Left moved it by +0x3F, Down by +0x46, Right by −0x3F.)*
- **Tops.** Landing on a cube steps its top colour on (sfx 0x15) until it reaches the level's
  finished colour (`jumpingmary_actor_landed` 0x05A156). When every top is finished the level is
  clear (`jumpingmary_update_cubes` 0x059B97). There are **16 levels**, then an all-clear banner
  (`jumpingmary_banner_update` 0x094BED). From level 3 on, enemies of the chasing kinds turn
  finished tops back, within per-level limits (table 0x9B82, sfx 0x16).
- **Points.** Landing on cubes scores nothing, which is why the score stayed at 0. Points come from
  the level clear (each enemy left becomes a **100**-point pop-up), from bonus items worth **200**
  or **300** that drop in when a quarter, half and three quarters of the tops are finished
  (`jumpingmary_spawn_bonus` 0x059593), and 200 when an enemy touches another actor (both drop in
  again; `jumpingmary_check_collisions` 0x05BA1C, *inferred*). Every 2 000 points give an extra life
  (up to 99, sfx 0x14); the score stops at 99 999 (`jumpingmary_add_score` 0x05BD78).
- **Lives.** 5 at the start. Touching an enemy (sfx 0x18) or **hopping off the pyramid** costs a
  life (`jumpingmary_actor_hop_update` 0x05AAD5, `jumpingmary_lose_life` 0x095014); every actor
  then drops in again.
- **Lifts.** The yellow pads are lifts: Mary hopping onto one rides it to its destination cell
  (`jumpingmary_setup_lifts` 0x058B3F, `jumpingmary_lift_update` 0x05AED3).
- **Enemies** of kinds 1–3 follow fixed patterns; kinds above 3 chase Mary by a depth-first path
  search over the cubes (`jumpingmary_chase_direction` 0x0C2792).

the [Denver GMP-270C games overview](https://cdn-reichelt.de/documents/datenblatt/E910/DENVER_GMP-270_GAMES.pdf) (a PDF on cdn-reichelt.de for another handheld that carries the same game titles) describes the aim as escaping in a small space while watching the monsters' paths.

## Controls

| Button | Action |
|--------|--------|
| Left / Down / Right / Up | hop down-left / down-right / up-right / up-left *(code, 0x05A315; observed: Down and Left each moved Mary one row down the pyramid)* |
| A, B | not read *(code)*; no visible effect *(observed)* |
| Back | the shared "paused" box *(observed)* |

## Screens and modes

LEVEL 01 → START! → play *(observed)*. Level-clear and game-over screens were not reached.

## Graphics

*(observed)* A pink-and-white chequered background with hearts, light blue balloons drifting
upwards, an isometric cube pyramid, and small cartoon sprites. The HUD uses a multicoloured
outlined font.

## Sound

*(observed with `MYAC_SPU_TRACE=1`)* 55–65 sample starts per 300 frames throughout; most started
waves 0x1E0DB5, 0x1BA053, 0x1E5897, 0x1AEAB7.

## Unused content

None found by the dead-code/table scan ([tools/find_unused.py](../../tools/find_unused.py), 2026-12-08).

## Notes for ports

- Logic every frame (wait argument 1).
- The yellow pads at the sides are lifts *(code, 0x05AED3)*.

### Code map

*(code, bank 1)* `jumpingmary_main` (0x0CBB0B) is the per-frame handler; `jumpingmary_init`
(0x0CBAAA) runs `system_init` on entry.

| Routine or RAM | Address | Role |
|---|---|---|
| `jumpingmary_reset_game` / `jumpingmary_setup_level` | 0x093ACB / 0x058E2F | new game (5 lives) / level grid, actors, lifts |
| `jumpingmary_banner_update` | 0x094BED | LEVEL/START!, level clear, all clear, game over |
| `jumpingmary_choose_direction` / `jumpingmary_actor_start_hop` | 0x05A315 / 0x05A569 | keys → diagonal; hop off the pyramid |
| `jumpingmary_actor_landed` / `jumpingmary_update_cubes` | 0x05A156 / 0x059B97 | top colour / level clear, bonus items |
| `jumpingmary_check_collisions` / `jumpingmary_lose_life` | 0x05BA1C / 0x095014 | touches / lives |
| `jumpingmary_add_score` | 0x05BD78 | score (max 99 999), a life every 2 000 |
| `jumpingmary_lift_update` | 0x05AED3 | lift pads |
| `jumpingmary_chase_direction` | 0x0C2792 | chasing enemies' path search |
| [0x161B] / [0x161D]:[0x161E] / [0x1620] | RAM | level 0–15 / score / lives |
| 0x1667 / 0x1A81 | RAM | cell grid (7 words a cell) / actor table (0x20 words, record 0 Mary) |

## Open questions

- (Answered from code: each direction is one diagonal, A and B are unused; cubes score nothing,
  and a level ends when every top is finished.)

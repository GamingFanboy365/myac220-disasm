# Fish Killer (FISH KILLER)

Markers used below: *(observed)* = seen in `myac220emu` with the user's own dump; *(code)* = read
from the disassembly, with CPU addresses in the bank named; *(inferred)* = a conclusion not
checked directly.

## Overview

| | |
|---|---|
| Catalog number | 430 |
| Program ID | 0x52 |
| Flash bank | 5 |
| Menu path | Mini Game → RELAX, entry 22 of 25 ([docs/game-list.md](../../docs/game-list.md#mini-game--relax)) |
| Start it | `myac220emu ROM -c 430` |

An eat-or-be-eaten fish game: the player's clownfish swims among small fish and large
anglerfish. The HUD (icons of a small fish, an anglerfish and a bigger fish above a progress bar)
suggests the usual "eat smaller fish to grow, avoid bigger ones" design of games such as PopCap's
Feeding Frenzy (genre checked with a web search:
[Wikipedia, "Feeding Frenzy (video game)"](https://en.wikipedia.org/wiki/Feeding_Frenzy_(video_game)));
growth was not actually seen here *(inferred)*. Program 0x52 also runs
[Icecream](435-icecream.md), [Pinball](438-pinball.md), [Polar Bear](439-polar-bear.md),
[Color Stone Loops](442-color-stone-loops.md) and other Mini Games.

Code entry points *(code, bank 5)*: case 430 of the program's main switch, at 0x08FC4D, calls
**`fishkiller_main` (0x0888BB)**, then the frame wait with argument 2 (call at 0x08FC59).

## Gameplay

*(observed)*

- HUD across the top: three fish silhouettes (a small fish, an anglerfish, a larger fish) over a
  bar with two "!" markers, a **POWER** label, a goldfish icon with a lives count (**× 3**) and
  **SCORE 0**.
- The scene is a dark blue sea with a sunken sailing ship, seaweed, coral and rocks. Shoals of tiny
  silver fish swim across. Green anglerfish with lures appear from the edges and chase the player.
- The player's pink-and-white clownfish starts inside a bubble (a short safe period *(inferred)*).
- When an anglerfish reaches the clownfish, a life is lost and the clownfish comes back in a
  bubble. At × 0: **GAME OVER**, then the main menu (log: frame 1 639 with no input, 1 749 in
  the scripted run).
- SCORE stayed 0 in both runs: no small fish was eaten, so growth and scoring were not seen.

## Controls

| Button | Action |
|--------|--------|
| D-pad | swim *(observed)* |
| A, B | no effect: the input routine reads only the D-pad (28 reads, into [0x160B]–[0x160E]) *(code, `fishkiller_read_input` 0x087FFC)*. Earlier notes guessed a POWER dash on A or B; the code shows neither key is read there |
| Back (port C bit 11) | pause box with resume / exit; exit returns to the main menu (frame 1 078) *(observed)* |

## Screens and modes

Play → GAME OVER → main menu *(observed)*.

## Graphics

*(observed)* A deep-blue underwater backdrop with a shipwreck silhouette, bright seaweed and
coral, cartoon fish sprites, and a light-blue wavy HUD bar.

## Sound

*(observed with `MYAC_SPU_TRACE=1`)* About 35–85 sample starts per 500 frames during play.

## Unused content

None found.

## Notes for ports

- Frame wait argument 2 *(code)*.

### Code map

*(code, bank 5)*

| Routine or RAM | Address | Role |
|---|---|---|
| `fishkiller_main` | 0x0888BB | per-frame handler |
| `fishkiller_init` | 0x087ED8 | on entry: video, RAM clear, set-up, table 0x17D9–0x17E1, [0x1604] |
| `fishkiller_read_input` | 0x087FFC | D-pad into [0x160B]–[0x160E] |
| [0x160B]–[0x160E] | RAM | direction key states |

## Open questions

- How eating works (size rule), what POWER and the "!" markers mean, and the level goal.

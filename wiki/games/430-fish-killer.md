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

### Rules

*(code, bank 5)*

- **12 levels** ([0x1601] 0–11). States [0x1600]: 0 set-up, 1 level banner, 2 play, 3 timed play,
  4 level clear, 5 game over, 6/7 end of a timed level.
- The fish of a level are set up by three routines with counts by level band: levels 1–4, 5–8 and
  9–12 (`fishkiller_level_setup` 0x087E8D).
- **Levels 5 and 11 are timed.** After their banner the state is 3 and the clock [0x1606] starts at
  3 600 game frames; the HUD shows it as minutes:seconds ([0x1606] / 30), so 2:00 at the 2-frame
  wait (`fishkiller_draw_level_banner` 0x074B5F, `fishkiller_draw_hud` 0x07507D). When it runs out
  (states 6/7) sfx 0x38 plays, sprites 0x188 appear one by one, and after 120 frames the game goes
  to state 0 with the lives [0x1604] set to 3 (`fishkiller_timed_level_end` 0x074E19). Whether
  running out of time there counts as surviving the level was not followed.
- A hit costs one life (sfx 0x33–0x35); the fish comes back with `fishkiller_reset_player`
  (0x060000), which sets [0x1614] = 1 (the starting bubble, *inferred*) and speed 8. At 0 lives
  the state is 5, game over (`fishkiller_update_player` 0x061801).
- Level clear (state 4) plays sfx 0x37 and blinks message sprite 0xC1 frame 4 with the level
  number (frame 5 after the twelfth level); game over (state 5) plays sfx 0x38 with frame 3. After
  120 frames: the next level, with an **extra life every third level**, or the exit to the catalog
  (catalog + 100) after the twelfth level or a game over (`fishkiller_level_end` 0x074C98). The
  observed return to the main menu after GAME OVER is this exit.

## Controls

| Button | Action |
|--------|--------|
| D-pad | swim *(observed)* |
| A, B | no effect: the input routine reads only the D-pad (28 reads, into [0x160B]–[0x160E]) *(code, `fishkiller_read_input` 0x087FFC)*. Earlier notes guessed a POWER dash on A or B; the code shows neither key is read there |
| Back (port C bit 11) | pause box with resume / exit; exit returns to the main menu (frame 1 078) *(observed)* |

## Screens and modes

Play → GAME OVER → main menu *(observed)*. Level banner → play (timed on levels 5 and 11) → level clear → next level; after level 12 the exit *(code)*.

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
| `fishkiller_level_setup` | 0x087E8D | fish counts by level band, player reset |
| `fishkiller_reset_player` | 0x060000 | the player fish at the camera + (0xF0, 0x64), bubble, speed 8 |
| `fishkiller_update_player` | 0x061801 | actions, hits, lives, game over |
| `fishkiller_draw_level_banner` | 0x074B5F | level banner; starts the clock on levels 5 and 11 |
| `fishkiller_draw_hud` | 0x07507D | HUD bars, digits and the clock |
| `fishkiller_level_end` | 0x074C98 | clear / game over messages, next level, extra life, exit |
| `fishkiller_timed_level_end` | 0x074E19 | the clock of a timed level ran out |
| `fishkiller_play_sfx` | 0x06D6C0 | sound on the first idle channel 0–5 |
| [0x1600] | RAM | state |
| [0x1601] | RAM | level 0–11 |
| [0x1604] | RAM | lives |
| [0x1606] | RAM | clock of the timed levels (3 600 game frames) |
| [0x17E2] / [0x17E3] | RAM | camera |

## Open questions

- How eating works (size rule), what POWER and the "!" markers mean, and the level goal (what
  ends a normal level). What happens when a timed level's clock runs out (pass or retry).

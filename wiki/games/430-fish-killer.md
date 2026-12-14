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
- **Four fish lists**, not three as an earlier version of this article said *(code, sixth pass;
  observed)*. `fishkiller_level_setup` (0x087E8D) runs four set-ups, each with its own count, update
  and drawing routine:

  | List | Count | Set-up | What it is |
  |---|---|---|---|
  | 0x163E | [0x163A], table 0xCCEB by level | `fishkiller_init_small_fish` 0x089D9A | the shoals of small silver fish |
  | 0x16C5 | [0x163B], table 0xCCF7 (none in the timed level 5) | `fishkiller_init_anglerfish` 0x083834 | the green anglerfish |
  | 0x1731 | [0x163C], half the 0xCCF7 value | `fishkiller_init_fish3` 0x03F32A | a brown fish with white spots *(observed, below)* |
  | 0x178B | [0x163D], table 0xCD0F: 1, 1, 1, 2, 2, 2, 3, 3, 3, 4, 4, 4 | `fishkiller_init_fish4` 0x08935E | not seen |

  On level 1 the emulator showed the counts 12, 4, 4 and 1 (`MYAC_WATCH` on 0x163A–0x163D, all
  four set-ups entered at frame 1) *(observed)*. The symbol notes read 8 from table 0xCCF7 for
  level 1, so the anglerfish word holds half of what they give; how the table is indexed was not
  rechecked.
- **Which fish are active depends on the growth stage** [0x160F] *(code, 0x074B18–0x074B56)*: at
  stage 0 only the small fish and the anglerfish move and are drawn; at stage 1 the third list
  joins them; at stage 2 the fourth as well. So the third and fourth kinds only appear once the
  clownfish has grown. With the growth stage poked to 2 (`MYAC_POKE="160F=2@100-1200"`) the
  clownfish was drawn larger and a brown fish with white spots came in from the left; removing the
  third list's drawing routine (patched to return at once) removed that fish *(observed)*. Without
  the poke neither routine was entered in 1 200 frames *(observed with `MYAC_BREAK_PC`)*.
- **Eating.** A fish eaten scores 10, 20 or 35 by its kind (1–3), plus 5 × the power [0x1618]
  (`fishkiller_fish_points` 0x06C986, called by `fishkiller_eat_fish` 0x06002B, which adds it to
  the score [0x1609]/[0x160A]). The eaten fish is re-created elsewhere
  (`fishkiller_spawn_fish` 0x06C9C3).
- **Growing and the level goal** *(ninth pass)*. Eating a fish of a list the player may eat
  (`fishkiller_eat_fish` 0x06002B, lists 0–2) adds its points and counts it. Each level has three
  eaten-fish thresholds (tables 0xCD1B–0xCD1D by level). Reaching one plays sfx 0x36, the player
  grows (action 0xA) and the next, bigger fish kind is spawned; the third threshold clears the
  level (state 4, or state 7 on a timed level).
- **What may be eaten.** At growth stage 0 only the small fish can be eaten; stage 1 adds the next
  kind, stage 2 the next. A fish of a bigger kind that touches the player bites him: it is pushed
  away and he loses a life (`fishkiller_bitten_by` 0x0607E1, called from
  `fishkiller_update_player` 0x061801).
- **Items.** Floating items (sprite 0xD8) rise from the bottom 2 pixels a frame
  (`fishkiller_update_items` 0x091347). Collecting one plays sfx 0x34 and, by kind, fills POWER up
  to the next full cell or sends every bigger fish on screen away (`fishkiller_collect_items`
  0x060D0C, `fishkiller_clear_screen_fish` 0x06CCB7). One kind instead crosses the screen to the
  right and, once past x 500, brings the sent-away fish back (`fishkiller_respawn_off_fish`
  0x06CBC5). *(Tenth pass.)* The full list of item kinds in `fishkiller_collect_items` (switch
  0xCE30): 1 POWER; 2 auto-eat, in which the player jumps from fish to fish eating every eatable
  fish in view and then returns to where he was (`fishkiller_auto_eat_in_view` 0x060ED5); 3 the
  player's action 5 with [0x1629] = 200 (its effect was not followed); 4 sends the bigger fish
  away; 5 +150 to the clock [0x1606] (5 s on the timed levels) *(code)*.
- The points for an eaten fish are shown as a number at the fish, in sprite 0x38 digits
  (`fishkiller_draw_number` 0x074A22).
- **HUD.** The three silhouettes show the growth stage: those above the stage [0x160F] are dimmed
  (`fishkiller_draw_growth_icons` 0x073F53). The bar under them with its "!" markers follows
  [0x160F] and [0x1615] (`fishkiller_draw_growth_bar` 0x074232). POWER shows [0x1618] / 6 full
  cells and one partial of four (`fishkiller_draw_power` 0x074489).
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
| `fishkiller_init_small_fish` / `_update_` / `_draw_` | 0x089D9A / 0x089F76 / 0x08A557 | list 0x163E, small fish |
| `fishkiller_init_anglerfish` / `_update_` / `_draw_` | 0x083834 / 0x083A01 / 0x08427D | list 0x16C5, anglerfish |
| `fishkiller_init_fish3` / `_update_fish3` / `_draw_fish3` | 0x03F32A / 0x03F519 / 0x03FDC0 | list 0x1731, spotted fish (growth stage 1 and up) |
| `fishkiller_init_fish4` / `_update_fish4` / `_draw_fish4` | 0x08935E / 0x089534 / 0x089CA7 | list 0x178B (growth stage 2) |
| `fishkiller_spawn_fish` / `fishkiller_fish_points` | 0x06C9C3 / 0x06C986 | re-create a fish; 10/20/35 + 5 × power |
| `fishkiller_eat_fish` | 0x06002B | eating, growth thresholds, level clear |
| `fishkiller_bitten_by` | 0x0607E1 | a bigger fish bites the player |
| `fishkiller_update_items` / `fishkiller_collect_items` | 0x091347 / 0x060D0C | rising items (0x17AF); POWER or clear the screen |
| `fishkiller_clear_screen_fish` / `fishkiller_respawn_off_fish` | 0x06CCB7 / 0x06CBC5 | send bigger fish away / bring them back |
| `fishkiller_draw_number` | 0x074A22 | points shown at an eaten fish |
| `fishkiller_draw_top_hud` | 0x074747 | panel, growth icons and bar, POWER, lives, SCORE |
| [0x160F] / [0x1618] | RAM | growth stage / power |
| [0x1609]/[0x160A] | RAM | score (32-bit) |
| `fishkiller_auto_eat_in_view` | 0x060ED5 | item 2: eat every eatable fish in view, then return |

## Open questions

- What happens when a timed level's clock runs out (pass or retry). (Answered from the code: the
  size rule, POWER from items, growth at eaten-fish thresholds, and the third threshold as the
  level goal.) None of this has been seen in the emulator, where no fish was eaten.
- What the fourth fish list looks like (not seen even at growth stage 2 in 1 200 frames).

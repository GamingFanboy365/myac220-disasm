# Jumping Ball

Markers used below: *(observed)* = seen in `myac220emu` with the user's own dump; *(code)* = read
from the disassembly, with CPU addresses in the bank named; *(inferred)* = a conclusion not
checked directly.

## Overview

| | |
|---|---|
| Catalog number | 288 |
| Program ID | 0x32 |
| Flash bank | 3 |
| Menu path | Mini Game → ACTION, entry 24 of 32 ([docs/game-list.md](../../docs/game-list.md)) |
| Settings screen | none |
| Start the game directly | `myac220emu ROM -c 288` |

A stacking-and-climbing game: a red ball with a face stands at the bottom of a jungle gorge while
grey stone blocks fall from the sky and pile up *(observed)*.

Program 0x32 is shared with 7 other games: [Ice Hockey](029-ice-hockey.md), [Curling](030-curling.md), [Mad Ball](289-mad-ball.md), [Glide Object](291-glide-object.md), [City Battle](292-city-battle.md), Tower Defense, [Submarine](294-submarine.md). Games in one program share
its code and library routines *(code: one `main` dispatches all of them)*.

Code entry points *(code, bank 3)*:

- `main` case 288 at 0x0B3CE9 calls **`jumpingball_main` (0x084BF9)**, then `menu_draw_battery`, sets
  0x1FEE (commit flags, [docs/memory-map.md](../../docs/memory-map.md)) and calls `wait_frames` (0x0AFF98) with argument 2: game logic runs every second frame (30 times a second).
- The twin case 388 at 0x0B3CF7 runs no game; it reads the return catalog from [0x2161] and calls
  `exit_to_catalog` ([docs/menu.md](../../docs/menu.md)).

## Gameplay

*(observed)*

- "START!". HUD: **Height 0 m** at the top right, and at the left a vertical pole with red balls
  on it.
- Grey blocks with faces drop at random columns and stack on the ground between two rock pillars
  covered in vines. The blocks form a growing pile that the ball can presumably climb
  *(inferred from the Height counter)*.
- *(code)* Items appear at random (`jumpingball_spawn_item` 0x08525A); the ball touching one
  plays sfx 0x22 and adds the item's value × 10 to the score [0x17A8], with a pop-up
  (`jumpingball_collect_items` 0x0852F5). So the items are bonus points; the help objects of the
  Denver text may be these.
- In the generic run the ball was crushed or trapped three times (game over at about frames 450,
  1050 and 2450); Height stayed at 0 m.
- **GAME OVER** screen: a yellow board titled **RANKING** with columns NO., NAME, SCORE and
  Height, filled with five preset **CPU** entries (750 / 1000 m, 600 / 750 m, 450 / 500 m,
  300 / 250 m, 150 / 0 m). The rows slide in one by one. Buttons: **A RESTART**, **B EXIT**.
  A started a new round *(observed)*.

the [Denver GMP-270C games overview](https://cdn-reichelt.de/documents/datenblatt/E910/DENVER_GMP-270_GAMES.pdf) (a PDF on cdn-reichelt.de for another handheld that carries the same game titles) says the hero has to climb to the place where a devil left his girlfriend, while dodging
falling stones, with some objects to help.

- *(Tenth pass, code.)* There are ten block columns; a new block comes every 20 frames into a
  random column, or the lowest one (`jumpingball_spawn_blocks` 0x085EDB); when the stacks rise,
  the bottom row is removed and the view scrolls (`jumpingball_drop_bottom_row` 0x08640C).
- **The goal** *(eleventh pass)*: once the dropped-row count [0x1665] passes 0x28 − [0x17AC]
  (33 rows with the limit 7), a red ball on a floating island appears at the top of the gorge and
  scrolls down with the view (`jumpingball_draw_goal_island` 0x0851C4) *(code; observed with
  [0x1665] = 0x22 and the island's y [0x176F] poked into view: a grassy rock island with a red ball
  on it)*. This fits the Denver text's girlfriend left by the devil *(inferred)*.
- **The ending.** When all ten columns are at the limit [0x17AC] and [0x1665] ≥ 0x32 − [0x17AC]
  (43 rows), `jumpingball_check_reached_top` (0x085219) starts state 4,
  `jumpingball_state_ending` (0x086D74): the ball moves level with the island, climbs to it, then
  the game fades to the RANKING (state 3) *(code; observed with the ten heights 0x1758–0x1761
  poked to 7 and [0x1665] to 0x2B from frame 200: state 4 at frame 205, set at 0x08523C, and state
  3 at frame 442, set at 0x086E1B inside the ending routine; the RANKING board followed)*. An
  earlier version of this article called state 4 a crushed ball; the crush is only the
  [0x1632] = 1 branch of `jumpingball_ball_crushed` (0x085676), which goes to state 3 directly.

## Controls

| Button | Action |
|--------|--------|
| Left / Right | move the ball *(observed)* |
| Up | jump; holding Up keeps the jump going *(code, `jumpingball_player_input` 0x085863)* |
| A | on the ranking screen, restart *(observed)*. Earlier play took A for the jump; the code reads only Left, Right and Up in play, so the rise seen during A presses had another cause |
| B | on the ranking screen, leave to the menu *(code, `jumpingball_ranking_input` 0x0868D0)* |
| Back | the shared "paused" box *(observed)* |

## Screens and modes

START! → play → GAME OVER / RANKING → RESTART or EXIT *(observed)*.

## Graphics

*(observed)* A bright sky with clouds framed by two brown rock columns, jungle plants at the
bottom, grey face-blocks; the ranking board is a yellow panel with an orange border.

## Sound

*(observed with `MYAC_SPU_TRACE=1`, `-c 288 -f 2700`)* 90–123 sample starts per 300 frames over
the whole run (96, 117, 100, 119, 123, 115, 90, 104, 116), including the GAME OVER ranking screen
at the end. An earlier emulator build lost the music when a song looped, at about frame 1800
here; that is fixed ([docs/spu.md](../../docs/spu.md) §7).

## Unused content

None found. The ranking table only showed the preset CPU names; a name-entry screen was not
reached.

## Notes for ports

- Logic every second frame (wait argument 2).
- The preset ranking holds five CPU rows (see above). A run that beats a row is put into the
  table (height and score) and marked as the player's; there is **no name entry**
  (`jumpingball_insert_rank` 0x0865E3). The CPU rows are set by `jumpingball_init` on every entry
  to the game, so the table lives in RAM only and is reset each time *(code, bank 3)*.

### Code map

*(code, bank 3)*

| Routine or RAM | Address | Role |
|---|---|---|
| `jumpingball_main` / `jumpingball_init` | 0x084BF9 / 0x084C46 | per-frame handler / set-up on entry (presets the ranking) |
| `jumpingball_state_setup` / `jumpingball_state_start` | 0x084CEA / 0x084FAD | states 0 and 1 (START!) |
| `jumpingball_state_play` / `jumpingball_update_ball` | 0x085034 / 0x08562D | state 2: ball, blocks, items, HUD |
| `jumpingball_player_input` | 0x085863 | Left/Right accelerate, Up jumps (held: longer) |
| `jumpingball_update_blocks` | 0x085EC1 | falling blocks at random columns |
| `jumpingball_update_items` | 0x085241 | spawn, draw and collect the bonus items |
| `jumpingball_collect_items` | 0x0852F5 | sfx 0x22, value × 10 to the score |
| `jumpingball_draw_start_banner` / `jumpingball_end_start_banner` | 0x084FC5 / 0x085006 | START! banner, then state 2 |
| `jumpingball_ball_crushed` | 0x085676 | with [0x1632] = 1: crushed animation, fade-out, state 3; otherwise draws the ball |
| `jumpingball_draw_height_marker` | 0x08517E | the pole: height climbed |
| `jumpingball_state_ending` | 0x086D74 | state 4: the ball climbs to the goal island, then ranking |
| `jumpingball_check_reached_top` | 0x085219 | all ten columns at the limit and 43 rows dropped → state 4 |
| `jumpingball_draw_goal_island` | 0x0851C4 | the red ball on the floating island (after 33 dropped rows) |
| `jumpingball_state_ranking` / `jumpingball_insert_rank` | 0x0864C0 / 0x0865E3 | state 3: GAME OVER / RANKING |
| `jumpingball_ranking_input` | 0x0868D0 | A restart, B leave |
| [0x162B] / [0x162A] | RAM | state 0–4 (4 = ending) / frames in the state |
| 0x1758 + c / [0x17AC] / [0x1665] | RAM | column c's stack height / the height limit (7) / rows dropped so far |
| [0x176E] / [0x176F] | RAM | goal island x / y |
| [0x162C] / [0x162D] / [0x162E] | RAM | ball x / y / x speed (−10…10) |
| [0x1635] / [0x17A8] | RAM | height step (20 m each) / score |
| 0x1794 / 0x1799 / 0x179E | RAM | ranking heights / scores / player-row flags (5 rows) |
| `jumpingball_spawn_blocks` / `jumpingball_drop_bottom_row` | 0x085EDB / 0x08640C | a block every 20 frames into ten columns / bottom row removed, view scrolls |

## Open questions

- What the ending looks like in real play (it was forced by poking; the climb up the island was
  not watched frame by frame). None from play are left otherwise: no name entry, the ranking is RAM-only, and the pole shows the height
  climbed (`jumpingball_draw_height_marker` 0x08517E) *(code)*. The items are bonus points
  (`jumpingball_collect_items` 0x0852F5) *(code)*; their values and pictures were not checked.

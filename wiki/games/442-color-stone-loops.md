# Color Stone Loops (COLOR STONE LOOPS)

Markers used below: *(observed)* = seen in `myac220emu` with the user's own dump; *(code)* = read
from the disassembly, with CPU addresses in the bank named; *(inferred)* = a conclusion not
checked directly.

## Overview

| | |
|---|---|
| Catalog number | 442 |
| Program ID | 0x52 |
| Flash bank | 5 |
| Menu path | Mini Game → RELAX, entry 25 of 25 ([docs/game-list.md](../../docs/game-list.md#mini-game--relax)) |
| Start it | `myac220emu ROM -c 442` |

A marble-chain shooter: a chain of red and green marbles rolls along a winding track towards a
hole, and a shooter at the bottom of the screen fires marbles straight up into the chain to clear
groups of one colour. This is the mechanic of PopCap's Zuma (checked with a web search:
[Wikipedia, "Zuma (video game)"](https://en.wikipedia.org/wiki/Zuma_(video_game))); no link
between the two was checked. [Color Bead Loops](087-color-bead-loops.md) (program 0x13, bank 1)
has a similar name and the same genre, but a different layout (a turning shooter in the middle of a
spiral); whether they share code or graphics was not checked. Program 0x52 also runs
[Fish Killer](430-fish-killer.md), [Icecream](435-icecream.md), [Pinball](438-pinball.md),
[Polar Bear](439-polar-bear.md) and other Mini Games.

Code entry points *(code, bank 5)*: case 442 of the program's main switch, at 0x08FD5B, calls
**`colorstoneloops_main` (0x07B02E)**, then the frame wait with argument 2 (call at 0x08FD64).

## Gameplay

*(observed)*

- HUD strip along the top: **LEVEL01**, **NEXT** with the colour of the next marble and a cyan bar
  that grew slowly during play, and **SCORE** (four digits). What the bar measures was not
  determined; level progress is a guess *(inferred)*.
- The track is one long sandy groove that winds across the screen in S-bends. The chain enters at
  the right edge near the top and ends at a dark spider-like hole at the bottom right.
- Only two marble colours, red and green, were seen in level 1. A few marbles carry a symbol, and
  one blue marble with a symbol appeared; these are probably special marbles *(inferred)*. Their
  effects were not determined.
- The shooter, a grey creature at the bottom edge, holds the current marble and shows a vertical
  aiming line in that marble's colour. It slides along the bottom edge and always fires straight up.
- Cleared groups scored **+012**, **+018** and **+024**, shown at the spot. In the scripted run the
  score reached 0230 at frame 2 875, still on level 1.
- With no input after the start, the chain reached the hole around frame 2 250; the screen dimmed
  near frame 2 500 and by frame 2 750 level 1 had restarted with SCORE 0000. No lives counter or
  game-over text was seen. The code confirms there are no lives (see Rules).

### Rules

*(code, bank 5)*

- **16 levels** ([0x1603] 1–16), each with its own palette set, TEXT layer and map
  (`colorstoneloops_screen_setup` 0x07BF45, 16 cases). States [0x1601]: 0 set-up, 1 level
  banner, 2 play, 3 level clear, 4 level failed.
- The level banner (LEVEL and two digits) fades in and rises; from banner frame 0x34 the chain
  rolls in, and play starts once 15 marbles are in (`colorstoneloops_level_banner` 0x07B51C).
- In play, Left/Right slide the shooter and A fires (sfx 0x57); the shot joins the chain where it
  hits (sfx 0x58) (`colorstoneloops_shooter_input` 0x07B75A, `colorstoneloops_update_shot`
  0x081EAF).
- **Bursts and points** *(ninth pass)*: after a plain marble lands, same-coloured neighbours are
  counted both ways (gaps of at most 4 cells); three or more burst (sfx 0x59). Points are
  min(combo + 3, 6) × (count − 1), shown at the spot and added to the score; the combo [0x1972]
  grows by one with each burst in a row and is reset by a shot that makes no burst
  (`colorstoneloops_burst_match` 0x08679B). The observed +012, +018 and +024 fit a multiplier of 6
  with 3, 4 and 5 marbles *(inferred)*.
- After a burst the chain is pulled back along the path for 20 frames
  (`colorstoneloops_pull_back_chain` 0x080E82, `colorstoneloops_pull_back_step` 0x080B6E).
- **The path** is a map with a direction (one of 8) per cell, one map per group of four levels, and
  a second map for moving backwards (`colorstoneloops_path_cell_addr` 0x08F755,
  `colorstoneloops_back_path_cell_addr` 0x08F7E0).
- The new NEXT colour is always one still present in the chain (up to 20 random tries; any colour
  once the chain is empty) (`colorstoneloops_rand_chain_colour` 0x080EA5).
- When the chain reaches the hole ([0x192C] = 1) sfx 0x56 plays, the chain runs in, and the state
  becomes 4 (`colorstoneloops_chain_swallowed` 0x0808C8).
- **No lives.** A failed level shows message sprite 0x1A0, stops the music and starts the same
  level again with the score put back to [0x1977], its value at the start of the level
  (`colorstoneloops_level_failed` 0x07BD40). On level 1 that is 0, which is the observed restart
  with SCORE 0000.
- A cleared level plays sfx 0xC with message sprite 0x1AC and goes to the next level, keeping the
  score in [0x1977]; after level 16 sprite 0x1AD frames 1 and 2 are shown and the game exits
  (catalog + 100) (`colorstoneloops_level_clear` 0x07B8E9).

## Controls

| Button | Action |
|--------|--------|
| Left / Right | move the shooter along the bottom edge *(observed)* |
| A | fire the marble *(observed)* |
| B, Up, Down | not read by the shooter input (`colorstoneloops_shooter_input` 0x07B75A reads Left, Right and A) *(code)* |
| Back (port C bit 11) | pause box with resume / exit; exit returns to the main menu (frame 1 078) *(observed)* |

## Screens and modes

Play starts straight on LEVEL01 → the chain rolls in. Losing (chain in the hole) dims the screen
and restarts level 1 with the score at zero *(observed)*. Level clear → next level; after level
16 the exit; there is no game-over screen *(code)*. Level clear was not reached in the emulator.

## Graphics

*(observed)* A sandy maze-like track cut into a dirt background, with flowers, a tree stump,
palm leaves at the right, a wooden fence along the bottom, glossy red and green marbles, and the
spider hole drawn in dark grey with red markings.

## Sound

*(observed with `MYAC_SPU_TRACE=1`)* A 2 700-frame run with no input, using the
emulator build that fixes the song-loop timing, started 52–67 samples per 300 frames from start to
end, with no gap. Earlier builds stopped all sound after about frame 500 in this game (an emulator bug, since fixed).

## Unused content

None found.

## Notes for ports

- Frame wait argument 2 *(code)*.
- The shooter fires only vertically, so aiming is by position, not angle *(observed)*.

### Code map

*(code, bank 5)*

| Routine or RAM | Address | Role |
|---|---|---|
| `colorstoneloops_main` | 0x07B02E | per-frame handler |
| `colorstoneloops_init` | 0x07B081 | on entry: five resource pointers, system_init, `colorstoneloops_init_stub` (does nothing), start values 0x1600–0x1604 and 0x1977–0x197D |
| `colorstoneloops_level_setup` | 0x07B2EB | state 0: screen, variables, HUD |
| `colorstoneloops_level_banner` | 0x07B51C | state 1: LEVEL banner, chain rolls in |
| `colorstoneloops_play` | 0x07B48A | state 2: chain, shooter, shot, bursts, HUD |
| `colorstoneloops_shooter_input` | 0x07B75A | Left/Right slide, A fires |
| `colorstoneloops_update_shot` | 0x081EAF | the fired marble |
| `colorstoneloops_pick_next_colour` / `colorstoneloops_draw_next_marble` | 0x0807A6 / 0x08088B | the NEXT colour, picked from colours still in the chain / the dot after NEXT *(observed: hidden by a RETF patch)* |
| `colorstoneloops_take_new_marble` / `colorstoneloops_draw_loaded_marble` | 0x0807FC / 0x08081D | NEXT becomes the loaded marble |
| `colorstoneloops_draw_shooter` / `colorstoneloops_draw_aim_line` | 0x093976 / 0x0939E2 | shooter and the green aim line *(observed)* |
| `colorstoneloops_move_shot` | 0x093A03 | the fired marble flies up |
| `colorstoneloops_draw_score` | 0x093A34 | SCORE, four digits *(observed)* |
| `colorstoneloops_advance_chain` / `colorstoneloops_draw_chain` | 0x080142 / 0x0802C6 | chain movement / drawing |
| `colorstoneloops_burst_match` | 0x08679B | three or more burst; min(combo + 3, 6) × (count − 1) |
| `colorstoneloops_pull_back_chain` / `colorstoneloops_pull_back_step` | 0x080E82 / 0x080B6E | 20-frame pull-back after a burst |
| `colorstoneloops_path_cell_addr` / `colorstoneloops_back_path_cell_addr` | 0x08F755 / 0x08F7E0 | forward / backward path maps |
| `colorstoneloops_rand_chain_colour` | 0x080EA5 | a colour still in the chain |
| [0x1972] | RAM | combo |
| `colorstoneloops_chain_swallowed` | 0x0808C8 | chain into the hole → state 4 |
| `colorstoneloops_level_clear` | 0x07B8E9 | state 3: next level or the end |
| `colorstoneloops_level_failed` | 0x07BD40 | state 4: same level, score put back |
| [0x1600] | RAM | frame counter of the state |
| [0x1601] | RAM | state |
| [0x1602] | RAM | score |
| [0x1603] | RAM | level 1–16 |
| [0x1977] | RAM | score at the start of the level |
| [0x192C] | RAM | 1 = the chain reached the hole |

## Open questions

- The meaning of the NEXT bar and the special marbles' effects. (Answered: 16 levels, no lives
  and no game-over screen; B is not read by the shooter input.)

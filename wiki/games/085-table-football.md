# Table Football

Markers used below: *(observed)* = seen in `myac220emu` with the user's own dump; *(code)* = read
from the disassembly, with CPU addresses in the bank named; *(inferred)* = a conclusion not
checked directly.

## Overview

| | |
|---|---|
| Catalog number | 85 |
| Program ID | 0x13 |
| Flash bank | 1 |
| Menu path | Mini Game → SPORT, entry 7 of 19 ([docs/game-list.md](../../docs/game-list.md)) |
| Settings screen | none |
| Start the game directly | `myac220emu ROM -c 85` |

A table-football (foosball) match seen from above: the players stand in fixed rows across the
pitch like figures on rods, and the player's team (1P) plays the computer (COM) *(observed)*.

Program 0x13 is shared with 13 other games: [Crossing](084-crossing.md), [Archery](086-archery.md), Color Bead Loops, [Soda Pop](088-soda-pop.md), Shape Switcher, [Crazy Push](091-crazy-push.md), Maze Of Doors, Spin Match, [Climbing Expert](094-climbing-expert.md), [Follow Me](095-follow-me.md), [On Fire](096-on-fire.md), [Jack Adventure](097-jack-adventure.md), Magnet Boy. Games in one program share
its code and library routines *(code: one `main` dispatches all of them)*.

Code entry points *(code, bank 1)*:

- `main` case 85 at 0x0C3C56 calls **`tablefootball_main` (0x06E709)**, then `menu_draw_battery`, sets
  0x1FEE and 0x1FED (commit flags, [docs/memory-map.md](../../docs/memory-map.md)) and calls `wait_frames` (0x0CB886) with argument 2: game logic runs every second frame (30 times a second).
- The twin case 185 at 0x0C3C67 runs no game; it reads the return catalog from [0x215B] and calls
  `exit_to_catalog` ([docs/menu.md](../../docs/menu.md)).

## Gameplay

*(observed)*

- **SELECT COUNTRY**: twelve flags with three-letter codes, GBR, ITA, ESP, CMR, POR, NED, FRA,
  USA, GER, BRA, ARG and JPN. A on the first (GBR) picked it; the computer side was FRA.
- **SELECT LAYOUT**: six formations, 4-4-2, 4-3-3, 4-2-4, 3-4-3, 3-5-2 and 2-5-3.
- "READY GO!", then a large ball rolls in from the front of the screen and the match starts.
  HUD: **1P**, the flag and the score on the left, the score, the flag and **COM** on the right.
- The pitch is wider than the screen and scrolls left and right with the ball. The players of each
  team stand in straight vertical rows, as on a table-football rod, and the rows slide up and down
  together.
- In the generic run 1P scored (0 → 1 at about frame 2100): "GOAL!!" appeared and the big rolling
  ball restarted play.
- *(code, bank 1, ninth pass)* A match is **first to 5 goals**: when either side has more than 4,
  it ends with a win (message 3, sound 0x0A) if 1P has at least as many goals as COM, otherwise a
  loss (message 4, sound 0x0B) (`tablefootball_check_match_over` 0x06D200). The COM team is a
  random one of the other eleven countries with the player's formation
  (`tablefootball_match_setup` 0x06C373); FRA was drawn against GBR in a run.

the [Denver GMP-270C games overview](https://cdn-reichelt.de/documents/datenblatt/E910/DENVER_GMP-270_GAMES.pdf) (a PDF on cdn-reichelt.de for another handheld that carries the same game titles) gives the D-pad to choose and move, A to confirm and B to go back, and says the
up and down keys drag the players to shoot.

## Controls

| Button | Action |
|--------|--------|
| D-pad (menus) | choose country and layout *(inferred; only the first entries were chosen)* |
| A | confirm in the menus *(observed)* |
| Up / Down | slide the player's rows *(from the Denver overview; not isolated)* |
| B | back in the menus: on SELECT LAYOUT back to the country screen, on SELECT COUNTRY out of the game *(code, `tablefootball_formation_select` 0x06D504, `tablefootball_country_select` 0x06D25D)* |
| Back | the shared "paused" box *(observed)* |

## Screens and modes

SELECT COUNTRY → SELECT LAYOUT → READY GO! → match → GOAL!! *(observed)*. The end of a match was
not reached.

## Graphics

*(observed)* A striped green pitch with white markings, small top-down player sprites in two kits,
a dark green score bar with flags; the menus use flag cards and pitch diagrams on a stadium-brown
background.

## Sound

*(observed with `MYAC_SPU_TRACE=1`)* 114–135 sample starts per 300 frames throughout. Most
started waves: 0x1BD25F, 0x1BE4FF, 0x1BFBED.

## Unused content

None found. Only the first country and the first layout were tried.

## Notes for ports

- Logic every second frame (wait argument 2).

### Code map

*(code, bank 1)* `tablefootball_main` (0x06E709) is the per-frame handler; `tablefootball_init`
(0x06E694) runs on entry (music 0x0C); `tablefootball_screen_transitions` (0x06E600) handles
screen states 0–3 (fade in → play; 2 fade out; 3 leave to the menu), the template shared with
Crazy Push, Maze of Doors and others.

| Routine or RAM | Address | Role |
|---|---|---|
| `tablefootball_country_select` / `tablefootball_formation_select` | 0x06D25D / 0x06D504 | states 2 and 4: 4 × 3 flags / 3 × 2 formations; B back |
| `tablefootball_match_setup` | 0x06C373 | state 5: teams; COM a random other country, same formation |
| `tablefootball_formation_counts` | 0x06BDBE | defenders, midfielders, forwards per formation |
| `tablefootball_check_match_over` | 0x06D200 | first to 5 goals; win or loss |

## Open questions

- (Answered: a match is first to 5 goals; each formation sets the players per row
  (`tablefootball_formation_counts` 0x06BDBE) *(code)*.)

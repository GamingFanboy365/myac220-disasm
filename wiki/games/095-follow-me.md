# Follow Me (FOLLOW ME)

Markers used below: *(observed)* = seen in `myac220emu` with the user's own dump; *(code)* = read
from the disassembly, with CPU addresses in the bank named; *(inferred)* = a conclusion not
checked directly.

## Overview

| | |
|---|---|
| Catalog number | 95 |
| Program ID | 0x13 |
| Flash bank | 1 |
| Menu path | Mini Game → VENTURE, entry 7 of 21 ([docs/game-list.md](../../docs/game-list.md#mini-game--venture)) |
| Start it | `myac220emu ROM -c 95` |

A follow-the-leader game on a tiled floor: a winged girl walks a route and the player's boy has
to retrace it. Program 0x13 also runs [Soda Pop](088-soda-pop.md), [On Fire](096-on-fire.md),
[Color Bead Loops](087-color-bead-loops.md), [Magnet Boy](099-magnet-boy.md) and other Mini
Games.

Code entry points *(code, bank 1)*: case 95 of the program's main switch, at 0x0C3D1F, calls
**`followme_main` (0x0895DA)**, then the frame wait with argument 2 (call at 0x0C3D28).

## Gameplay

*(observed)*

- The playfield is a grey stone-tiled room (about 14 × 13 tiles) with a stone border. The HUD at
  the right shows **LEVEL** (as a Roman numeral, "I"), **SCORE**, a boy's head with a lives count
  (3) and three red hearts.
- Each round starts with the red-haired girl with wings and a halo at the left of the room. A blue
  Roman numeral ("II", then "I") is shown on the floor first, apparently a countdown; then
  "START!" *(the countdown reading is inferred)*.
- The girl flies off across the floor in a series of straight moves, leaving fading after-images,
  and the blue-haired boy appears and walks behind her. The score went up by 10 at a time
  (10, 20, 30) while the boy moved.
- When the boy stepped where the girl had not been, a black hole opened under him, "FAILED"
  appeared, and the lives count dropped by one (3 → 2 → 1 → 0). The round then restarted with the
  score reset to 0.
- After the lives count reached 0 a further round still started (frame 2 750–2 875); a game-over
  screen was not seen in 3 000 frames.

### Rules *(code, bank 1, seventh pass)*

- The girl flies along her path, a list of corner cells; the boy must follow it. Each **new cell**
  the boy steps on scores **10** (`followme_boy_update` 0x089237). A cell **off the girl's path**
  makes him fall (FAILED) (`followme_boy_off_path` 0x089071); some cells are blocked by the
  level's map bits and he cannot step there.
- **Hearts** are hit points within a round: 3 at the start. A monster within 16 pixels of the boy
  takes one heart (sfx 0x29), followed by a 48-tick grace time; at 0 hearts the boy is caught
  (`followme_monster_touch` 0x088647). Monsters walk back and forth along their own paths.
- **Holes** open and close every 60 frames (`followme_objects_anim_update` 0x088EA5); stepping on
  an open one is also a fall. A jump tile moves the boy two corners on along the girl's path
  (sfx 0x2A, `followme_boy_jump_tile` 0x089115; "jump tile" *inferred*).
- **Failing** (falling or being caught) shows FAILED, costs a life and **50 points** (not below
  0), and restarts the round (`followme_draw_banner` 0x088110). This fits the score going back to
  0 in play, where it was below 50 each time. With no lives left the game ends (banner 5) instead
  of FAILED (`followme_boy_anim_end` 0x088E63).
- Reaching the goal shows the next-level banner (banner 6, sfx 4), or the end banner 7.

## Controls

| Button | Action |
|--------|--------|
| D-pad | move the boy one tile at a time *(observed)* |
| A, B | no effect seen *(observed)* |
| Back (port C bit 11) | pause box with resume / exit; exit returns to the main menu (frame 1 078) *(observed)* |

## Screens and modes

Countdown → START! → follow → FAILED → retry *(observed)*. No level-clear screen was reached. The
banners [0x16EC] are 1–3 the count-down, 4 FAILED, 5 and 7 end of game, 6 next level
(`followme_draw_banner` 0x088110) *(code)*.

## Graphics

*(observed)* Small chibi-style character sprites on a large tiled floor; the right-hand panel is
dark stone with gold "LEVEL" and "SCORE" lettering and blue numerals.

## Sound

*(observed with `MYAC_SPU_TRACE=1`)* About 105–125 sample starts per 500 frames during play, 20
distinct waves. With no input after the start only 20 samples started, all in the first 500
frames.

## Unused content

None found.

## Notes for ports

- Frame wait argument 2 *(code)*.
- A failure takes 50 points off the score, not below 0 *(code)*; in play this showed as a reset to
  0 *(observed)*.

### Code map

*(code, bank 1)* `followme_main` (0x0895DA) is the per-frame handler; `followme_init` (0x089547)
runs on entry (music 0x1F); `followme_screen_transitions` (0x0894CE) handles screen states 0–3
(fade in → play; 2 fade out; 3 leave to the menu); `followme_read_keys` (0x087BDA) reads A, B and
the D-pad into 0x16FB only while [0x16EC] = 0 (`followme_input_allowed` 0x087BC7), so keys are
ignored during the demonstration and banners *(inferred)*.

| Routine or RAM | Address | Role |
|---|---|---|
| `followme_round_init` / `followme_level_build` | 0x087B3C / 0x08798B | round set-up, hearts 3 / objects and paths for the level |
| `followme_boy_update` | 0x089237 | D-pad step, +10 per new cell, off-path fall, holes, goal |
| `followme_boy_off_path` / `followme_boy_jump_tile` | 0x089071 / 0x089115 | fall test / jump two corners on |
| `followme_monster_touch` | 0x088647 | a heart per touch, 48-tick grace; 0 = caught |
| `followme_walkers_update` | 0x0887F6 | the girl and monsters move along their paths |
| `followme_objects_anim_update` | 0x088EA5 | animations; holes open and close every 60 frames |
| `followme_draw_banner` | 0x088110 | banners; FAILED costs a life and 50 points |
| `followme_draw_hud` | 0x088027 | LEVEL, SCORE, lives, hearts |
| [0x1602] / [0x1606] / [0x1607] / [0x16F5] | RAM | level / score / lives / hearts |

## Open questions

- How long are the routes and how many levels there are. (Answered: hearts are hit points against
  monsters; the last life ends the game with banner 5 *(code)*.)

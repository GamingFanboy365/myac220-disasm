# Earn Stars (EARN STARS)

Markers used below: *(observed)* = seen in `myac220emu` with the user's own dump; *(code)* = read
from the disassembly, with CPU addresses in the bank named; *(inferred)* = a conclusion not
checked directly.

## Overview

| | |
|---|---|
| Catalog number | 427 |
| Program ID | 0x51 |
| Flash bank | 5 |
| Menu path | Mini Game → PUZZLE, entry 29 of 36 ([docs/game-list.md](../../docs/game-list.md#mini-game--puzzle)) |
| Start it | `myac220emu ROM -c 427` |

A space puzzle: the player moves a cursor onto a planet and presses A to grow a ring around it;
every star creature inside the ring is caught (+10), and the level is clear when all of the
level's stars are caught. Rings must not touch each other: a ring that overlaps another fails the
level *(code; catching stars and comets observed)*. The red flaming creatures that fly across the screen are comets: they
come on random timers, also with no input at all, and a comet inside a ring when A grows it is
caught for **+100** *(code, observed)*. Earlier versions of this article took the comets first for
shots launched with A and then for decoration, and called the planets and stars "pieces" to be
pushed or removed.
Program 0x51 also runs [Button Jumper](424-button-jumper.md),
[Cylinders](429-cylinders.md), [Dudu Rush](426-dudu-rush.md),
[Earth Shaker](428-earth-shaker.md), [Balance Ball](421-balance-ball.md),
[Balloon Archer](422-balloon-archer.md), [Air Defense](420-air-defense.md),
[Bubble Shooter](423-bubble-shooter.md) and [Colorful Box](425-colorful-box.md).

Code entry points *(code, bank 5)*:

- `main` case 427 at 0x08FC0B calls **`earnstars_main` (0x095B54)**, then the battery icon
  routine, sets 0x1FEE and calls `wait_frames` with argument 2 (call at 0x08FC14).
- The twin case 527 at 0x08FC19 reads the return catalog from [0x215B] and calls
  `exit_to_catalog`.
- `earnstars_main` calls `sound_play_music` (0x08CBF2) at 0x095BF5 *(code)*.

## Gameplay

*(observed)*

- "Level 1" banner over a blue nebula with a moon and small asteroids. HUD: **Level 1** at top
  left, the score (**0**) at top right (`earnstars_draw_score` 0x078EAD draws [0x1603] there
  *(code)*).
- Level 1: two white-and-purple ringed planets, two small green star-shaped creatures, and a
  yellow arrow cursor in the middle.
- The D-pad moves the arrow freely (it slides while held, faster the longer the key is held).
- Red creatures with flame trails fly across the screen in straight lines from the edges. An
  earlier run took them for shots launched with A and saw their paths bend near the planets. A
  1 200-frame run **with no input at all** showed the same creatures, coming in from the right,
  the top and the left and crossing the planets without changing course *(observed, frames
  280–1 160)*. The code starts them on random timers (see Rules), so they are not launched by A.
- With the arrow moved onto the right-hand planet, a first A press drew a pale ring around the
  planet (score still 0); a second A press widened it, a small dark dot just above the planet
  vanished in a burst of yellow stars, and the score went from 0 to **100** *(observed, A at frames
  360 and 500)*. A later run explains this: with the arrow on the right-hand planet and A at
  frames 470 and 500, a comet was crossing the planet when the ring grew; it vanished in the same
  burst of yellow stars and the score went to **100**, written by `earnstars_comet_hit` (pc
  0x058C0C, frame 501) *(observed with `MYAC_WATCH=1603`)*.
- With the arrow on the left-hand planet and A pressed every 50 frames, the ring grew with each
  press; at the fourth press it reached the green star above the planet, which shrank into the
  ring, and the score went to **10** (written at 0x058B9F in `earnstars_star_caught`, frame 531)
  *(observed)*.

### Rules

*(code, bank 5)*

- **20 levels** ([0x1602] = level − 1). States [0x1606]: 0 level banner, 1 play, 2 level clear,
  3 failed. Each level's planets (8 × 7-word records at 0x160D, count from the table at 0xAB31) are
  copied from the table at 0xB0F7 (`earnstars_load_level` 0x078D14), which also stores the score
  at the start of the level in [0x1604] and puts the cursor at (0xA0, 0x78).
- **Cursor:** the D-pad moves it ([0x1607]/[0x1608], x 0–300, y 0–220). The step [0x1609] starts
  at 2 pixels per game frame and grows by 1 every second game frame up to 8; it falls back to 0 when
  no key is held (`earnstars_read_input` 0x0934E3). Observed with Right held: x went 0xA0, 0xA2,
  0xA4, 0xA6, 0xA9, 0xAD, 0xB2, 0xB8, 0xBF, 0xC7, then +8 per game frame *(observed)*.
- **Planets and rings.** Each planet is a 7-word record at 0x160D; its ring is a circle (kind 1)
  or a polygon from the vertex tables at 0xB181.. (kinds 2–4), with an orientation (+1) and a size
  step (+3) *(code, `earnstars_get_ring_polygon` 0x058C75)*.
- **A** (newly pressed) acts on each planet under the cursor (`earnstars_cursor_on_piece`
  0x058655): its ring grows one size step, at most **7 times per planet** (its counter +3 must be 6
  or less), and **not for planets of kind 7 or 8** (0x09360B–0x093617).
  `earnstars_piece_action` (0x058A18) runs the handler of the ring kind (circle 0x0593C6, polygons
  0x0595CC/0x0597D9/0x0599E6, each sfx 0x2D); then `earnstars_check_overlap` (0x059BF3) tests the
  ring against all the others.
- **Stars** (7-word records at 0x1645; +2: 0 idle, 1 twinkling, 2 caught): every star inside the
  grown ring (radius from the table at 0xB1D1 by size step, star radius 11) is caught,
  **+10** (`earnstars_star_caught` 0x058B8B). For the polygon rings a star counts when it touches
  the ring's area (`earnstars_polygon_touches_circle` 0x0577D5) *(code)*.
- **Comets** (records at 0x1727): a comet within 13 of the circle ring, or inside a polygon ring
  (`earnstars_polygon_holds_circle` 0x057B1C), when A grows it is caught, **+100**, with the burst
  of yellow stars at its place (`earnstars_comet_hit` 0x058C02) *(code, observed)*.
- **Fail:** if the grown ring overlaps another planet's ring (bounding circles, then edge pairs:
  `earnstars_rings_overlap` 0x057EE9), both are marked, sfx 0x2E plays and the state is 3; after
  120 game frames the score is put back to its value at the level start and the level starts
  again (`earnstars_failed_wait` 0x0790E0). There are no lives.
- **Clear:** after each ring step `earnstars_check_clear` (0x058A54, sfx 0x2C) looks at the stars;
  when none is left idle or twinkling it ends the level (sfx 0x14, state 2) and places a bonus
  burst (effect kind 9 at 0x1739) on every planet. After 120 game frames the next level; after
  level 20 the game stays on the clear screen and exits to the catalog after 9 × 40 game frames
  (`earnstars_level_clear` 0x079057). (An earlier reading had the pieces themselves become kind 9;
  the writes go to the effect records.)
- **B** restarts the level: the score goes back to [0x1604] and `earnstars_load_level` runs
  (0x093665).
- **Comet flights:** two comets at 0x1727 wait off-screen for rand(200) + 50 game frames, then
  `earnstars_launch_comet` (0x079C2A) picks one of 8 edges or corners with rand(8) and a velocity
  from the table at 0xB150 (`earnstars_update_particles` 0x079361). They are only tested when a
  ring grows (above); an earlier version of this article called them decoration.

## Controls

| Button | Action |
|--------|--------|
| D-pad | move the arrow; it speeds up from 2 to 8 pixels per game frame while held *(observed, code)* |
| A | grow the ring of the planet under the arrow (at most 7 times per planet), catching the stars and comets inside it *(code, observed)*. It does **not** launch the red comets (an earlier reading) |
| B | restart the level with the score it started with *(code, `earnstars_read_input` 0x0934E3 at 0x093665)*; no visible effect was seen at the very start of level 1, where nothing had changed *(observed)* |
| Back | the shared "paused" box *(observed)* |

## Screens and modes

Level n → play *(observed)* → level clear → next level, or failed → the same level; after level 20 the exit *(code)*. Level end and later levels were not reached in the emulator.

## Graphics

*(observed)* A photo-like deep-space background; glossy ringed planets; small animated star and
comet creatures with bright flame trails; a yellow italic HUD font.

## Sound

*(observed with `MYAC_SPU_TRACE=1`, 2 400 frames)* 108–136 sample starts per 300 frames, 28
distinct waves (the most of the PUZZLE games); none while the pause box was up.

## Unused content

None found by the dead-code/table scan ([tools/find_unused.py](../../tools/find_unused.py), 2026-12-08).

## Notes for ports

- 2-frame wait *(code)*.

### Code map

*(code, bank 5)* One small frame-loop engine shared with the other games of this group (Polar Bear,
Icecream, Happy Smile, Funny Face, Earn Stars): on entry the game RAM 0x1600.. (0x17F words) is
cleared and the random generator seeded from the frame counter [0x2044]; then every frame the
screen set-up (only while [0x1600] is 0), input, update and drawing run.

| Routine or RAM | Address | Role |
|---|---|---|
| `earnstars_main` | 0x095B54 | per-frame handler |
| `earnstars_init` | 0x095B7D | RAM clear, srand, music 5 |
| `earnstars_screen_setup` | 0x093456 | palette, TEXT layer 0 map, start-up routines, fade-in |
| `earnstars_read_input` | 0x0934E3 | reads the D-pad, A and B |
| `earnstars_update` | 0x093695 | game logic step: switch on the state (banner wait, pieces, particles, bonus effects, clear, failed) |
| `earnstars_draw` | 0x0934A5 | sprite drawing |
| [0x1600] | RAM | frame counter (0 = set up the screen) |
| `earnstars_load_level` | 0x078D14 | level planets from table 0xB0F7, cursor to the centre |
| `earnstars_cursor_on_piece` | 0x058655 | cursor on a planet test |
| `earnstars_piece_action` | 0x058A18 | ring handler by kind 1–4 |
| `earnstars_ring_circle` | 0x0593C6 | kind 1: circle ring, catches stars and comets |
| `earnstars_ring_kind2` / `_kind3` / `_kind4` | 0x0595CC / 0x0597D9 / 0x0599E6 | polygon rings, the same tests |
| `earnstars_get_ring_polygon` | 0x058C75 | vertex list of a polygon ring (tables 0xB181..) |
| `earnstars_check_overlap` | 0x059BF3 | ring overlap → failed |
| `earnstars_rings_overlap` | 0x057EE9 | two rings: bounding circles, then edge crossings |
| `earnstars_check_clear` | 0x058A54 | all stars caught → level clear, bursts on the planets |
| `earnstars_star_caught` / `earnstars_comet_hit` | 0x058B8B / 0x058C02 | +10 / +100 (third-pass names `earnstars_piece_done` / `earnstars_piece_removed`) |
| `earnstars_dist_sq`, `_dot`, `_cross`, `_segments_cross`, `_point_near_segment`, `_circles_touch` | 0x05721C–0x057705 | 32-bit geometry helpers |
| `earnstars_level_clear` | 0x079057 | state 2: next level or exit after level 20 |
| `earnstars_failed_wait` | 0x0790E0 | state 3: restart the level after 120 frames |
| `earnstars_update_particles` | 0x079361 | star particles and the two comets |
| `earnstars_launch_comet` | 0x079C2A | comet from one of 8 edges |
| [0x1602] | RAM | level − 1 |
| [0x1603] / [0x1604] | RAM | score / score at the level start |
| [0x1606] | RAM | state |
| [0x1607] / [0x1608] / [0x1609] | RAM | cursor x / y / speed |
| 0x160D | RAM | planets (8 × 7 words) |
| 0x1645 | RAM | stars (7-word records; +2 state) |
| 0x1727 | RAM | the two comets |
| 0x1739 | RAM | bonus burst effects (8) |

## Open questions

- What planets of kind 7 and 8 are (A does not grow their rings) and which levels use the polygon
  rings. (Answered: the planets are grown with A to catch the stars, which clears the level; the
  red creatures are comets, caught for +100 by a growing ring, not shots and not decoration.)

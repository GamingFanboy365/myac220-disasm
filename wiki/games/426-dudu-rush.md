# Dudu Rush

Markers used below: *(observed)* = seen in `myac220emu` with the user's own dump; *(code)* = read
from the disassembly, with CPU addresses in the bank named; *(inferred)* = a conclusion not
checked directly.

## Overview

| | |
|---|---|
| Catalog number | 426 |
| Program ID | 0x51 |
| Flash bank | 5 |
| Menu path | Mini Game → ACTION, entry 28 of 32 ([docs/game-list.md](../../docs/game-list.md)) |
| Settings screen | none |
| Start the game directly | `myac220emu ROM -c 426` |

An endless runner: a caveman boy runs to the right on his own across grassy cliff tops in a
jungle, and the player makes him jump the gaps *(observed)*.

Program 0x51 is shared with 9 other games: Air Defense, [Balance Ball](421-balance-ball.md), [Balloon Archer](422-balloon-archer.md), Bubble Shooter, Button Jumper, Colorful Box, Earn Stars, [Earth Shaker](428-earth-shaker.md), Cylinders. Games in one program share
its code and library routines *(code: one `main` dispatches all of them)*.

Code entry points *(code, bank 5)*:

- `main` case 426 at 0x08FBF5 calls **`dudurush_main` (0x08B811)**, then `menu_draw_battery`, sets
  0x1FEE (commit flags, [docs/memory-map.md](../../docs/memory-map.md)) and calls `wait_frames` (0x027FAB) with argument 2: game logic runs every second frame (30 times a second).
- The twin case 526 at 0x08FC03 runs no game; it reads the return catalog from [0x215B] and calls
  `exit_to_catalog` ([docs/menu.md](../../docs/menu.md)).

## Gameplay

*(observed)*

- HUD: **DIST** with a distance in metres at the top left and a red star with a count at the top
  right.
- The boy runs without input. The ground is a series of grassy rock ledges with gaps between them;
  red stars float above some ledges; a red pterodactyl sweeps across the top of the screen.
- Falling into a gap ends the run. Without any input the first run ended at 3 m (about frame
  170).
- At the end a parchment scroll between two crossed spears shows **SCORES** (DIST and stars of
  this run), **BEST** (the best DIST and stars) and an **OK** button. A on OK starts a new run;
  **B** on the scroll left the game for the main menu (`bank 5 -> 0 … game=0000` at frame 320
  with `-c 426`).
- The best distance seen was 7 m. Whether the pterodactyl can catch the boy was not determined.

### Rules

*(code, bank 5)*

- States [0x1602]: 0 run, 1 score scroll (`dudurush_set_state` 0x08BEE8).
- A pressed makes the boy jump (sfx 0x27, vertical speed [0x160E] = −2500) when he can; in the
  start action 0x0B, A starts the run (`dudurush_jump_input` 0x085CF9). Landing and falling play
  sfx 0x28 (`dudurush_update_boy` 0x08648C).
- Once the boy is gone ([0x1605] = 0) the game waits 20 game frames and shows the scroll
  (`dudurush_draw_boy` 0x08E81A).
- On the scroll, B pressed exits (sfx 0x21). A pressed and released plays sfx 0x21 and starts a
  new run; first **BEST is replaced by this run when its DIST is larger** (the stars go with it,
  [0x161B]/[0x161C]) (`dudurush_score_input` 0x093D61).
- `dudurush_init` sets BEST to 0 on every entry (0x08BA49–0x08BA4C), so BEST only lasts while the
  game is running; the device saves no game data.

the [Denver GMP-270C games overview](https://cdn-reichelt.de/documents/datenblatt/E910/DENVER_GMP-270_GAMES.pdf) (a PDF on cdn-reichelt.de for another handheld that carries the same game titles) says a caveman is running to the city after an invitation and has to get past obstacles
on the way at a fast tempo, using items to help.

## Controls

| Button | Action |
|--------|--------|
| A | jump *(observed: A at frames 85–95 cleared the first gap)*; on the scroll, OK / new run *(observed)* |
| Up | no jump *(observed)* |
| B | on the scroll, leave the game *(observed)* |
| Back | the shared "paused" box *(observed)* |

## Screens and modes

Run → SCORES / BEST scroll → new run (A) or main menu (B) *(observed)*.

## Graphics

*(observed)* A dense painted jungle with hanging vines and a waterfall in a valley behind, grassy
rock ledges with carved spiral stones, a scrolling background in layers.

## Sound

*(observed with `MYAC_SPU_TRACE=1`)* 103–106 sample starts per 300 frames while the game ran.
Most started waves: 0x1A8628, 0x1A873A, 0x1A666C.

## Unused content

None found by the dead-code/table scan ([tools/find_unused.py](../../tools/find_unused.py), 2026-12-08).

## Notes for ports

- Logic every second frame (wait argument 2).
- The run ends on the first fall; BEST is kept between runs in RAM only and is cleared each time
  the game is entered *(code, 0x08BA49)*.

### Code map

*(code, bank 5)*

| Routine or RAM | Address | Role |
|---|---|---|
| `dudurush_main` | 0x08B811 | per-frame handler |
| `dudurush_init` | 0x08B9E8 | on entry: system_init, RAM clear, sub_08BEE8, 11 palette sets, 0x161B/0x161C |
| `dudurush_clear_unused_sprites` | 0x08BFD4 | frees sprite slots used last frame but not this one |
| `dudurush_do_pending_fade` | 0x08BEF6 | fade request [0x1604]: 0x5A in, 0x5B out |
| `dudurush_new_run` | 0x08D6B8 | state 0 set-up: music 4, map views, ground and objects (rand), the boy |
| `dudurush_update` | 0x08504B | state 0 each frame: jump input, ground, stars, pterodactyl, boy, new ledges |
| `dudurush_jump_input` | 0x085CF9 | A: jump, or start the run |
| `dudurush_update_boy` | 0x08648C | movement, landing, falling |
| `dudurush_draw_hud` | 0x08E595 | DIST and the star count |
| `dudurush_draw_boy` | 0x08E81A | the boy; the scroll 20 frames after he is gone |
| `dudurush_score_scroll` | 0x093E0C | state 1: SCORES, BEST, OK |
| `dudurush_score_input` | 0x093D61 | B exits; A: update BEST, new run |
| [0x1600] / [0x1601] | RAM | sprite slots used last frame / this frame |
| [0x1602] | RAM | state |
| [0x160B] | RAM | the boy's action |
| [0x1615] / [0x1617] | RAM | DIST / stars of this run |
| [0x161B] / [0x161C] | RAM | BEST DIST / its stars |
| [0x1604] | RAM | fade request |

## Open questions

- What are the stars for, and are there other obstacles further on?

# Super Brick (SUPER BRICK)

Markers used below: *(observed)* = seen in `myac220emu` with the user's own dump; *(code)* = read
from the disassembly, with CPU addresses in the bank named; *(inferred)* = a conclusion not
checked directly.

## Overview

| | |
|---|---|
| Catalog number | 223 |
| Program ID | 0x41 |
| Flash bank | 4 |
| Menu path | Mini Game → PUZZLE, entry 18 of 36 ([docs/game-list.md](../../docs/game-list.md#mini-game--puzzle)) |
| Start it | `myac220emu ROM -c 223` |

A gem puzzle inside a small wall of bricks: a **MISSION** list asks for two pink, two green, two
yellow and two blue gems, so the aim is probably to clear gems of each colour by moving them
together *(inferred; no gem was moved or cleared in the runs)*. Program 0x41 also runs
[Panda Labyrinth](230-panda-labyrinth.md), [Seize Jewelry](222-seize-jewelry.md),
[Greedy Girl](229-greedy-girl.md), [Good Fisherman](218-good-fisherman.md),
[Open Gold Box](221-open-gold-box.md), [Gas Station](226-gas-station.md),
[Cake Store](232-cake-store.md), [Motocross](220-motocross.md), [Dodgeball](228-dodgeball.md),
[Beach Volleyball](231-beach-volleyball.md), [Cake Party](215-cake-party.md),
[Super Porter](225-super-porter.md) and other games.

Code entry points *(code, bank 4)*:

- `main` case 223 at 0x08E3F7 calls **`superbrick_main` (0x068E18)**, then the battery icon
  routine, sets 0x1FEE and calls `wait_frames` with argument 2 (call at 0x08E400).
- The twin case 323 at 0x08E405 reads the return catalog from [0x215B] and calls
  `exit_to_catalog`.

## Gameplay

*(observed)*

- "LEVEL-1" banner. Top bar: **SCORE 0000**, **LEVEL 1**, **BONUS 0300**. BONUS counts down by
  10 about every 80–100 frames.
- At the left a parchment **MISSION** card lists pink × 2, green × 2, yellow × 2, blue × 2, with a
  blue **RESET** button below.
- The board is a small structure of brown brick cells (roughly 8 × 4, with a step at the top
  right) in front of a rocky canyon; faceted gems of the four colours sit in some cells.
- A red arrow pointer moves cell by cell; a green dashed frame marks the cell under it. Holding
  A put green corner marks on the gem under the pointer. In the first runs, pressing a direction
  while holding A, or A then a direction, did not visibly move a gem.
- *(code, bank 4, ninth pass)* **Moving a gem.** Pressing A on a resting gem picks it (sfx 5).
  While A is held, Left or Right moves the gem one cell to that side if the cell there is empty
  (sfx 0x2B), and the pointer follows; arrows beside the gem show the free sides
  (`superbrick_pointer_input` 0x067A6C, `superbrick_draw_move_arrows` 0x06782E). Without A the
  pointer moves freely. *(observed)* With the pointer placed on the green gem of level 1 that has
  an empty cell to its right (`MYAC_POKE="161B=B5@305-308;161C=68@305-308"`, `-c 223`), A held
  from frame 320 to 400 and Right pressed at 340–343, the gem moved one cell right and the pointer
  x went from 0xB5 to 0xC6. The earlier "no move" was most likely a gem with no empty cell beside
  it *(inferred)*.
- *(code, ninth pass)* **Clearing.** A resting gem with a gem of the same kind above, below, left
  or right: both vanish (`superbrick_mark_matches` 0x067EC4). A vanishing gem scores, lowers its
  colour's MISSION count and the gems still wanted; at 0 the level is clear (banner 0x65, or 0x66
  after level 12, sfx 2) (`superbrick_draw_gem` 0x067CBE). Gems fall into empty cells below them,
  with sfx 0x2D on landing (`superbrick_gem_fall` 0x068152). There are 12 levels (the level tables
  at 0x9EE7 / 0x9EF3).
- *(code, ninth pass)* **BONUS** starts at 300 and counts down in play; at 0 the game shows banner
  0x69, with sfx 4 (`superbrick_bonus_clock` 0x08614A). What that banner leads to was not
  followed.
- B restarted the level (BONUS back to 0300).
- *(Eleventh pass.)* **Special cells** (`superbrick_update_special_cell` 0x0683A1; the cells seen
  in RAM dumps and patch-out images of levels 1, 4, 5, 9 and 12 *(observed)*, what each does from
  the code; the roles are *inferred* from it):
  - a **blue box** (levels 5 and 9);
  - on level 4 a **magnet** at the top and a **pressure switch** at the bottom: a gem on the switch
    turns the magnet on, and it lifts the gems in its column 3 px a frame (sfx 0x2C);
  - on level 5 a **cannon** (row 4, column 1) whose beam removes the gems in its row that a blue
    box does not shield; the beam's length is set by the blue box's column
    (`superbrick_set_beam_range` 0x0689F7);
  - on level 5 **crumbling blocks** that give way under a gem after 8 steps (one every 4 ticks),
    and the gem falls.

## Controls

| Button | Action |
|--------|--------|
| D-pad | move the pointer *(observed)* |
| A | pick the gem under the pointer (corner marks while held) *(observed)*; with A held, Left/Right move the gem one cell into an empty cell *(code, 0x067A6C; observed)* |
| B | restart the level *(observed)* |
| Back | the shared "paused" box *(observed)* |

## Screens and modes

LEVEL n → play *(observed)*. A gem move was seen (ninth pass); a clear, mission completion or
time-out of the bonus was not. In code: a cleared mission shows the clear banner (0x65, 0x66
after the last of 12 levels), and BONUS 0 shows banner 0x69 *(code)*.

## Graphics

*(observed)* A desert canyon with sandstone cliffs and blue sky, framed by a carved sandstone
border; small faceted gem sprites; green and yellow pixel digits in the top bar.

## Sound

*(observed with `MYAC_SPU_TRACE=1`, 2 400 frames)* 85–96 sample starts per 300 frames, 18
distinct waves; none while the pause box was up.

## Unused content

None found by the dead-code/table scan ([tools/find_unused.py](../../tools/find_unused.py), 2026-12-08).

## Notes for ports

- 2-frame wait *(code)*.

### Code map

*(code, bank 4; Gold Miner template)* `superbrick_main` (0x068E18) is the per-frame handler;
`superbrick_init` (0x08588D) runs on entry (music 8); `superbrick_play_frame` (0x068DF9) is state 0
of [0x1601]; `superbrick_handle_fade_request` (0x085824) runs fades from [0x1600]. The gem and
mission routines named in the ninth pass:

| Routine or RAM | Address | Role |
|---|---|---|
| `superbrick_pointer_input` | 0x067A6C | pointer; A picks a gem, A held + Left/Right moves it |
| `superbrick_draw_move_arrows` | 0x06782E | arrows on the free sides of the picked gem |
| `superbrick_mark_matches` | 0x067EC4 | touching gems of one kind vanish |
| `superbrick_draw_gem` | 0x067CBE | gem drawing; a vanished gem scores and lowers the mission count |
| `superbrick_gem_fall` | 0x068152 | gems fall into empty cells (sfx 0x2D) |
| `superbrick_bonus_clock` | 0x08614A | BONUS countdown; banner 0x69 at 0 |
| `superbrick_update_special_cell` / `superbrick_set_beam_range` | 0x0683A1 / 0x0689F7 | blue box, magnet and switch, cannon, crumbling block / the cannon beam's length |
| [0x162A] | RAM | 1 while a gem is on the level-4 switch (magnet on) |
| [0x161B]/[0x161C] / [0x1628] | RAM | pointer x/y / a gem picked |
| [0x1611] / [0x1616] / [0x1606] / [0x18F3] | RAM | SCORE / BONUS / level / gems still wanted |

## Open questions

- Whether the bonus counts into the score, and what banner 0x69 (BONUS 0) leads to. (Answered:
  A held + Left/Right moves a gem; touching gems of one kind vanish; gems fall *(code, observed)*.)

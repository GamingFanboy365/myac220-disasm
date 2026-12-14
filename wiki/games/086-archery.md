# Archery

Markers used below: *(observed)* = seen in `myac220emu` with the user's own dump; *(code)* = read
from the disassembly, with CPU addresses in the bank named; *(inferred)* = a conclusion not
checked directly.

## Overview

| | |
|---|---|
| Catalog number | 86 |
| Program ID | 0x13 |
| Flash bank | 1 |
| Menu path | Mini Game → SPORT, entry 8 of 19 ([docs/game-list.md](../../docs/game-list.md)) |
| Settings screen | none |
| Start the game directly | `myac220emu ROM -c 86` |

Target archery seen from behind the archer: a boy in a white bucket hat shoots at a target on a
meadow, allowing for the wind *(observed)*.

Program 0x13 is shared with 13 other games: [Crossing](084-crossing.md), [Table Football](085-table-football.md), Color Bead Loops, [Soda Pop](088-soda-pop.md), Shape Switcher, [Crazy Push](091-crazy-push.md), Maze Of Doors, Spin Match, [Climbing Expert](094-climbing-expert.md), [Follow Me](095-follow-me.md), [On Fire](096-on-fire.md), [Jack Adventure](097-jack-adventure.md), Magnet Boy. Games in one program share
its code and library routines *(code: one `main` dispatches all of them)*.

Code entry points *(code, bank 1)*:

- `main` case 86 at 0x0C3C6F calls **`archery_main` (0x0B5BA8)**, then `menu_draw_battery`, sets
  0x1FEE (commit flags, [docs/memory-map.md](../../docs/memory-map.md)) and calls `wait_frames` (0x0CB886) with argument 2: game logic runs every second frame (30 times a second).
- The twin case 186 at 0x0C3C7D runs no game; it reads the return catalog from [0x215B] and calls
  `exit_to_catalog` ([docs/menu.md](../../docs/menu.md)).

## Gameplay

*(observed)*

- "START!". HUD: **WIND** with a speed in m/s and a direction arrow at the top left, **ROUND 1**
  with a score box at the top right, and a row of ten arrow icons at the bottom right.
- Before shooting, the view (target and flag) drifts slowly left and right; the archer can be
  moved with Left/Right.
- Holding A raises the bow and shows a vertical power gauge that fills from green to red; the
  view keeps swaying. Releasing A shoots. One arrow icon disappears per shot.
- In the test shot (A held for 80 frames) the arrow flew off to the left of the target and scored
  nothing. After the shot the wind changed from 4.0 to 3.2 m/s.

### Rules

*(code, bank 1)*

- **3 rounds of 10 arrows** ([0x1604] round 0–2, [0x1605] arrows shot in the round). *(Tenth
  pass, code.)* The ten arrow icons start at x 0xD2, 10 pixels apart, at y 0xF0, and are reset at
  the start of each round (`archery_reset_arrows` 0x0B4F3C, called by `archery_init` and
  `archery_round_end`).
- **Wind:** a new random wind after each arrow: direction [0x1663] from rand(100), speed [0x1664]
  from rand(15), shown as d.d m/s (`archery_new_wind` 0x0B4ED7, `archery_draw_wind` 0x0B5160).
  The speed band (up to 5, up to 10, above) sets further values used in flight.
- **Sway:** the view and the target centre move back and forth, turning at 0x53 and 0xC7
  (`archery_sway_target` 0x0B50B9).
- **Shooting:** holding A fills the power [0x1611] up to 10 (sfx 0x24); releasing shoots
  (`archery_read_input` 0x0B5546). In flight the arrow's height and scale grow with the power and
  are moved by the wind (`archery_update_arrow` 0x0B535A).
- **Scoring:** the distance between the arrow and the target centre (square root of dx² + dy²)
  gives the ring points (`archery_score_hit` 0x0B5245).
- **Round end:** after the 10th arrow and 60 frames, rounds 1 and 2 show the round score until A
  or 200 frames, then the next round. After round 3 the result panel shows a **rank** chosen by
  the total: up to 599, up to 1199, up to 1999, or more (frames 2–5 of sprite set 0x4E), with
  three rows of marks (`archery_round_end` 0x0B58BE). The rank pictures were not seen.

the [Denver GMP-270C games overview](https://cdn-reichelt.de/documents/datenblatt/E910/DENVER_GMP-270_GAMES.pdf) (a PDF on cdn-reichelt.de for another handheld that carries the same game titles) gives the D-pad to move and A to shoot, and describes pulling the bow with the key and
letting the arrow go.

## Controls

| Button | Action |
|--------|--------|
| Left / Right | move the archer / aim *(observed)* |
| A (hold) | draw the bow, power gauge fills *(observed)* |
| A (release) | shoot *(observed)* |
| B | no visible effect *(observed)* |
| Back | the shared "paused" box *(observed)* |

## Screens and modes

START! → shots *(observed)* → round score after rounds 1 and 2 → result panel with a rank after round 3 *(code)*. The round end was not reached in the emulator.

## Graphics

*(observed)* A sunny meadow with flowers in the foreground, a forest at the right, a yellow flag
showing the wind, a white target board; a large sprite of the archer seen from behind.

## Sound

*(observed with `MYAC_SPU_TRACE=1`)* 127–168 sample starts per 300 frames throughout. Most
started waves: 0x1BC7CB, 0x1BBE71, 0x1E6D01.

## Unused content

None found by the dead-code/table scan ([tools/find_unused.py](../../tools/find_unused.py), 2026-12-08).

## Notes for ports

- Logic every second frame (wait argument 2).
- The hold time of A sets the shot power, up to 10 *(code, `archery_read_input` 0x0B5546)*.

### Code map

*(code, bank 1)* `archery_main` (0x0B5BA8) is the per-frame handler; `archery_init` (0x0B4F81)
runs on entry (music 0x17); `archery_play` (0x0B5B98) is state 0 (state 1 leaves to the menu);
`archery_do_pending_fade` (0x0B4EA7) runs the fade request in [0x1610].

| Routine or RAM | Address | Role |
|---|---|---|
| `archery_draw_screen` | 0x0B5753 | background, wind, ROUND digit, score |
| `archery_new_wind` / `archery_draw_wind` | 0x0B4ED7 / 0x0B5160 | random wind; WIND display |
| `archery_sway_target` | 0x0B50B9 | view and target sway |
| `archery_read_input` | 0x0B5546 | Left/Right archer; A power and shot |
| `archery_update_arrow` / `archery_score_hit` | 0x0B535A / 0x0B5245 | flight; ring points by distance |
| `archery_round_end` | 0x0B58BE | round score; final rank |
| `archery_start_banner` | 0x0B5B18 | START! for 0x5A frames |
| [0x1604] / [0x1605] | RAM | round 0–2 / arrows in the round |
| [0x160B] | RAM | score |
| [0x1611] | RAM | power |
| [0x1663] / [0x1664] | RAM | wind direction / speed |

## Open questions

- How many points each ring gives, and how strongly the wind moves an arrow. (Answered: 3 rounds
  of 10 arrows, scored by distance from the centre, with a rank at the end *(code)*.)

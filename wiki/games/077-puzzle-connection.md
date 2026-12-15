# Puzzle Connection (PUZZLE CONNECTION)

Markers used below: *(observed)* = seen in `myac220emu` with the user's own dump; *(code)* = read
from the disassembly, with CPU addresses in the bank named; *(inferred)* = a conclusion not
checked directly.

## Overview

| | |
|---|---|
| Catalog number | 77 |
| Program ID | 0x42 |
| Flash bank | 4 |
| Menu path | Mini Game → PUZZLE, entry 12 of 36 ([docs/game-list.md](../../docs/game-list.md#mini-game--puzzle)) |
| Start it | `myac220emu ROM -c 77` |

A puzzle with towers and links on an isometric sand clearing: a crystal tower, a chain of small
blue domed pylons joined by white links, and a blue stepped pyramid *(observed)*. The way to play
is only partly known: A on a piece picks it up and releasing A on another cell tries a move
*(code)*; A on the crystal tower did change the board and the score *(observed)*, but a complete
move was not made (see Gameplay). Program 0x42 also runs
[Swim](024-swim.md), [Build Road](072-build-road.md), [Transmover](079-transmover.md),
[Balloon Boy](070-balloon-boy.md), [Crazy Fighter](071-crazy-fighter.md),
[Jumping Boy](075-jumping-boy.md), [Rescue Pets](078-rescue-pets.md),
[Motorboat](076-motorboat.md), Castle Smasher and Escape The Trap.

Code entry points *(code, bank 4)*:

- `main` case 77 at 0x08E302 calls **`puzzleconnection_main` (0x04D3D3)**, then the battery icon
  routine, sets 0x1FEE and calls `wait_frames` with argument 2 (call at 0x08E30B).
- The twin case 177 at 0x08E310 reads the return catalog from [0x215B] and calls
  `exit_to_catalog`.

## Gameplay

*(observed)*

- "STAGE 1" banner. HUD: **ENERGY 5/5** at top left, **SCORE 00000** at top right.
- Stage 1: at lower left a dark spiky tower on a blue base with a glowing cyan crystal; from it a
  diagonal chain of three blue onion-domed pylons joined by white links runs up-right to a blue
  stepped pyramid. Pine trees ring the clearing.
- A white glove moves over the clearing with the D-pad. A and B presses on the pylons, the links
  and empty ground changed nothing, and ENERGY stayed 5/5 in two runs (2 400 and 900 frames).
- *(code, bank 4, ninth pass)* **Moving pieces.** `puzzleconnection_glove_input` (0x04D778): the
  D-pad moves the glove 2–10 pixels a frame, faster the longer it is held. A newly pressed on a
  cell whose kind is 6 picks up the piece there ([0x185B] = 1, sfx 0x65, a pop-up); releasing A on
  another cell tries the move. The exact move rule was not decoded.
- *(observed, ninth pass)* With the glove placed on the crystal tower (`MYAC_POKE="1855=64@300-305;1856=96@300-305"`,
  `-c 77`) a tap of A at frame 310 set [0x185B] to 1, SCORE went from 00000 to 00100 and the
  tower and the pyramid were drawn differently. Holding A and moving Right, Up or Down, then
  releasing, changed neither ENERGY nor the state [0x1601] within 500 frames, so a complete move
  was not seen. That the earlier runs saw no effect fits: A only acts on a kind-6 cell, and the
  pylons and links are not one.
- *(code, ninth pass)* **Cell energy** (`puzzleconnection_cell_energy` 0x04FCD6, by the kind of
  the cell): kinds 1 and 5 cost 1 energy, kind 2 gives 5 and kind 3 gives 10 (not above the
  maximum), kind 4 raises the maximum by 5, kind 6 refills the energy.

- *(Tenth pass, code.)* Cell kinds 7–14 send a link one way, one direction per kind, with odd rows
  staggered (0x04E596–0x04ECBB, `puzzleconnection_trace_right` … `puzzleconnection_trace_down_right`).
- *(Eleventh pass, code.)* **Stage clear.** When a moved piece lands on a kind-5 cell and every
  kind-5 cell is satisfied, the clear animation starts (state 7) (`puzzleconnection_check_clear`
  0x04EF34). That kind 5 marks the target cells is *inferred*.

## Controls

| Button | Action |
|--------|--------|
| D-pad | move the glove *(observed)* |
| A | on a piece (cell kind 6): pick it up; release A on another cell to try the move *(code, 0x04D778)*. On the crystal tower: score +100 and the board redrawn *(observed)*; on pylons, links and ground nothing *(observed)* |
| B | no visible effect *(observed)* |
| Back | the shared "paused" box *(observed)* |

## Screens and modes

STAGE 1 → play *(observed)*. Nothing further reached in play. In code a blocked move or no move
left shows a banner and **restarts the stage**, and so does running out of ENERGY; there is no
game over. A solved stage plays an animation and a clear banner, then the next stage; after the
last a final banner leads back to the menu *(code, bank 4, `puzzleconnection_check_fail`
0x04EFDE)*.

## Graphics

*(observed)* Top-down isometric view of a sandy clearing with dithered texture, a dark-green
forest border, small detailed tower sprites; orange and green pixel HUD text.

## Sound

*(observed with `MYAC_SPU_TRACE=1`, 2 400 frames)* 90–123 sample starts per 300 frames, 21
distinct waves; none while the pause box was up.

## Unused content

None found by the dead-code/table scan ([tools/find_unused.py](../../tools/find_unused.py), 2026-12-08).

## Notes for ports

- 2-frame wait *(code)*.

### Code map

*(code, bank 4)*

| Routine or RAM | Address | Role |
|---|---|---|
| `puzzleconnection_main` / `puzzleconnection_init` | 0x04D3D3 / 0x04D433 | per-frame handler / set-up on entry (music 0x17) |
| `puzzleconnection_load_level` | 0x04D4A5 | state 0: background, pointer, ENERGY 5/5, stage |
| `puzzleconnection_state_intro` | 0x04D687 | state 1: STAGE banner (0x04DD54) |
| `puzzleconnection_state_play` / `puzzleconnection_check_fail` | 0x04D693 / 0x04EFDE | state 2: pointer, stage, energy and moves |
| `puzzleconnection_state_clear_anim` / `_level_clear` | 0x04E2FE / 0x04D6F4 | states 7 and 3: next stage or state 4 |
| `puzzleconnection_state_stage_failed` | 0x04DCCB | state 5: blocked or no move left → stage restarts |
| `puzzleconnection_state_out_of_energy` | 0x04DD10 | state 6: energy 0 → stage restarts |
| `puzzleconnection_state_game_complete` | 0x04DC5E | state 4: final banner → menu |
| [0x1601] / [0x1600] / [0x1602] | RAM | state / frames in the state / stage |
| `puzzleconnection_glove_input` | 0x04D778 | glove, A pick-up and release-to-move |
| `puzzleconnection_cell_energy` | 0x04FCD6 | energy by cell kind (1, 5 cost 1; 2 +5; 3 +10; 4 max +5; 6 refill) |
| `puzzleconnection_cell_at_point` / `puzzleconnection_cell_to_screen` | 0x04E134 / 0x04E255 | glove point to cell / cell to screen (staggered rows) |
| [0x1862] / [0x1863] | RAM | ENERGY maximum / left (5) |
| [0x1855]/[0x1856] / [0x185B] | RAM | glove x/y / a piece is being moved |
| `puzzleconnection_trace_right` … `puzzleconnection_trace_down_right` | 0x04E596 … 0x04ECBB | link tracing by cell kind 7–14 |
| `puzzleconnection_check_clear` | 0x04EF34 | moved piece on a kind-5 cell and all kind-5 cells satisfied → state 7 (clear) |

## Open questions

- What a move does to the links between the crystal tower and the pyramid (the move rule in
  0x04D778 was not decoded). (Partly answered: A picks up a kind-6 piece and releasing A tries a
  move; the energy per cell kind *(code)*.) (Failing or running out of energy only
  restarts the stage *(code)*.)

# Transmover (TRANSMOVER)

Markers used below: *(observed)* = seen in `myac220emu` with the user's own dump; *(code)* = read
from the disassembly, with CPU addresses in the bank named; *(inferred)* = a conclusion not
checked directly.

## Overview

| | |
|---|---|
| Catalog number | 79 |
| Program ID | 0x42 |
| Flash bank | 4 |
| Menu path | Mini Game → PUZZLE, entry 13 of 36 ([docs/game-list.md](../../docs/game-list.md#mini-game--puzzle)) |
| Start it | `myac220emu ROM -c 79` |

A single-screen platform puzzle: a mouse fetches a key and then walks into a glowing capsule to
clear the stage *(observed: stage 1 cleared)*. Program 0x42 also runs [Swim](024-swim.md),
[Build Road](072-build-road.md), [Puzzle Connection](077-puzzle-connection.md),
[Balloon Boy](070-balloon-boy.md), [Crazy Fighter](071-crazy-fighter.md),
[Jumping Boy](075-jumping-boy.md), [Rescue Pets](078-rescue-pets.md),
[Motorboat](076-motorboat.md), Castle Smasher and Escape The Trap.

Code entry points *(code, bank 4)*:

- `main` case 79 at 0x08E32E calls **`transmover_main` (0x08BDEC)**, then the battery icon
  routine, sets 0x1FEE and calls `wait_frames` with argument 1 (call at 0x08E337).
- The twin case 179 at 0x08E33C reads the return catalog from [0x215B] and calls
  `exit_to_catalog`.

## Gameplay

*(observed)*

- "STAGE 01" banner; HUD **STAGE 01** at top left. A dark brick room framed by riveted grey steel
  blocks.
- Stage 1: the orange mouse starts at bottom left; a wooden ladder leads up to a brick ledge; a
  gold key lies at the ledge's left end; a pink glowing capsule stands on a small pedestal at
  bottom right.
- Holding Right walks; Up at the ladder climbs it; Left on the ledge reaches the key, which
  vanishes when touched, and the mouse drops off the end of the ledge to the floor. The capsule
  then shows a mouse silhouette (it is open *(inferred)*).
- Walking into the capsule: **STAGE CLEARED!**, fade, then **STAGE 02**: steps of loose brick
  blocks, a key on the floor at left, the capsule on the top ledge at right, a ladder in the
  middle.
- *(code, bank 4, ninth pass)* **The shot swaps places.** A shot that reaches a solid block
  makes the player and that block swap places: the player moves to the block's cell and the block
  slides to the player's old cell, 8 pixels a step (`transmover_swap_with_cell` 0x06C639,
  `transmover_start_moving_block` 0x074B46).
- *(code, ninth pass)* **Falling.** Cell kinds 0, 1, 8 and 9 can be passed through; while the
  cell below is 0, 8 or 9 the player falls, 2 pixels every other frame. Landing on kind 8 takes
  it ([0x1707] = 1, the cell cleared) (`transmover_player_fall` 0x06C263). That kind 8 is the key
  is *(inferred)* from the observed key pick-up; kind 9 is the exit.

## Controls

| Button | Action |
|--------|--------|
| Left / Right | walk *(observed)* |
| Up / Down | climb a ladder *(observed for Up)* |
| A + direction | fire a shot that way *(code, `transmover_aim` 0x06C365, `transmover_fire` 0x074683)*; A alone did nothing visible *(observed)* |
| B | restart the stage ("STAGE 01" banner again) *(observed)* |
| Back | the shared "paused" box *(observed)* |

## Screens and modes

STAGE nn → play → STAGE CLEARED! → next stage *(observed for 1 → 2)*. No failure state was seen,
and the code has none: the states are set-up, banner, play, stage clear and all clear. There are
**10 stages**; after the tenth an all-clear sign shows and the game returns to the menu
(`transmover_check_exit` 0x06C607) *(code, bank 4)*.

## Graphics

*(observed)* Brick wall with a soft spotlight, grey stud blocks as the frame, a cartoon mouse with
big ears and a long tail, a glossy pink capsule; light-blue and yellow pixel HUD text.

## Sound

*(observed with `MYAC_SPU_TRACE=1`, 2 400 frames)* 107–125 sample starts per 300 frames, 14
distinct waves; none while the pause box was up. Its three most-started waves are the same as
[Build Road](072-build-road.md)'s, so the two may share a tune *(inferred)*.

## Unused content

None found by the dead-code/table scan ([tools/find_unused.py](../../tools/find_unused.py), 2026-12-08).

## Notes for ports

- 1-frame wait *(code)*.

### Code map

*(code, bank 4)*

| Routine or RAM | Address | Role |
|---|---|---|
| `transmover_main` / `transmover_init` | 0x08BDEC / 0x08BE1A | per-frame handler / set-up on entry |
| `transmover_states` | 0x08BFD9 | state switch on [0x1600] |
| `transmover_setup` | 0x074EFA | state 0: stage map from flash, player, music 0x0A |
| `transmover_stage_banner` | 0x073C6B | state 1: STAGE nn |
| `transmover_player_input` | 0x08C029 | D-pad walk/climb; A + direction fires; B restarts |
| `transmover_step_up` / `_down` / `_left` / `_right` | 0x06BB8E / 0x06BC96 / 0x06BD9E / 0x06BEA6 | one cell per step |
| `transmover_aim` / `transmover_fire` | 0x06C365 / 0x074683 | shot direction, shot |
| `transmover_swap_with_cell` / `transmover_start_moving_block` | 0x06C639 / 0x074B46 | shot on a block: player and block swap / the block slides |
| `transmover_player_fall` | 0x06C263 | falls through kinds 0, 8, 9; landing on 8 takes it |
| `transmover_check_exit` | 0x06C607 | on the exit: stage clear, all clear after 10 |
| `transmover_state_stage_clear` / `_all_clear` | 0x073D0D / 0x073D7A | states 4 and 5 |
| [0x1609] | RAM | stage 1–10 |
| 0x160B | RAM | board, 18 columns (kind 9 = exit) |
| [0x1701] / [0x1702] | RAM | player column / row |
| [0x16FB] / [0x16FD] / [0x170A] | RAM | player action / facing / shot active |

## Open questions

- (Answered: a shot that reaches a block swaps the player and the block *(code)*; A + direction fires; 10 stages.)
- Repro of the stage 1 clear: `myac220emu ROM -c 79 -f 1100 -i C:0x100:450:470 -i C:0x20:470:640
  -i C:0x80:640:700 -i C:0x200:710:716 -i C:0x100:730:800 -i C:0x40:800:950 -i
  C:0x100:950:1050` (the stage-clear text appears at about frame 980).

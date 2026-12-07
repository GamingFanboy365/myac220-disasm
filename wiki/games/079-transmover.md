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

## Controls

| Button | Action |
|--------|--------|
| Left / Right | walk *(observed)* |
| Up / Down | climb a ladder *(observed for Up)* |
| A | no visible effect in the runs *(observed)* |
| B | restart the stage ("STAGE 01" banner again) *(observed)* |
| Back | the shared "paused" box *(observed)* |

## Screens and modes

STAGE nn → play → STAGE CLEARED! → next stage *(observed for 1 → 2)*. No failure state was seen.

## Graphics

*(observed)* Brick wall with a soft spotlight, grey stud blocks as the frame, a cartoon mouse with
big ears and a long tail, a glossy pink capsule; light-blue and yellow pixel HUD text.

## Sound

*(observed with `MYAC_SPU_TRACE=1`, 2 400 frames)* 107–125 sample starts per 300 frames, 14
distinct waves; none while the pause box was up. Its three most-started waves are the same as
[Build Road](072-build-road.md)'s, so the two may share a tune *(inferred)*.

## Unused content

None found; not searched.

## Notes for ports

- 1-frame wait *(code)*.

## Open questions

- What A does (push blocks? the "trans-mover" capsule may teleport); the number of stages.
- Repro of the stage 1 clear: `myac220emu ROM -c 79 -f 1100 -i C:0x100:450:470 -i C:0x20:470:640
  -i C:0x80:640:700 -i C:0x200:710:716 -i C:0x100:730:800 -i C:0x40:800:950 -i
  C:0x100:950:1050` (the stage-clear text appears at about frame 980).

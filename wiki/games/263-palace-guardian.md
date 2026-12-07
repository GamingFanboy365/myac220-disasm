# Palace Guardian (PALACE GUARDIAN)

Markers used below: *(observed)* = seen in `myac220emu` with the user's own dump; *(code)* = read
from the disassembly, with CPU addresses in the bank named; *(inferred)* = a conclusion not
checked directly.

## Overview

| | |
|---|---|
| Catalog number | 263 |
| Program ID | 0x22 |
| Flash bank | 2 |
| Menu path | Mini Game → RELAX, entry 16 of 25 ([docs/game-list.md](../../docs/game-list.md#mini-game--relax)) |
| Start it | `myac220emu ROM -c 263` |

A single-screen block-dropping puzzle: a block with a face is carried along the top of a room
and dropped on to a platform where two small grey creatures sit. The goal was not worked out.
Program 0x22 also runs Chess, Space Sword, Save the Fallen, Eat Bean, Nimble Stone, Bombman and
Tanks PK (no articles yet).

Code entry points *(code, bank 2)*: case 263 of the program's main switch, at 0x080401, calls
**`palaceguardian_main` (0x062BE0)**, then the frame wait with argument 2 (call at 0x08040A).

## Gameplay

*(observed)*

- "LEVEL 01". HUD: **LEVEL 01** at top left, **SCORE 00000** at top right.
- The room is framed by brown stone bricks, with a few loose bricks and arrow-marked bricks
  hanging from the ceiling, steps of mossy stone at both sides, and a grassy dirt platform in the
  middle. Two grey teardrop-shaped creatures with small horns (or fuses) sit on the platform.
- A square block with a face, in a white frame, waits at top left. Right moved it along the top;
  A dropped it, and it fell straight down and landed on the platform next to a creature.
- In the scripted run the "LEVEL 01" banner came up again five times (frames about 875, 1 375,
  1 750, 2 500 and 2 875), each time with the room reset: the level restarts after a failed
  attempt *(inferred)*. What counted as a failure was not determined. SCORE stayed 00000.
- With no input nothing moved for 3 000 frames: there is no timer.

## Controls

| Button | Action |
|--------|--------|
| Left / Right | move the block along the top *(observed: Right)* |
| A | drop the block *(observed)*; but the game's code never reads A (see Notes for ports), so this needs re-checking |
| B | restarts the level: the level-set-up flag [0x1605] is cleared, the score [0x160B] is restored from
  the level-start copy [0x160C], and the screen fades out *(code, bank 2)* |
| Up, Down | with Left and Right, a newly pressed direction sets the block's step direction while it is standing still ([0x161F] x / [0x1620] y) *(code, `palaceguardian_read_input` 0x062298)* |
| Back (port C bit 11) | pause box with resume / exit; exit returns to the main menu (frame 1 078) *(observed)* |

## Screens and modes

LEVEL 01 → play → LEVEL 01 again *(observed)*. No level clear was reached.

In code the phase [0x1608] is 0 during play and 100 + n for messages: 100 LEVEL banner, 101 level
clear (next level, fade-out), 102 final message after level 10 (exit), 104 another end message
(exit), 105 win animation (then 101, or 102 after level 10). There are **10 levels** *(code, bank 2,
`palaceguardian_phase_messages` 0x062A17, `palaceguardian_msg_blink` 0x0629A2)*.

## Graphics

*(observed)* A teal jungle-sky background with glowing lights and leaves, a frame of
terracotta bricks, small pixel-art creatures and blocks.

## Sound

*(observed with `MYAC_SPU_TRACE=1`)* About 125–140 sample starts per 500 frames through the whole
run, with or without input.

## Unused content

None found.

## Notes for ports

- Frame wait argument 2 *(code)*.
- The only key reads in the game's code (0x061700–0x062C00 and 0x070000–0x070B00) are the four
  directions in `palaceguardian_read_input` and B in `palaceguardian_level_setup`; A is not read
  *(code)*. Earlier play suggested A drops the block; the code shows the block stepping in the
  pressed direction instead, so the drop seen was probably a Down step *(inferred)*.

### Code map

*(code, bank 2)*

| Routine or RAM | Address | Role |
|---|---|---|
| `palaceguardian_main` | 0x062BE0 | per-frame handler |
| `palaceguardian_level_setup` | 0x070A25 | per level; B restarts the level; screen shake from 0x9F00 |
| `palaceguardian_level_load` | 0x0700BF | room for the level |
| `palaceguardian_read_input` | 0x062298 | D-pad step direction |
| `palaceguardian_phase_messages` | 0x062A17 | banners, win animation, end messages |
| [0x1601] | RAM | exit flag |
| [0x1604] / [0x1605] | RAM | level (10 in all) / level-set-up flag |
| [0x1608] | RAM | phase: 0 play, 100–105 messages |
| [0x160B] / [0x160C] | RAM | score / score at level start |
| [0x1613] | RAM | room map |
| [0x1614]/[0x1615] | RAM | shake offsets |
| [0x161D]–[0x1620] | RAM | player block position and step |

## Open questions

- The goal (crush, trap or protect the creatures?), the role of the arrow bricks, and what ends a
  try.

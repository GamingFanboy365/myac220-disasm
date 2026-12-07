# Pinball (PINBALL)

Markers used below: *(observed)* = seen in `myac220emu` with the user's own dump; *(code)* = read
from the disassembly, with CPU addresses in the bank named; *(inferred)* = a conclusion not
checked directly.

## Overview

| | |
|---|---|
| Catalog number | 438 |
| Program ID | 0x52 |
| Flash bank | 5 |
| Menu path | Mini Game → RELAX, entry 23 of 25 ([docs/game-list.md](../../docs/game-list.md#mini-game--relax)) |
| Start it | `myac220emu ROM -c 438` |

A one-screen pinball table set in a fenced garden, with dogs, balloons and other targets.
Program 0x52 also runs [Fish Killer](430-fish-killer.md), [Icecream](435-icecream.md),
[Polar Bear](439-polar-bear.md), [Color Stone Loops](442-color-stone-loops.md) and other Mini
Games.

Code entry points *(code, bank 5)*: case 438 of the program's main switch, at 0x08FD03, calls
**`pinball_main` (0x027E5E)**, then the frame wait with argument 2 (call at 0x08FD0C).

## Gameplay

*(observed)*

- HUD: a five-digit score at top left (shown as 00'000) and a heart with **05** at top right
  (balls left *(inferred)*).
- The table is a round lawn inside a wooden fence, seen from above at an angle. Two blue flippers
  sit at the bottom. Targets: a blue vase with a plant at the top centre, two hanging shovels
  (or spade-shaped kickers) at the top left and right, a blue and a pink balloon, a red star, and
  two or three Pomeranian dogs that walk about the lawn.
- A large white number ("1", then "3") was shown over the vase at the start; its meaning was not
  determined.
- The ball is a small purple marble. Hitting targets scored **+10** and **+20** (shown at the hit).
  A ball lost past the flippers costs one heart.
- With no input the balls drained one after another (05 → 00, score 220) and the game returned
  to the main menu (log: frame 1 850); with flipper presses it lasted until frame 2 364. No
  game-over text was caught at the dump interval used.

## Controls

| Button | Action |
|--------|--------|
| Left or A | left flipper (sound 0x4C) *(code, `pinball_read_flippers` 0x02780D; a raised flipper was observed during the scripted presses)* |
| Right or B | right flipper *(code)* |
| Up, Down | not read by the flipper routine *(code)*; a launch key was not found |
| Back (port C bit 11) | pause box with resume / exit; exit returns to the main menu (frame 1 078) *(observed)* |

## Screens and modes

Play → (balls gone) → main menu *(observed)*.

From the code *(bank 5)*: the state [0x1605] runs from 0x258 (600) upward: 0x258 stage set-up (the
stage [0x160B] starts at −1 and is raised to 0), 0x25E STAGE banner (STAGE and the number
[0x160B] + 1 blink for 45 frames, then an animation and sound 0x49), 0x259 play, 0x25D/0x25F/0x260
messages that lead to the next stage (0x258) or out to the menu (0x25B) (`pinball_main` 0x027E5E,
`pinball_stage_banner` 0x027D39, `pinball_msg_then_next` 0x027DF3). The large "1" seen over the
vase at the start is probably this STAGE number *(inferred)*. What clears a stage was not traced.

## Graphics

*(observed)* A bright garden: trees behind a dark wooden picket fence, a green lawn, cartoon dogs,
balloons, and pink outlined score digits.

## Sound

*(observed with `MYAC_SPU_TRACE=1`)* About 250–330 sample starts per 500 frames during play.

## Unused content

None found.

## Notes for ports

- Frame wait argument 2 *(code)*.

### Code map

*(code, bank 5)*

| Routine or RAM | Address | Role |
|---|---|---|
| `pinball_main` | 0x027E5E | per-frame handler; switch on [0x1605] − 0x258 |
| `pinball_init` | 0x026395 | state 0x258, stage −1, [0x160C] = 4, music 14 |
| `pinball_stage_setup` | 0x0267CE | stage + 1, table objects |
| `pinball_stage_banner` | 0x027D39 | STAGE n |
| `pinball_play` | 0x027D29 | flippers, ball (sub_05C2E1), drawing |
| `pinball_read_flippers` | 0x02780D | Left/A and Right/B |
| `pinball_msg_then_next` | 0x027DF3 | messages, next stage or exit |
| [0x1602] | RAM | fade request (0x3DE in, 0x3DF out) |
| [0x1605] | RAM | state (0x258–0x260) |
| [0x160B] | RAM | stage, 0-based |
| [0x160C] | RAM | set to 4 at start (meaning not traced) |
| [0x1610] | RAM | message frame |
| [0x1616]–[0x1619] | RAM | flipper states |

## Open questions

- The launch key (if any), target values, what clears a stage, and what the "3" over the vase
  means. The flipper keys are settled *(code)*.

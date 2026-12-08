# Basketball

Markers used below: *(observed)* = seen in `myac220emu` with the user's own dump; *(code)* = read
from the disassembly, with CPU addresses in the bank named; *(inferred)* = a conclusion not
checked directly.

## Overview

| | |
|---|---|
| Catalog number | 28 |
| Program ID | 0x03 |
| Flash bank | 0 (the menu bank) |
| Menu path | Main menu carousel, entry 7 of 19. No settings screen is shown |
| Settings slot | 128 exists and points at program 0x01, but it has no screen (see below) |
| Start the game directly | `myac220emu ROM -c 28` |

A first-person basketball shoot-out against the clock with a moving hoop.

Code entry points *(code, bank 0)*: dispatch slot 28 → 0x0A1801, which calls **0x09F732**
(per-frame routine) and then the frame wait 0x0A6E50 with argument **2** (logic every second
frame *(inferred from the argument; the same argument gives half-rate catalog reads in Baseball
and Table Tennis)*).

## Gameplay

*(observed)*

- "LEVEL 1", then "START!". A basketball sits at the bottom of the screen and the hoop slides left
  and right along the back wall.
- A throws the ball; the view follows it up to the hoop and back. A basket adds **100** to SCORE.
- The target is shown as **GOAL 800**. A countdown clock starts at **00:35**.
- At zero: "TIME UP!", then "GAME OVER!" (with 100 points scored), then the main menu returns with
  Basketball highlighted.
- Reaching the goal and the next level were not achieved by the scripted inputs.

Clock speed: the 35 on-screen seconds took about 4 300 emulated frames (START! at about frame
300, TIME UP! at about frame 4 600), i.e. one displayed second per about 120 frames
*(observed)*. See Open questions.

## Controls

| Button | Action |
|--------|--------|
| A | shoot *(observed; shots followed both short presses and 30-frame holds)* |
| Left / Right / Up | no clear effect in the tests made *(observed)* |

## Settings screen

None is shown. The table still has a settings twin, slot 128, which points at the menu program
like the other 14 settings slots ([docs/menu.md](../../docs/menu.md)). Its case at 0x0A1812
*(code, bank 0)*:

- If the previous screen number (RAM 0x2151) plus 100 equals 128, i.e. the player is coming back
  from Basketball, it writes 0 as the next screen (the main menu).
- Otherwise it calls 0x09E543 (which only calls 0x084A20) and switches straight to slot 28.

`myac220emu ROM -c 128` therefore starts Basketball at once *(observed)*. This is the same flow
as a settings screen (carousel → 1xx → game → 1xx → menu) with the screen left out. A finished
Basketball settings screen is still in the ROM, unused; see Unused content.

## Screens and modes

LEVEL 1 / START! → shooting → TIME UP! → GAME OVER! → main menu *(observed)*. Later levels not
reached.

## Graphics

*(observed)* A brick-walled indoor court with graffiti and a wooden floor, a blue backboard on a
pole, a large ball sprite at the bottom and a smaller one in flight, a hand sprite after a throw,
and a HUD with SCORE, an LED-style clock and GOAL. The HUD layout (SCORE / clock / GOAL) matches
Ice Hockey's in bank 3 *(observed)*.

*(observed, harvest)* A 1 700-frame harvest run (`-H`, `-c 28`, A pressed every 40 frames from frame
200, with short Left, Right and Up holds) recorded 74 distinct sprite images (2-bpp 4, 4-bpp 51,
6-bpp 19; most common sizes 16×32 (14), 64×64 (9), 16×16 (8)), 1 layer image and no meta-sprites.
The run starts the game directly, so it covers only the screens reached with that input.

## Sound

*(observed with `MYAC_SPU_TRACE=1` and `-a`)* Loud background music throughout (many repeating
samples from frame 32, for example waves 0x18795A, 0x1914B4, 0x19114E), with shot and basket
effects on top (0x13FD3B, 0x1407B5 after shots; 0x0DA0F5 and 0x0D6993 near the end).

## Unused content

- **A Basketball settings screen, left out** *(code, bank 0; shown in the emulator)*:
  `basketball_settings_main` (0x0A1946) is a complete settings page, "BASKETBALL SETTINGS"
  with "PLAYER SELECT" and 1 Player / 2 Players figures, in the style of the other sports'
  settings screens. No case of the menu's switch and no pointer leads to it, and its own
  first frame exits at once to "this number − 100", i.e. to the game; only with that exit
  patched out does the page appear *(observed)*. So a settings screen did exist and was
  switched off, and slot 128 is what remains of its place in the flow *(inferred)*. Command:
  [Games: unused content](../unused-content-games.md).
- **Slot 128** *(code)*: described above. It calls 0x09E543 once before the game; what
  0x084A20 does was not examined.

## Notes for ports

- Logic at 30 Hz (wait argument 2).
- No settings screen: Basketball starts the same way from slot 28 and slot 128. Earlier notes
  said there is no settings hand-over at all; the code shows the game does check for one: on its
  first frame, if RAM 0x0000/0x0001 hold the markers 0x03E7/0x0378 it copies word 0x0002 to
  [0x166D] (else 0), and `basketball_main` then sets [0x166B] to 4 or 0 from it *(code, bank 0,
  `basketball_read_handoff` 0x09F016)*. Since no screen writes such a block for Basketball, a block
  left in RAM by another game's settings screen could be picked up *(inferred; not tested)*. What
  [0x166B] controls was not traced.

### Code map

*(code, bank 0)*

| Routine or RAM | Address | Role |
|---|---|---|
| `basketball_main` | 0x09F732 | per-frame handler (screen 28) |
| `basketball_init` | 0x09F5DF | ppu_init, resource_init |
| `basketball_read_handoff` | 0x09F016 | optional hand-off block → [0x166D] |
| [0x166D] | RAM | hand-off word 2, or 0 |
| [0x166B] | RAM | 4 or 0, set from [0x166D] |

## Open questions

- **Clock speed.** One displayed second took about 120 emulated frames. If the hardware runs at
  60 frames per second, the 35-second clock would last about 70 s. Is the clock slow on hardware
  too, or is this an emulator timing issue (timers are not emulated yet; see
  [PROGRESS.md](../../PROGRESS.md))? Ice Hockey shows the same effect.
- What does the Left / Right input do, if anything? Does shot strength depend on how long A is held?
- What happens after GOAL 800 is reached?

# Follow Me (FOLLOW ME)

Markers used below: *(observed)* = seen in `myac220emu` with the user's own dump; *(code)* = read
from the disassembly, with CPU addresses in the bank named; *(inferred)* = a conclusion not
checked directly.

## Overview

| | |
|---|---|
| Catalog number | 95 |
| Program ID | 0x13 |
| Flash bank | 1 |
| Menu path | Mini Game → VENTURE, entry 7 of 21 ([docs/game-list.md](../../docs/game-list.md#mini-game--venture)) |
| Start it | `myac220emu ROM -c 95` |

A follow-the-leader game on a tiled floor: a winged girl walks a route and the player's boy has
to retrace it. Program 0x13 also runs [Soda Pop](088-soda-pop.md), [On Fire](096-on-fire.md),
[Color Bead Loops](087-color-bead-loops.md), [Magnet Boy](099-magnet-boy.md) and other Mini
Games.

Code entry points *(code, bank 1)*: case 95 of the program's main switch, at 0x0C3D1F, calls
**`followme_main` (0x0895DA)**, then the frame wait with argument 2 (call at 0x0C3D28).

## Gameplay

*(observed)*

- The playfield is a grey stone-tiled room (about 14 × 13 tiles) with a stone border. The HUD at
  the right shows **LEVEL** (as a Roman numeral, "I"), **SCORE**, a boy's head with a lives count
  (3) and three red hearts.
- Each round starts with the red-haired girl with wings and a halo at the left of the room. A blue
  Roman numeral ("II", then "I") is shown on the floor first, apparently a countdown; then
  "START!" *(the countdown reading is inferred)*.
- The girl flies off across the floor in a series of straight moves, leaving fading after-images,
  and the blue-haired boy appears and walks behind her. The score went up by 10 at a time
  (10, 20, 30) while the boy moved.
- When the boy stepped where the girl had not been, a black hole opened under him, "FAILED"
  appeared, and the lives count dropped by one (3 → 2 → 1 → 0). The round then restarted with the
  score reset to 0.
- After the lives count reached 0 a further round still started (frame 2 750–2 875); a game-over
  screen was not seen in 3 000 frames.

## Controls

| Button | Action |
|--------|--------|
| D-pad | move the boy one tile at a time *(observed)* |
| A, B | no effect seen *(observed)* |
| Back (port C bit 11) | pause box with resume / exit; exit returns to the main menu (frame 1 078) *(observed)* |

## Screens and modes

Countdown → START! → follow → FAILED → retry *(observed)*. No level-clear screen was reached; what
the three hearts count (as opposed to the lives count) was not determined.

## Graphics

*(observed)* Small chibi-style character sprites on a large tiled floor; the right-hand panel is
dark stone with gold "LEVEL" and "SCORE" lettering and blue numerals.

## Sound

*(observed with `MYAC_SPU_TRACE=1`)* About 105–125 sample starts per 500 frames during play, 20
distinct waves. With no input after the start only 20 samples started, all in the first 500
frames.

## Unused content

None found.

## Notes for ports

- Frame wait argument 2 *(code)*.
- A wrong step resets the score of the round to 0 *(observed)*.

### Code map

*(code, bank 1)* `followme_main` (0x0895DA) is the per-frame handler; `followme_init` (0x089547)
runs on entry (music 0x1F); `followme_screen_transitions` (0x0894CE) handles screen states 0–3
(fade in → play; 2 fade out; 3 leave to the menu); `followme_read_keys` (0x087BDA) reads A, B and
the D-pad into 0x16FB only while [0x16EC] = 0 (`followme_input_allowed` 0x087BC7), so keys are
ignored during the demonstration and banners *(inferred)*. Route and heart routines have not been
named.

## Open questions

- How long are the routes, and does the level number change after a successful round?
- What do the hearts measure? What happens after the last life?

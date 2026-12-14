# Dogs (DOGS)

Markers used below: *(observed)* = seen in `myac220emu` with the user's own dump; *(code)* = read
from the disassembly, with CPU addresses in the bank named; *(inferred)* = a conclusion not
checked directly.

## Overview

| | |
|---|---|
| Catalog number | 47 |
| Program ID | 0x21 |
| Flash bank | 2 |
| Menu path | Mini Game → PUZZLE, entry 7 of 36 ([docs/game-list.md](../../docs/game-list.md#mini-game--puzzle)) |
| Start it | `myac220emu ROM -c 47` |

A rearranging puzzle on a beach: five dogs sit on round wooden platforms linked by sandy paths,
each platform has a coloured ring, and each dog wears a colour that does not match its platform.
The aim is probably to move every dog to the platform of its own colour, using the empty
platform *(inferred; no dog was moved in the runs)*. Program 0x21 also runs
[Parking Lot](046-parking-lot.md), [Rolling Box](054-rolling-box.md),
[Hare Fighter](033-hare-fighter.md), [Pool Party](243-pool-party.md),
[Pirate Landing](255-pirate-landing.md), [Homeward Journey](031-homeward-journey.md),
[Minibee](053-minibee.md), [Cartoon Match](055-cartoon-match.md) and other Mini Games.

Code entry points *(code, bank 2)*:

- `main` case 47 at 0x08020E calls **`dogs_main` (0x085DE2)**, then the battery icon routine,
  sets 0x1FEE and calls `wait_frames` with argument 2 (call at 0x080217).
- The twin case 147 at 0x08021C reads the return catalog from [0x215B] and calls
  `exit_to_catalog`.

## Gameplay

*(observed)*

- Six round wooden platforms stand at the corners of a hexagon; sandy paths join neighbouring
  platforms and cross the middle. Five platforms have a coloured ring (red at the top, brown at
  upper left, yellow at upper right, blue at lower left, green at lower right); the bottom one is
  plain and empty.
- The dogs appear a moment after the start (about frame 400). Each is a puppy with a coloured
  patch or collar, and none sits on its own colour (for example the blue-marked puppy is on the
  brown platform).
- HUD: **000000** at top left and **00/50** at top right *(observed)*. The code draws the 32-bit
  score [0x1607]/[0x1608] as the six digits and the move count [0x1606] as the two digits *(code,
  bank 2, `dogs_draw_score` 0x04F489, `dogs_draw_moves` 0x04F6CC)*.
- A white glove moves between the platforms with the D-pad (it reached the empty bottom
  platform with Down). Pressing A or B with the glove on a dog or on the empty platform moved
  nothing in five scripted runs, and the counter stayed 00/50.
- *(code, bank 2)* The glove is not tied to the platforms: it moves by pixels, 2 a frame at first
  and up to 6 once a direction has been held for about 40 frames (`dogs_move_glove` 0x0726AA).
- *(code)* A picks the dog within about 14 pixels of the glove. It is taken only if one of its
  platform's neighbours is free (sfx 0x1C); otherwise the press is refused (sfx 0x1D). The dog
  then moves to the free platform (`dogs_select_dog` 0x07280B). So only a dog next to the empty
  platform can move, which may be why the scripted presses moved nothing *(inferred)*.
- *(code)* The level is over when the two colour bytes of every dog's record match
  (`dogs_all_dogs_home` 0x0729D0), that is, when every dog is on the platform of its own colour
  *(inferred)*.

## Controls

| Button | Action |
|--------|--------|
| D-pad | move the glove between platforms *(observed)* |
| A | moves the dog under the glove to a free neighbouring platform *(code, `dogs_read_input` 0x072634, `dogs_select_dog` 0x07280B)*; no effect seen in the scripted runs *(observed)* |
| B | no effect seen *(observed)*; not read by the input routine *(code)* |
| Back | the shared "paused" box *(observed)* |

## Screens and modes

Play starts at once *(observed)*. No move, level end or later level was reached. In code the state
[0x1601] is 0 level set-up (level data read from flash), 1 messages (level banner for 90 frames,
start, level clear, game over), 2 play, 3 level done (the level bonus is counted into the score,
then the next level) *(code, `dogs_message_state` 0x04F75B, `dogs_level_done` 0x072A3C)*. Game over
returns to the menu.

## Graphics

*(observed)* A sunny beach with sea at the left and bottom corners, palm leaves, and pale sand
paths; wooden platforms with coloured rope rings; small cartoon puppies.

## Sound

*(observed with `MYAC_SPU_TRACE=1`, 2 400 frames)* 51–58 sample starts per 300 frames, 11
distinct waves; none while the pause box was up.

## Unused content

None found by the dead-code/table scan ([tools/find_unused.py](../../tools/find_unused.py), 2026-12-08).

## Notes for ports

- 2-frame wait *(code)*.

### Code map

*(code, bank 2)*

| Routine or RAM | Address | Role |
|---|---|---|
| `dogs_main` | 0x085DE2 | per-frame handler |
| `dogs_level_reset` / `dogs_level_read_data` | 0x0724AA / 0x07239E | state 0: cursor, moves, level data from flash |
| `dogs_message_state` | 0x04F75B | state 1: banners and results |
| `dogs_read_input` | 0x072634 | D-pad glove, A acts |
| `dogs_move_glove` | 0x0726AA | glove 2 → 6 pixels a frame when held |
| `dogs_select_dog` | 0x07280B | A: take a dog with a free neighbour, move it there |
| `dogs_all_dogs_home` | 0x0729D0 | 1 when every dog's colour bytes match |
| `dogs_update` | 0x04FA7C | state 2: dog moves, level-end check *(inferred)* |
| `dogs_level_done` | 0x072A3C | state 3: bonus, next level |
| [0x1601] | RAM | state 0–3 |
| [0x1605] | RAM | level, 0-based |
| [0x1606] | RAM | moves |
| [0x1607]/[0x1608] | RAM | score (32 bits) |
| [0x1609]/[0x160A] | RAM | glove x/y |
| [0x1611] | RAM | message selector |

## Open questions

- Whether "neighbour" means only path-linked platforms (the neighbour test in `dogs_select_dog`
  0x07280B was not followed to its table), and the number of levels. A dog move has not been
  seen in the emulator.

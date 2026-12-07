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
- HUD: **000000** at top left (score *(inferred)*) and **00/50** at top right (moves out of 50
  *(inferred)*).
- A white glove moves between the platforms with the D-pad (it reached the empty bottom
  platform with Down). Pressing A or B with the glove on a dog or on the empty platform moved
  nothing in five scripted runs, and the counter stayed 00/50.

## Controls

| Button | Action |
|--------|--------|
| D-pad | move the glove between platforms *(observed)* |
| A, B | no effect seen *(observed)*; the move input was not found |
| Back | the shared "paused" box *(observed)* |

## Screens and modes

Play starts at once *(observed)*. No move, level end or later level was reached.

## Graphics

*(observed)* A sunny beach with sea at the left and bottom corners, palm leaves, and pale sand
paths; wooden platforms with coloured rope rings; small cartoon puppies.

## Sound

*(observed with `MYAC_SPU_TRACE=1`, 2 400 frames)* 51–58 sample starts per 300 frames, 11
distinct waves; none while the pause box was up.

## Unused content

None found; not searched.

## Notes for ports

- 2-frame wait *(code)*.

## Open questions

- How a dog is moved (a press sequence not tried, perhaps A on a dog then A on the empty
  platform next to it along a path), and whether only path-linked moves are allowed.

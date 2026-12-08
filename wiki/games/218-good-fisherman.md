# Good Fisherman (GOOD FISHERMAN)

Markers used below: *(observed)* = seen in `myac220emu` with the user's own dump; *(code)* = read
from the disassembly, with CPU addresses in the bank named; *(inferred)* = a conclusion not
checked directly.

## Overview

| | |
|---|---|
| Catalog number | 218 |
| Program ID | 0x41 |
| Flash bank | 4 |
| Menu path | Mini Game → VENTURE, entry 9 of 21 ([docs/game-list.md](../../docs/game-list.md#mini-game--venture)) |
| Start it | `myac220emu ROM -c 218` |

A line-fishing game: a cartoon animal in a rowing boat lowers a hook into the sea, where fish swim
past. Program 0x41 also runs [Open Gold Box](221-open-gold-box.md),
[Gas Station](226-gas-station.md), [Cake Store](232-cake-store.md),
[Cake Party](215-cake-party.md), [Super Porter](225-super-porter.md), the hidden
[Gold Miner](217-gold-miner.md) and other Mini Games. It is a different game from the carousel's
[Fishing](254-fishing.md) (program 0x23).

Code entry points *(code, bank 4)*: case 218 of the program's main switch, at 0x08E386, calls
**`goodfisherman_main` (0x0713CC)**, then the frame wait with argument 2 (call at 0x08E38F).

## Gameplay

*(observed)*

- The top third is sky with clouds and a green island on the horizon; the boat floats on the
  waterline at left with a yellow, round-eared animal holding a rod. Below, green fish swim left
  and right at several depths past a clump of seaweed.
- HUD: a gold "$" sign with a four-digit money count (0000) at top left, a stopwatch at top right
  whose dial fills in yellow as time passes, and a stack of coloured fish with a count (**04**)
  at bottom left, probably the number of fish still to catch *(inferred)*.
- Holding Down lowers the hook on its line; it rose back up afterwards. No fish was hooked in the
  runs, so the money count stayed 0000 and the fish count 04.
- The stopwatch dial filled in about 1 400 frames and then started again from empty, with no
  message (in the scripted run). In the run with no input a "!" appeared in the stopwatch near
  frame 3 000. What the end of the time does was not determined.

## Controls

| Button | Action |
|--------|--------|
| Down | lower the hook *(observed)* |
| A | the hook came back up while A was held *(observed; may be "reel in" or just the line returning)* |
| Up, B, Left, Right | no clear effect seen *(observed)* |
| Back (port C bit 11) | pause box with resume / exit; exit returns to the main menu (frame 1 078) *(observed)* |

## Screens and modes

Only the fishing screen was seen. No level banner, catch, or game-over screen.

## Graphics

*(observed)* A painted seascape: cloudy blue sky, a distant island, a gradient sea with seaweed,
striped green fish. The "$" icon at top left is animated (it turns).

## Sound

*(observed with `MYAC_SPU_TRACE=1`)* Sample starts all through the 3 000-frame runs, with and
without input (about 145–190 per 500 frames, 25 distinct waves); no sound stop was seen here.

## Unused content

None found.

## Notes for ports

- Frame wait argument 2 *(code)*.

### Code map

*(code, bank 4; Gold Miner template)* `goodfisherman_main` (0x0713CC) is the per-frame handler;
`goodfisherman_init` (0x07016E) runs on entry (music 3); `goodfisherman_play_frame` (0x07135D) is
state 0 of [0x1602]; `goodfisherman_handle_fade_request` (0x070000) runs fades from [0x1601]. The
fishing and timer routines have not been named.

## Open questions

- How is a fish hooked and landed, what is each fish worth, and is 04 the target?
- What happens when the stopwatch runs out?

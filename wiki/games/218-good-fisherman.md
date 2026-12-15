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
- In the first runs, holding Down seemed to lower the hook on its line; it rose back up
  afterwards. No fish was hooked in those runs, so the money count stayed 0000 and the fish count
  04. The ninth pass shows the hook is on A, not Down (below).
- *(code, bank 4, ninth pass)* **The hook is on A.** Pressing A drops the hook 2 pixels a frame
  (sfx 0xD); when A is let go, or the hook reaches y 0xE1, it comes back up 2 pixels a frame to y
  0x26 (`goodfisherman_hook` 0x070974). **Left and Right move the boat** (sfx 0xC, between x −0x1E
  and 0x104) unless a fish is on the hook (`goodfisherman_move_boat` 0x07088A). A caught fish adds
  its value (from its level record) to the money (`goodfisherman_add_money` 0x070AB6).
- *(observed, ninth pass, `-c 218`)* With A held from frame 450 to 650, the hook y ([0x1633]) went
  from 0x26 down 2 pixels a frame; the hook state ([0x1637]) went 1 (going down) at 450, 3 (a
  fish on it) at 569 and back to 0 at 834; at 836 the fish count ([0x1766]) fell from 4 to 3 and
  the money ([0x1620]) went from 0 to 0x1E (30). With Down held from 450 to 650 the hook stayed
  at y 0x26. With Right held from 450 to 500 the boat x ([0x162C]) went from 0x5E to 0x79.
- *(code, ninth pass)* **Time and levels.** The clock beeps (sfx 1) at 30, 60 … 240 ticks left; at
  0 it plays sfx 3 and shows the time-up banner (`goodfisherman_clock` 0x070769). A level is clear
  when no fish are left, with sfx 2 and the level-clear banner, a different banner after level 8
  (`goodfisherman_fisher_anim` 0x0707C3); there are 8 levels ([0x1608] 1–8).
- *(code, eleventh pass)* **Banners** (`goodfisherman_banner_sprite` 0x071000): each unfolds over
  12 frames (one every 3 ticks) and then bobs up and down; after 0x28 ticks it acts on its number
  [0x160C]: 0x64 starts play, 0x65 goes to the next level (with a fade), and 0x67, time up, plays
  sfx 4 and is followed by banner 0x68. Banners 0x66 and 0x68 set [0x1602] = 1; where that leads
  was not followed.
- The stopwatch dial filled in about 1 400 frames and then started again from empty, with no
  message (in the scripted run). In the run with no input a "!" appeared in the stopwatch near
  frame 3 000. What the end of the time does was not determined.

## Controls

| Button | Action |
|--------|--------|
| A | hold to lower the hook; let go to bring it back up *(code, 0x070974; observed: a fish hooked and landed with A held 450–650)*. An earlier run saw the hook rise while A was held, probably a fish on it or the hook at its lowest point *(inferred)* |
| Left / Right | move the boat, not while a fish is on the hook *(code, 0x07088A; observed: boat x 0x5E → 0x79 with Right)* |
| Down | no effect: the hook stayed up with Down held *(observed, ninth pass)*; an earlier run had read Down as lowering the hook |
| Up, B | no clear effect seen *(observed)* |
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
state 0 of [0x1602]; `goodfisherman_handle_fade_request` (0x070000) runs fades from [0x1601].

| Routine or RAM | Address | Role |
|---|---|---|
| `goodfisherman_hook` | 0x070974 | A lowers the hook (to y 0xE1), released it comes up (to 0x26) |
| `goodfisherman_move_boat` | 0x07088A | Left/Right move the boat |
| `goodfisherman_clock` | 0x070769 | time countdown, beeps, time-up banner 0x67 |
| `goodfisherman_banner_sprite` | 0x071000 | banners unfold and bob; 0x64 play, 0x65 next level, 0x67 → 0x68 |
| `goodfisherman_fisher_anim` | 0x0707C3 | fisher's pose; level clear when no fish is left |
| `goodfisherman_add_money` / `goodfisherman_fish_state` | 0x070AB6 / 0x070B43 | fish value to money / swim, hooked, caught, gone |
| [0x1603] / [0x1608] / [0x1620] / [0x1766] | RAM | time left / level 1–8 / money / fish still to catch |
| [0x162C] / [0x1632]/[0x1633] / [0x1637] | RAM | boat x / hook x/y / hook state (0 up, 1 down, 2 up, 3 a fish on it) |

## Open questions

- What each fish is worth (one was 30), and where banner 0x68, which follows time up, leads.
  (Answered: hold A to
  lower the hook; a level ends when no fish are left, so 04 is the count still to catch *(code,
  observed)*.)

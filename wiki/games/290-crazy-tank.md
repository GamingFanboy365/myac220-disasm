# Crazy Tank (CRAZYTANK)

Markers used below: *(observed)* = seen in `myac220emu`; *(code)* = read from the code or RAM,
with addresses; *(inferred)* = a conclusion not checked directly.

## Overview

| | |
|---|---|
| Catalog number | 290 |
| Program ID | 0x32 |
| Flash bank | 3 |
| Menu path | none: hidden. No list or carousel entry uses slot 290 (see [the menu's unused content](../menu/unused-content.md#five-hidden-games)) |
| Start it | `myac220emu ROM -c 290` |

A top-down tank game where the player defends a base. It plays much like Namco's Battle City
(Famicom, 1985), which was checked with a web search. Nothing in the ROM names that game.
Program 0x32 also runs Ice Hockey, Curling, City Battle, Jumping Ball, Mad Ball, Glide Object,
Tower Defense and Submarine ([docs/game-list.md](../../docs/game-list.md)).

## Gameplay

*(observed)* The whole map fits on one screen. It is a city block with roads, ponds, wooden
crates, striped barriers, flower beds and TNT barrels. A pink base building sits at bottom centre,
and the player's tank starts beside it. Grey enemy tanks drive in from the top and fire. Shooting
an enemy scores 10 points.

- **Life** starts at 10 and drops by one each time the player's tank is hit (10 → 9 → 8 seen;
  about 3 near the end of another run).
- **The base:** when it is destroyed, a large explosion fills its place, "Game Over" is shown,
  and the game returns to the main menu. This happened in both long runs, with Life still above
  zero:
  - random input: base destroyed at about frame 3390, menu at frame 3584;
  - scripted run that mostly faced up and fired: menu at frame 4976 (`bank 3 -> 0` in the log).
- In the first run the player's tank was next to the base and facing it when it blew up. The
  player's own shell may have destroyed it *(inferred)*. Whether own fire can hurt the base was
  not confirmed.

A level was never cleared, and Life was never run down to zero. No crash, freeze or graphics fault
was seen in about 8600 frames of play.

## Controls

*(observed)*

| Button | Action |
|--------|--------|
| D-pad | turn and drive in four directions |
| A | fire |
| B | no visible effect |
| Back key (port C bit 11) | pause box with resume / exit; exit returns to the main menu |

## Screens and modes

*(observed)* One play screen, the pause box, and the "Game Over" ending. No title screen, level
intro or level-clear screen was seen.

## Graphics

*(observed)*

- Bright green tiled grass, grey roads with zebra crossings, blue ponds with stone rims, wooden
  crates, yellow-and-black striped blocks, flower beds, and barrels marked "TNT".
- The base is a pink, crystal-like building.
- HUD bar along the bottom: "Level", "Score" and "Life" in rainbow-gradient lettering. The numbers
  look like seven-segment LCD digits, with unlit segments drawn as dim "8"s. For example, Level
  reads as a dim 8 followed by a lit 1, and Score as dim 8s followed by a lit 20. This looks
  deliberate (an LCD style) and is not corruption *(inferred)*.

## Sound

Sound plays through the runs *(observed: the recorded audio is never silent)*, so there is probably
background music *(inferred)*. Not identified.

## Unused content

None found inside the game. B did nothing visible here *(observed)*. Whether the code reads it
was not checked.

## Notes for ports

- Losing the base ends the game no matter how much Life is left *(observed twice)*.
- The HUD digit style (dim "8" segments behind lit ones) is part of the graphics, so a port should
  draw it, not treat it as a glitch.

## Open questions

- What ends a level: a set number of enemy tanks destroyed?
- Can the player's own shells destroy the base?
- What do the TNT barrels do when shot?
- What happens when Life reaches 0?

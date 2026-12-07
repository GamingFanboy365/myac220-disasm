# Heroic Prince (HEROICPRINCE)

Markers used below: *(observed)* = seen in `myac220emu`; *(code)* = read from the code or RAM,
with addresses; *(inferred)* = a conclusion not checked directly.

## Overview

| | |
|---|---|
| Catalog number | 257 |
| Program ID | 0x53 |
| Flash bank | 5 |
| Menu path | none: hidden. No list or carousel entry uses slot 257 (see [the menu's unused content](../menu/unused-content.md#five-hidden-games)) |
| Start it | `myac220emu ROM -c 257` |

A side-on sword-fighting game on a walkable ground plane (a "belt-scroll" fighter), with a hero
named ALEX. The only listed game in program 0x53 is Gigi Cooking (443)
([docs/game-list.md](../../docs/game-list.md)). It is a different kind of game, so it cannot be used
for comparison. The menu's notes record that empty slots 258, 259 and 400–410, forced onto nearby
programs, also run this game ([unused content](../menu/unused-content.md)).

## Gameplay

*(observed)* The hero holds an intro pose for about 390 frames, then can move. Groups of green-clad
bandits with swords come in from the sides. When enemies appear the camera stops scrolling. Hitting
enemies raises the score (400 was reached). While the hero fights an enemy, that enemy's portrait
and health bar appear at bottom left.

About 9000 frames of random input were played. The hero did not die, no stage was cleared, and
there was no crash or freeze. How a stage ends and what the AT / DF stats do are still unknown.

**HP** *(code, bank 5)*: HP is [0x1609]; it starts at 3 and is capped at 9. Damage plays sound
effect 0x76. At HP 0 the game sets [0x1C87] = 4, stops the music and plays effect 0x7D; whether
that state is a game over or a lost life was not followed further. The other two HUD stats are
[0x1607] and [0x1608] (which is AT and which DF was not checked); the 32-bit score is at [0x160A].

**Likely minor game bug: the hero can walk off the screen edge.** The hero's world x (RAM 0x1692)
is clamped to 0–420. The camera (0x1614) stops at 100, so the right limit on screen is 320, the
screen's own edge. The limit does not allow for the sprite's width, so the hero can walk until most
of the body is off screen (sprite x values up to 372 were seen). Enemies are also cut off at the
edges. *(observed; the cause is inferred from the RAM values)*

## Controls

*(observed)*

| Button | Action |
|--------|--------|
| D-pad | walk in eight directions: left/right along the street, up/down into or out of the scene |
| A | sword slash |
| B | jump attack |
| Back key (port C bit 11) | pause box with resume / exit; exit returns to the main menu |

## Screens and modes

*(observed)* A single play screen with a HUD, and the pause box. No title screen, stage-clear
screen or game-over screen was reached.

## Graphics

*(observed)*

- Background: a village with thatched mud houses, a wooden barrel, and trees.
- The hero: a dark-clothed swordsman.
- Enemies: bandits in green with curved swords.
- HUD: top left, a portrait with "ALEX", a health bar, and "HP=3 AT=0 DF=0"; top right, a
  five-digit score; bottom left, an enemy portrait with a health bar when fighting.

## Sound

Sound plays through the run *(observed: the recorded audio is never silent)*, so there is probably
background music *(inferred)*. Not identified.

## Unused content

None found inside the game. The HP / AT / DF stats suggest items or levelling up, which were not
seen. They may simply not have been reached.

## Notes for ports

RAM found by watching play *(code)*:

- 0x1692: hero world x, clamped to 0–420.
- 0x1693: hero y on the ground plane, about 158–234.
- 0x1614 and 0x160F: camera. It locks at 100 when enemies appear.

A port that wants to fix the edge problem should clamp the hero so that the whole sprite stays on
screen (for example, subtract half the sprite width at each edge).

## Open questions

- How does a stage end, and how many stages are there?
- What changes AT and DF? Are there pick-ups?
- What does state 4 of [0x1C87] (reached at HP 0) lead to: a lost life or game over?

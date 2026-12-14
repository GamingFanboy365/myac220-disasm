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
there was no crash or freeze *(observed)*. How a stage ends and what AT and DF do were found later
in the code (Rules below).

**HP** *(code, bank 5)*: HP is [0x1609]; it starts at 3 and is capped at 9 (`heroicprince_add_hp`
0x032C93). A lost HP plays sound effect 0x76 and starts the hurt timer. At HP 0 the game sets
[0x1C87] = 4, stops the music and plays effect 0x7D. The other two HUD stats are **AT** [0x1607]
and **DF** [0x1608]: the attack damage routine multiplies by [0x1607] + 1 (0x033ACC) and the hit
routine reads [0x1608] for the damage cut (0x0339F0), which confirms the order the HUD shows them
in (earlier only inferred from the HUD). The 32-bit score is at [0x160A].

**Likely minor game bug: the hero can walk off the screen edge.** The hero's world x (RAM 0x1692)
is clamped to 0–420. The camera (0x1614) stops at 100, so the right limit on screen is 320, the
screen's own edge. The limit does not allow for the sprite's width, so the hero can walk until most
of the body is off screen (sprite x values up to 372 were seen). Enemies are also cut off at the
edges. *(observed)*. The code confirms the cause: `heroicprince_clamp_hero` (0x032C27) keeps x within
[0x163C]..[0x163D] + 320, the camera limits plus the screen width, with no allowance for the
sprite *(code)*.

### Rules

*(code, bank 5)*

- **Stages.** Three stages (0–2 in [0x1602]), each with its own pair of TEXT layer maps
  (`heroicprince_init_stage_layers` 0x0307F8) and spawn table (25, 47 and 66 entries;
  `heroicprince_init_stage_spawns` 0x030965). The camera stops at each step of a lock list until
  enough enemies are beaten (`heroicprince_advance_scroll_lock` 0x0308F8), which is why the camera
  stopped when enemies appeared.
- **Stage end.** Beating the stage boss (enemy kind 7 on stage 0, 8 on stage 1, 10 on stage 2;
  `heroicprince_is_stage_boss` 0x033B91) sets [0x1648]; the other enemies walk off to the left
  (`heroicprince_enemies_flee` 0x033ED9), the hero plays a victory animation with sfx 0x78
  (`heroicprince_check_stage_clear` 0x032B64), and message 2 follows (next stage) or, after stage
  2, message 3 and the return to the menu (`heroicprince_update_hero` 0x032CE6,
  `heroicprince_draw_message` 0x035B49). The texts of messages 2, 3 and 4 were not seen; "stage
  clear", "all clear" and "game over" are *inferred* from where they are used.
- **Health and HP.** The bar next to ALEX is the hero's health (actor words +6/+7, 1000 for the
  hero; enemies have 800–8000 by kind, `heroicprince_actor_init_health` 0x031772). At 0 health the
  hero is knocked down, and at the end of that animation one HP is lost (`heroicprince_hero_landing`
  0x0332AE, `heroicprince_update_hero`), so HP works as lives. At HP 0, message 4 and then the exit
  to the menu ([0x1601] = 3): this answers the old question about state 4: it is the game over.
- **Damage.** The hero's attacks do 50, 80, 100 or 500 by move, times AT + 1 (except the special
  move) (`heroicprince_hero_attack_damage` 0x033A56). A hit on the hero loses damage − DF × damage
  / 10, so each DF point cuts it by 10 %; guarding while facing the attacker blocks the hit
  (`heroicprince_hero_hit` 0x033955). Enemy attacks do 50–100 by kind; the stage-3 boss's thrown
  projectiles do 100 (`heroicprince_update_projectiles` 0x032355).
- **Special move.** Costs 125 health (sfx 0x76) and needs more than 125
  (`heroicprince_hero_command` 0x033473, `heroicprince_hero_can_special` 0x0333BD). Commands are
  decoded from the timing of A, B and the D-pad; presses within 20 frames count as combinations
  (`heroicprince_decode_command` 0x03260A). Which keys give guard and the special was not worked out.
- **Pick-ups** (touched on the ground, sfx 0x70; `heroicprince_hero_attacks` 0x032EDD): item 0x0B,
  0x0C, 0x0D, 0x0E give 300, 100, 200, 50 points; 0x0F and 0x10 give +500 and +150 health; 0x12 gives
  DF +1 (at most 3); 0x13 gives AT +1 (no cap). Breakable kind 0x11 (two hits) drops by rand(1000):
  under 100 an AT/DF item, under 300 health, over 599 points, else nothing
  (`heroicprince_update_items` 0x03131B). A beaten stage boss drops AT or DF, whichever is lower
  (`heroicprince_update_enemies` 0x034578). So AT and DF are raised by these items.
- **Score.** Enemy kinds 1–10 give 50, 80, 100, 150, 225, 250, 600, 700, 850, 1000
  (`heroicprince_score_enemy` 0x033F9B). The score is capped at 99999, and every new multiple of
  5000 gives +1 HP with sfx 0x7B (`heroicprince_add_score` 0x0321F5).
- **Limits.** 12 enemies, 10 items, 8 effects and 10 projectiles at a time.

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
screen or game-over screen was reached. *(code)* A "STAGE n" banner (sprite 0x19A frame 0) starts
each stage after a 45-frame walk-in; frames 1–3 of the same sprite are the messages 2, 4 and 3
(`heroicprince_draw_message` 0x035B49).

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

None found inside the game. The AT and DF items and the extra HP were not seen in the emulator;
the code above gives them out in normal play.

## Notes for ports

RAM found by watching play *(code)*:

- 0x1692: hero world x, clamped to 0–420.
- 0x1693: hero y on the ground plane, about 158–234.
- 0x1614 and 0x160F: camera. It locks at 100 when enemies appear.

A port that wants to fix the edge problem should clamp the hero so that the whole sprite stays on
screen (for example, subtract half the sprite width at each edge).

### Code map

*(code, bank 5)* A small object engine: `heroicprince_main` (0x035E1F) runs
`heroicprince_stage_init` (0x030E03) when [0x1600] is 0, then each frame the spawner, input, hero,
enemy, item, effect and projectile updates, the scroll and the drawing.

| Routine or RAM | Address | Role |
|---|---|---|
| `heroicprince_stage_init` | 0x030E03 | RAM clear, animation resource 0x1681, hero and stage spawns |
| `heroicprince_spawn_scheduled` | 0x030AA6 | spawns enemies and items from the stage's table |
| `heroicprince_decode_command` | 0x03260A | key timings → hero command |
| `heroicprince_hero_command` | 0x033473 | command → animation (combos, special, jump, guard, walks) |
| `heroicprince_update_hero` | 0x032CE6 | moves the hero; victory → message 2/3; down → HP − 1 |
| `heroicprince_clamp_hero` | 0x032C27 | the screen-edge clamp (see the bug above) |
| `heroicprince_hero_attacks` | 0x032EDD | the hero's hits on enemies and items, pick-ups |
| `heroicprince_hero_hit` | 0x033955 | damage to the hero, DF, guard |
| `heroicprince_hero_attack_damage` | 0x033A56 | damage × (AT + 1) |
| `heroicprince_update_enemies` | 0x034578 | enemy AI scripts, deaths, boss drop |
| `heroicprince_score_enemy` | 0x033F9B | points by enemy kind |
| `heroicprince_add_score` / `heroicprince_add_hp` | 0x0321F5 / 0x032C93 | score cap, extra HP / HP and game over |
| `heroicprince_check_stage_clear` | 0x032B64 | boss beaten → victory |
| `heroicprince_draw_message` | 0x035B49 | messages 1–4 |
| [0x1602] | RAM | stage 0–2 |
| [0x1607] / [0x1608] / [0x1609] | RAM | AT / DF / HP |
| [0x160A] | RAM | score (32 bits) |
| [0x1648] | RAM | stage boss beaten |
| [0x1C87] | RAM | message (1 STAGE, 2 next stage, 3 all clear, 4 game over) |
| 0x1689 / 0x1777 | RAM | hero / 12 enemy records (0x36 words) |

## Open questions

- Which key combinations give the guard and the special move.
- The stage-clear, all-clear and game-over messages have not been seen in the emulator.
- (Answered from the code: there are 3 stages, each ended by beating its boss; the AT and DF items
  come from breakable objects and bosses; HP 0 is the game over.)

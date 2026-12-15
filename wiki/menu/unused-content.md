# Main menu: unused content

Content in flash bank 0 (the 220-in-1 menu) that the code can never show. Each entry gives the
evidence so it can be checked against your own dump with `myac220dasm` and `myac220emu`.

## Five hidden games

The menu's catalog table (see [docs/menu.md](../../docs/menu.md#catalog--program-table)) has five
slots that point at a game program but that no menu list or carousel entry uses. Launched
directly, each one is a complete, playable game with its own title, graphics, HUD and sound.
Each matches a name string in the menu's text data that no list displays. The name strings run in
catalog order, so the match is by position as well as by content.

| Catalog | Program (bank) | What runs | Name string |
|---------|----------------|-----------|-------------|
| 34 | 0x03 (0) | FreeCell solitaire: eight card columns, four free cells, four home cells, a hand cursor | FREECELL |
| 60 | 0x12 (1) | A gem shooter: rows of coloured gems at the top, a character at the bottom aiming upward, a jungle and stone-pillar backdrop, "LEVEL 01" | DIAMONDFOREST |
| 217 | 0x41 (4) | A gold-miner claw game: a miner at the top swings a hook over gold and rocks, with a 60-second timer and a goal of 350 | GOLDMINER |
| 257 | 0x53 (5) | A side-on sword fighter: hero "ALEX" with HP, AT and DF stats against an enemy in a village | HEROICPRINCE |
| 290 | 0x32 (3) | A top-down tank game on a city map with water, crates and walls, with Level, Score and Life counters | CRAZYTANK |

Facts: the five slots and their programs come from the table. The games run in
`myac220emu ROM -c N`, which sets up the same hand-off the menu would. Each was then played for
7 000–17 000 frames, partly by scripted bots. Each has its own article:
[FreeCell](../games/034-freecell.md), [Diamond Forest](../games/060-diamond-forest.md),
[Gold Miner](../games/217-gold-miner.md), [Heroic Prince](../games/257-heroic-prince.md),
[Crazy Tank](../games/290-crazy-tank.md).

Are they broken? Mostly not. All five start, play, reach their own game-over screen and return to
the menu, with no crash. Two faults were seen *(observed in the emulator, not on a real unit)*:

- FreeCell can declare "GAME OVER" while a card could still go to a home cell. Seen twice, and
  confirmed in the code: the no-moves check (`freecell_no_moves_left`, bank 0 0x070ACB) never
  tests moves to the home cells.
- Heroic Prince lets the hero walk mostly off the screen edge: the position is clamped to 0–420
  with no allowance for the sprite width (RAM 0x1692).

Neither looks bad enough to explain the removal on its own.

Not known: why they are hidden. The menu has 220 list entries, matching the "220 in 1" on the
box, so the lists may simply have been cut to that number. Family Sport was sold in several
revisions with 41 to 220 games, so one shared game library with a per-product list is plausible
*(inferred)*. At least three of the five (Diamond Forest, FreeCell, Gold Miner) are listed by a fan
wiki among Family Sport games that the developer MOMA later re-made for other consoles, so they
were known Family Sport titles and not unfinished extras.
Sources (fan-run wikis, unverified; checked 2026-12-15):
[Family Sport series](https://bootleggames.fandom.com/wiki/Family_Sport_series),
[MOMA](https://bootleggames.fandom.com/wiki/MOMA).

## Name strings with no game slot

The menu's text data holds 28 more titles that appear in no list *and* have no slot in the
catalog table, so nothing in the menu can launch them:

- MIGUITAR, MIFIIT
- ALIENSHUNTER, ASSAULT, POP, FREEDOM, GEMPHALANX, HEADBLOCK, JETGIRL, LEAFLIFE, MICEWAYHOME,
  MOLEHUNTING, PIRATECENTURY, STARRESTAURANT, STONEAGE, DOUDOU, ZEROHUNT
- BOBRALLY, BOBGATHEREGGS, BOBBALLOONSHOOTING, BOBINJUNGLE, CLIMBINGBOB, BOBADVENTURE
- **Code Lyoko titles:** AELITASPACEWAR, ULRICHADVENTURES, YUMIMOVEBOX, FIGHTERODD,
  CODELYOKOMEMORY

By catalog order they would sit in slots that are empty in the table: MIGUITAR and MIFIIT at
62–63, the 15 titles ALIENSHUNTER…ZEROHUNT in 200–214 (exactly 15 empty slots), and the six
Bob and five Code Lyoko titles in 295–299 and 400–419. That position is inferred from the order of
the strings, not measured.

Is any code for these games still in the ROM? A program picks its game from the catalog number,
so a program might still hold one of these games even though the table no longer points at it.
`myac220emu -c N -g ID` forces such a launch. Every empty slot in the positions above was tried
on the neighbouring program:

| Slots | Forced program | Result |
|-------|----------------|--------|
| 62, 63 | 0x12 | relaunches inside bank 1, then runs Rally |
| 200–214 | 0x41 | relaunches inside bank 4, then runs Fencing |
| 258, 259 | 0x53 | runs the hidden sword game (slot 257) |
| 295–299 | 0x32 | runs Ice Hockey |
| 400–410 | 0x51 | relaunches inside bank 5, then runs the hidden sword game |

Within each group every slot gave the identical screen. So no program answers to these numbers
with a game of its own: an unknown number falls back to a default game. This does not prove that
no code for the 28 titles remains (it could sit unreferenced in flash), but nothing reachable
uses it.

Code Lyoko is a French animated series (2003–2007) whose main characters include Aelita,
Ulrich, Yumi and Odd, the names in four of the five titles. The titles are in this unit's menu
data but not in its table. One explanation is that games using a third-party property were
taken out of this release. That is a hypothesis, not something the ROM shows.

## Screens for a motion controller

Two screens in the menu bank are never called: a picture of a hand holding a motion remote by
its wrist strap ("Note: Hold the controller…", 0x0A3BDF) and a warning not to hit people while
swinging the remote (0x0A6A1F), which leads to a "FAMILY SPORT 220 in 1 / PRESS A BUTTON" title.
This unit has only buttons. Fan wikis describe Family Sport as Shenzhen Senca Technology's
game series, first sold around 2008 on Wii-style consoles with motion remotes, so these screens are
most likely left over from those builds *(inferred)*. Evidence, how to show them with `MYAC_PATCH`, and the finished but
switched-off Basketball settings screen are in
[unused-content-games.md](../unused-content-games.md#confirmed-finds).

## Hidden test mode

Holding **Up + Left** or **A + B** while the system starts opens a "TEST MODE" screen. Its items are
Memory Test, Button Test, Video Test, Sound Test and Exit, with "Date:2018-03-20 Version:1905". It is
catalog slot 2 in the table. How the menu checks the keys, and the exact pairs, are in
[docs/menu.md](../../docs/menu.md#test-mode-hidden). Found in the code and confirmed in the
emulator; not tried on a real unit. A quick web search found no earlier write-up of it.
Each item is described in [test-mode.md](test-mode.md).

The test mode's entry state (0x076811) also holds a **key code that is never asked for**: after
the start-up keys it would wait for Up, Down, Left, Right between frames 120 and 360 and go back
to the main menu otherwise. Its counter [0x161C] is set to 4 before the check "[0x161C] > 3", so
the check passes on the first frame *(code; observed: `MYAC_WATCH=161C` shows one write, 4, and
the test mode opens in the same frame)*. The same state sends A + Back straight to the Button
Test and both volume keys straight to the Memory Test *(code, observed)*. Details:
[test-mode.md](test-mode.md#screens-and-modes).

## White and green battery icons

The menu has three battery-shell sprites: white (sprite char 2), green (char 3) and red
(char 4). Each has a matching two-sprite record in the draw table at 0x1E6D7E, 0x1E6D86 and
0x1E6D8E. The draw routine `menu_draw_battery` (0x0A40DD) maps battery state 1, 2 and 3 to
these three records.

The battery state comes from one GPIO pin (port B bit 5). The sampler turns it into only two
values, 0xFD (OK) and 0xF7 (low). Those land in buckets 0 and 3, so the state is always 0 (no
icon) or 3 (blinking red icon). **States 1 and 2, the white and green icons, cannot be
reached.** The five-bucket threshold table (0xFC/0xFA/0xF8/0xF6) and the separate
icon colours suggest the code was written for hardware with a real battery ADC and reused
on this board.

How it works in detail: [docs/hardware.md § Battery indicator](../../docs/hardware.md#battery-indicator-menu).

| Char | Shown? |
|------|--------|
| 2, white shell | **never** |
| 3, green shell | **never** |
| 4, red shell | yes, blinking, when the battery is low |

## Developer number lists in every game bank

Each of the seven game banks (1–7) has a plain list screen of three-digit numbers, white text
on black. It appears when the bank starts on a warm boot with program ID 0. The numbers
are the catalog numbers of the games that bank holds, for example bank 2: 031, 032, 033, 036,
046… This looks like a developer selector for testing a bank on its own.

On a retail unit the menu always passes a program ID (see [docs/menu.md](../../docs/menu.md)),
and power-on selects bank 0. **The screen should therefore never be seen.** To view it in the
emulator, run `myac220emu ROM -b N -g 0` with N from 1 to 7.

Not yet checked: whether the list can be navigated to launch games. If so, it may give access to
catalog entries that no menu list reaches.

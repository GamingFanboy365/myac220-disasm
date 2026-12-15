# Menu: how games are listed and launched

How the bank-0 menu turns a highlighted list entry into a running game. Addresses are bank-0
CPU word addresses unless marked "flash" (a word offset into the 16 MiB bank image). Facts
marked *confirmed* were checked in `myac220emu` with the user's own dump.

## Terms

| Term | Meaning |
|------|---------|
| **catalog number** | Decimal game number, 000–599. The menu stores the selected game's number in RAM 0x214F/0x2150, and it is copied to 0x0412 at launch (*confirmed*). Examples: Shudu 13, Move Box 14, Color Stone 26, Gobang 35, Parking Lot 46, Dogs 47, Rolling Box 54. |
| **program ID** | A byte whose high nibble is the **flash bank (0–7)** and whose low nibble picks one of up to 15 programs inside that bank. Kept in RAM 0x215C. |
| **game program** | A self-contained executable in one bank with its own reset vector. One program usually holds many catalog games, for example program 0x21 in bank 2 holds Parking Lot, Dogs and Rolling Box. |

## Catalog → program table

Located at CPU 0x1ED1EE (flash 0x1CD1EE): 600 words, one per catalog number.
`program = table[catalog]`, and **0xFFFF means there is no game with that number**.
At launch the menu reads its entry with a one-word DMA. Launching Shudu reads 0x1ED1FB, i.e.
0x1ED1EE + 13 (*confirmed*).

Shape of the table, computed from the dump:

- **405 of 600** slots hold a program ID. Only **25 distinct program IDs** occur.
- The table is three pairs of hundreds (000–099 and 100–199, 200–299 and 300–399, 400–499 and
  500–599). Each pair is almost identical, so most games have two catalog numbers. Where the
  pairs differ, the copy in 1xx (or 3xx) maps to program 0x01. That happens at 10–12, 20–24,
  27–30 and 253–254, which are the sports games with a settings screen (below).

Program IDs, the banks they live in, and how many catalog slots point to each:

| Bank | Programs (slots) |
|------|------------------|
| 0 | 0x00 (8), 0x01 (35), 0x02 (12), 0x03 (17) |
| 1 | 0x11 (22), 0x12 (32), 0x13 (28) |
| 2 | 0x21 (28), 0x22 (16), 0x23 (20) |
| 3 | 0x31 (38), 0x32 (16), 0x33 (2) |
| 4 | 0x41 (36), 0x42 (21), 0x43 (4) |
| 5 | 0x51 (10), 0x52 (13), 0x53 (3) |
| 6 | 0x61 (2), 0x62 (11), 0x63 (6) |
| 7 | 0x71 (8), 0x72 (7), 0x73 (10) |

### What the slots hold

The full list of the 220 menu entries with their catalog numbers is in
[game-list.md](game-list.md). Against that list (*confirmed* by launching every slot with
`myac220emu -c N`):

| Slots | Holds |
|-------|-------|
| 0–9 | Menu screens, not games. Program 0x00 or 0x01. 0 = main menu, 1 = title screen, **2 = a hidden test mode** (below), 3 = Mini Game category screen, 4 = a category list, 5–9 = main menu again. |
| 220 list entries | The games of [game-list.md](game-list.md). |
| 34, 60, 217, 257, 290 | **Five complete games that no menu list shows**. See [the menu's unused content](../wiki/menu/unused-content.md#five-hidden-games). |
| 480 | A menu screen (program 0x01). The menu writes 480 while the Education menu is shown. |
| 1xx, 3xx, 5xx | A twin of slot N−100. 206 twins equal their partner. The other 14 (110–112, 120–124, 127–130, 353, 354) are the twins of carousel sports games that have a settings screen, and they point at program 0x01, the menu itself: **slot 100 + N is "the settings screen of game N"**. There is a 15th settings slot, 145 (Boxing): it equals its partner only because Boxing itself is program 0x01, and the bank-0 dispatcher tells them apart by catalog number (45 → 0x0A18DD, 145 → 0x0A18EE). The menu writes 100 + N to 0x214F while a settings screen is shown and N when the game starts. |

Every other slot is empty. In particular there are no slots for the 28 other menu name strings that
no list shows (the Code Lyoko and Bob titles among them); see
[game-list.md](game-list.md#name-strings-not-in-any-menu-list).

Main-carousel entries that leave program 0x01 (*confirmed* by launching them):

| Entry | Program ID |
|-------|------------|
| Basketball | 0x03 |
| City Battle | 0x32 |
| Crazy Moto | 0x61 |
| Racing | 0x43 |
| Mini Fighter | 0x33 |

## Launch sequence

1. `menu_launch(program)` (0x0A657C) compares the new program ID with the one in 0x215C and
   stores the new ID there.
2. `launch_program` (0x0A76EF) builds the port D bank bits in RAM 0x0600 as
   `((id & 0x10) << 11) | ((id & 0x60) >> 4)`. ID bit 4 goes to port D bit 15, and ID bits 5–6
   go to port D bits 1–2. In other words, **bank = id >> 4**. It also copies 0x215C to 0x0602.
3. Before that, the menu fills a **hand-off block** in RAM (0x07FE16 and 0x0A6621):

   | RAM | Value |
   |-----|-------|
   | 0x0400–0x0403 | signature `C`, `H`, `I`, `P` (0x43 0x48 0x49 0x50) |
   | 0x0410, 0x0411 | frame count and last synced frame (menu RAM 0x2044, 0x2045; seen: 0x0348 for both) |
   | 0x0412 | **catalog number** (menu RAM 0x214F), binary |
   | 0x0413 | previous screen (menu RAM 0x2151) |
   | 0x0416 | return screen (menu RAM 0x215B) |
   | 0x041B | system flags (menu RAM 0x215D) |
   | 0x041C | music volume (0x214A, getter 0x09E4A4), 0x3F by default |

   0x0414, 0x0415 and 0x0417–0x041A are not written. Details: [memory-map.md](memory-map.md).

   A game checks the signature first (bank 3: 0x0B6DF5 compares 0x0400 with 0x43). Without it
   the game uses catalog 0 and so relaunches the menu (*confirmed*).
4. It copies a 128-word stub from flash (CPU 0x0A76C2) to RAM 0x0500 and jumps to it. The stub:
   - clears 0x7840 down to bit 0 and 0x7841 down to its low byte (this clears the cold-boot flag; see below);
   - sets port D direction and attributes to output on bits 15, 3, 2 and 1, then writes the bank
     bits to port D data;
   - busy-waits 255 loops, then jumps through the new bank's reset vector (word 0xFFF7).
5. The new bank's start-up code reads **0x7841**. On a cold boot it reads 0x01FF. Otherwise the
   bank takes its program ID from RAM 0x0602 into 0x215C (0x0A6543 in bank 0, 0x0CABC3 in bank 1)
   and the catalog number from 0x0412. RAM is not cleared across the jump.
6. Inside the game, the catalog number picks the game. In bank 3 (traced, 0x0B5A0E–0x0B5A85)
   the program reads a program ID for it from flash with a one-word DMA, compares it with its
   own (0x0B6D89), and launches that program if it differs. With no valid hand-off this sends
   it back to the menu (*confirmed*). A cold boot (0x7841 = 0x01FF) in a game bank also
   launches the menu (*confirmed*).
7. When a game exits, it calls the same kind of routine with the menu's program ID. Bank 1's copy
   is at 0x0CABFC.

Registers survive the jump too. Games rely on at least one: bit 6 of P_PPU_Enable (0x707F),
which the menu sets and which games test before they program the sprite segment (see
[ppu.md](ppu.md)).

The emulator's `-c N` option sets all of this up directly: it looks up catalog N in the table,
selects the bank, writes 0x0602, the hand-off block and 0x707F bits 5–6, and clears the
cold-boot flag. `-b BANK -g ID` sets only the bank and program ID; with `-c`, `-g` forces a
program for an empty slot.

`tools/extract_games.py` does the same inside the flash image instead: it cuts the game's
16 MiB bank out of your dump and rewrites that bank's `boot_read_program_id` (step 5; 57 words,
the same code in every bank apart from the address of the program-ID variable, which the tool
checks before patching). The new routine (54 words):

- On a cold boot, or when the hand-off in RAM is not this game's (a catalog other than N or
  its settings slot 100 + N, or a program other than theirs), it writes the hand-off the menu
  would. It calls the bank's own `handoff_signature(1)` for "CHIP", then writes 0x0412 = the
  start catalog, 0x041C = 0x3F and 0x0602 = the start program.
- It then copies 0x0602 into the program-ID variable, clears 0x7841's high byte and sets bits
  5–6 of 0x707F, as `-c` does.

Because a hand-off the game wrote itself is kept, a settings screen still reboots into its game
(step 3). A game that quits to the menu leaves program 0, so the image restarts the game. In
the emulator every bank gives the same frames and sound as `-c` on the full ROM (*observed*,
one game per bank; see PROGRESS.md). The settings screens of the 7 games whose code is outside
bank 0 belong to the menu bank, so their images start at the game.

## Test mode (hidden)

Screen 2 is a factory test mode titled "TEST MODE" with five items: Memory Test, Button Test,
Video Test, Sound Test and Exit, and the line "Date:2018-03-20 Version:1905".

The menu's start-up code enters it (0x0A14F9–0x0A1563) when the title screen is starting and one of
these pairs of key codes is held. The key states are in the array at RAM 0x201D, read by
`sub_0A4499(code)`:

| Key codes | Buttons (*confirmed* by holding them from power-on in the emulator) |
|-----------|---------|
| 0 and 2 | Up + Left |
| 4 and 5 | A + B |
| 4 and 0x0C | A + the Back key (port C bit 11) |
| 0x1C and 0x1D | the two volume keys (port C bits 1 and 0) |

On a real unit this should mean: hold Up + Left, A + B, or both volume keys while switching on. That is inferred
from the code and the emulator, not tried on hardware. The Memory Test item runs a RAM test and
checks a 16-bit checksum for each of the eight flash banks, printing PASS per bank; a good dump
passes all eight.

## Developer number list (unused)

When a game bank starts on a warm boot with program ID 0 in 0x0602, it shows a plain screen of
three-digit numbers instead of a game. (A cold boot in a game bank goes back to the menu
instead.) The numbers are the catalog numbers of the games in that bank, and
they match the table above: for example, bank 2 lists 046, 047 and 054.

On the retail unit power-on always selects bank 0, so these screens should be unreachable.
They look like a developer test selector. See [the menu's unused content](../wiki/menu/unused-content.md).

## Open questions

- What the 205 identical 1xx/3xx/5xx twins other than 145 are for. The 14 that differ, plus 145, are settings screens.
  In the game banks (read from the code) a twin case runs no game: most set the next catalog from
  [0x215B] ([0x2161] in bank 3) and call `exit_to_catalog`; five (125, 141, 142, 352, 356) first check
  the previous catalog and, coming from game N, exit onward, otherwise stop the music and go to N.
  So the twins look like "after game N" / "go to game N" routing entries.
- 0x7840 is the memory pin-enable register (P_Mem_Ctrl on the sibling GPL162002A): keeping only
  bit 0 turns the chip-select 1–4 pins into GPIO, and 0x7841 bit 8 frees port D bit 15. This is
  read from sibling documents, not checked on this chip; see
  [hardware.md](hardware.md#memory-controller-0x78200x7841).

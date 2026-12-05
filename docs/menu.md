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
  27–30 and 253–254. What the second numbering is for is **unknown**; see the open questions below.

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
3. It copies a 128-word stub from flash (CPU 0x0A76C2) to RAM 0x0500 and jumps to it. The stub:
   - clears 0x7840 down to bit 0 and 0x7841 down to its low byte (this clears the cold-boot flag; see below);
   - sets port D direction and attributes to output on bits 15, 3, 2 and 1, then writes the bank
     bits to port D data;
   - busy-waits 255 loops, then jumps through the new bank's reset vector (word 0xFFF7).
4. The new bank's start-up code reads **0x7841**. On a cold boot it reads 0x01FF. Otherwise the
   bank takes its program ID from RAM 0x0602 into 0x215C (0x0A6543 in bank 0, 0x0CABC3 in bank 1)
   and the catalog number from 0x0412. RAM is not cleared across the jump.
5. When a game exits, it calls the same kind of routine with the menu's program ID. Bank 1's copy
   is at 0x0CABFC.

The emulator's `-b BANK -g ID` options set up the state in steps 3–4 directly.

## Developer number list (unused)

When a game bank starts **without** a launch request, it shows a plain screen of three-digit
numbers instead of a game. "Without a launch request" means the 0x7841 cold-boot value, or
program ID 0 in 0x0602. The numbers are the catalog numbers of the games in that bank, and
they match the table above: for example, bank 2 lists 046, 047 and 054.

On the retail unit power-on always selects bank 0, so these screens should be unreachable.
They look like a developer test selector. See [the menu's unused content](../wiki/menu/unused-content.md).

## Open questions

- What the duplicate 1xx/3xx/5xx numbering is for. Candidates are a second product
  configuration, a two-player variant or a language variant. It needs the code that picks
  between the two numbers.
- Which catalog numbers no menu list can reach, especially any holding the five Code
  Lyoko-named games whose name strings are in the menu's text data. This needs the full
  menu list with catalog numbers (in progress).
- 0x7840's role. The stub keeps only its bit 0.

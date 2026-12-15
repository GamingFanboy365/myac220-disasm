# Graphics and sound resources (static asset formats)

This page describes how the ROM stores its graphics and sound, as read by
`tools/dump_assets.py`. That tool is a BYOR static dumper: it reads your own
flash dump, writes PNG, WAV, CSV and JSON files outside the repository, and runs
no game code.

Markers:

- **(code)**: read from the ROM's own routines. The address is given, in bank 0
  unless stated. Every bank carries the same library code at the same addresses.
- **(observed)**: seen in the data of all eight banks, or in an emulator run.
- **(inferred)**: a reading that fits the code and the data but is not proven.

Addresses are 22-bit CPU word addresses (docs/memory-map.md):

- An address A ≥ 0x20000 is flash word A − 0x20000 of the current bank.
- An address 0x8000–0x1FFFF is flash word A.
- The PPU, SPU and DMA use the same mapping up to 0x81FFFF, `soc_ppu_read` in src/soc.c.
  This is ASSUMPTION in docs/ppu.md and docs/spu.md §2.6. The data here supports it: every resource
  decodes through it.
- All multi-word values are 32-bit, low word first.

Usage:

```
tools/dump_assets.py --rom ROM --out DIR [--bank N ...] [--game CATALOG]
                     [--all-palettes] [--no-sprites] [--quiet]
```

- With no option, all eight banks are dumped. That takes about 1.5 minutes and
  writes about 150,000 files (about 670 MB).
- The output layout is described at the top of the tool.
- The tool refuses an output directory inside the repository.

---

## 1. Graphics resource

A graphics resource is one block holding everything a screen needs: tilemaps,
characters, meta-sprite frames and palettes. `ppu_init` (0x0A5154, (code))
takes its far address and copies its pointers to RAM:

- the base goes to 0x1FF1–0x1FF2;
- each table pointer becomes base + header offset, stored in 0x1FF3–0x1FFE
  (docs/memory-map.md).

### 1.1 Header: 12 words (code: 0x0A5154)

| Word | Offset to (relative to the header) | RAM copy | Used by |
|---|---|---|---|
| 0–1 | tilemap table | 0x1FF3 | `tilemap_open_resource` 0x06E6CB |
| 2–3 | meta-sprite frame table | 0x1FF5 | `metasprite_load` 0x089FB5, 0x0895A5 |
| 4–5 | sprite records | 0x1FF7 | same |
| 6–7 | sprite character segment | 0x1FF9 | written to 0x7022 / 0x702D |
| 8–9 | palette-set table | 0x1FFB | `load_palette_set` 0x0950A6, `palette_load` 0x094FAD |
| 10–11 | colour data | 0x1FFD | same |

Table order:

- (observed) In all 238 resources the tables are laid out as tilemap
  characters and maps first, then: tilemap table < sprite characters < frame
  table < records < colours < palette sets.
- The tool's header test (`GfxResource.check`) relies on this order. It also
  checks that the first palette set is valid.
- (observed) 15 resources have no tilemaps: their tilemap offset is 0 and their
  sprite characters start right after the header (offset 0x40). They are
  Ice Hockey's (0x4A5000, bank 3), Water Rescue's (0x5FD380, bank 3), Wonderful
  Pompon's (0x6C9C00, bank 2), four bank-1 games' (Polar Slot Machine 0x57CD00,
  Brain Challenge 0x58DA80, Crossing 0x5B9740, Archery 0x605EC0), the unused
  swing-warning screen's (0x3B3380, bank 0) and the developer number list's
  font in banks 1–7. The tool accepts a zero tilemap offset only at an address
  the code loads as a constant, where `ppu_init` is called with it; the blind
  scan of aligned headers still requires all six offsets.

### 1.2 Tilemap table: 7-word entries (code: `tilemap_open_resource` 0x06E6CB)

| Word | Field |
|---|---|
| 0–1 | character data, offset from the header (becomes the TEXT segment) |
| 2–3 | map data, offset from the header |
| 4 | width in pixels |
| 5 | height in pixels |
| 6 | TEXT attribute word: 1:0 colour depth (2/4/6/8 bpp), 3:2 flip, 5:4 tile width, 7:6 tile height, 11:8 palette bank, 13:12 depth (docs/ppu.md §1.2) |

- **(code)** `text_layer_init` (0x06D8C8) sets the layer control to 0x0A
  (enable | REGM), so the entry's attribute word applies to the whole layer.
  The map holds plain character numbers, one word per cell, row by row.
  It has width / tile width columns.
- **(observed)** The table ends at the first all-zero entry or at the
  sprite-character offset.
- **(observed)** PPU_ENABLE bit 1 (CH0_BLK) is never set by `ppu_apply_enable_flags`
  (0x0A50B2…). Character 0 is therefore drawn like any other.

### 1.3 Characters (docs/ppu.md §3)

- Character n of a segment is at segment + n · (w · h · bpp / 16) words (docs/ppu.md §3.3).
- Pixels are packed MSB-first within each byte of the little-endian word stream
  (pixel order 0, docs/ppu.md §3.2).
- The tool keeps the PPU's pixel values. The PNGs are 8-bit indexed with palette
  index = pixel + base:
  - base = bank · 16 for 2 and 4 bpp;
  - base = (bank & ~3) · 16 for 6 bpp;
  - base = 0 for 8 bpp.

### 1.4 Meta-sprites (code: `metasprite_load` 0x089FB5; `ppu_init` sets COORD_SEL = 1)

- **Frame table**: 2-word entries {first record, record count}. Frame k describes
  records first … first + count − 1.
- **Sprite record**: 4 words {character number, x, y, attr0}.
  - x and y are signed offsets from the frame origin, in top-left coordinates.
  - attr0 is the sprite attribute word: 1:0 depth, 3:2 flip, 5:4 width,
    7:6 height, 11:8 palette bank, 13:12 depth layer (docs/ppu.md §5.2).
  - The character address is segment + number · size, as for tiles.
  - Records with character 0 are skipped, as the PPU does.
- **Composition** follows the emulator's `meta_emit` (src/ppu.c):
  - depth 0 to 3;
  - within a depth, later records in front;
  - a pixel whose colour has bit 15 set is transparent.
- **(observed)** Many frame entries share a record block. The tool writes one image per
  distinct block, named `b<bank>_<record address>_n<count>.png` like the
  emulator's `-H metasprites/`. The CSV lists every frame index that uses it.

#### How games put a frame on screen, and how `-H` groups sprites

The shared library has two routes from a ROM record block to the RAM sprite
buffer ([0x1FEA], 0x400 words, which the vblank sprite DMA sends to sprite RAM;
docs/memory-map.md). Both copy one frame, a whole record block, to consecutive
slots and add the object's position to every record's x and y.

| Route | Routines (bank 0 addresses) | Copies |
|---|---|---|
| DMA | `draw_sprite_pair(set, frame, x, y, slot)` 0x0895A5; also `draw_sprite_pair_wrap` 0x089768 (banks 0, 1, 3, 4) and `draw_sprite_pair_flipped` (banks 3, 5, 7) | `dma_copy` from the ROM block straight into the buffer at `slot`, then adds x/y (the flipped variant also mirrors the offsets and toggles the flip bits) |
| RAM copy | `metasprite_load(set, frame, &hdr, buf)` 0x089FB5, then `sprite_put_clipped(&hdr, x, y, slot)` 0x089903 (banks 0–6) | `metasprite_load` DMAs the ROM block once into a RAM buffer of the game's own and sets hdr = {buf, count}; every frame `sprite_put_clipped` copies the records with the CPU (`memcpy16` 0x0A7981) into the buffer at `slot`, adding x/y and clamping x to −0x60…0x19F and y to −0x80…0x177 |

Addresses in the other banks: `metasprite_load` / `sprite_put_clipped` are at
0x0B4A6A / 0x0B43B8 (bank 1), 0x06B7AF / 0x06B0FD (2), 0x0A6CAD / 0x0A65FB (3),
0x07D072 / 0x07C9C0 (4), 0x081A72 / 0x0813C0 (5) and 0x025AC2 / 0x025410 (6);
bank 7 has only the DMA route. Call sites in all banks (from the disassembly):
`draw_sprite_pair` 9452, `draw_sprite_pair_wrap` 44, `draw_sprite_pair_flipped` 10,
`sprite_put_clipped` 367, `metasprite_load` 164.

**(observed)** In a survey of 69 games (1000 frames each, with key presses), every
sprite-RAM character word written by the CPU was a copy of a RAM word that a DMA
had brought from ROM. No game in the survey computed a sprite record itself: the
"CPU-built" sprite lists of this ROM are the RAM-copy route.

The emulator's `-H` (src/ppu.c) therefore groups sprites by the record block
they come from, whichever the route:

- **DMA route**: a DMA from ROM whose destination lies in the sprite buffers is a
  block (unchanged from the first version).
- **RAM-copy route**: every DMA from ROM of 4n words (n ≤ 64) into RAM outside the
  sprite buffers and below SP is remembered by its RAM address, until a later
  DMA overwrites it. At each vblank, sprite RAM is searched for n consecutive
  slots that hold that block's records in order: the same character numbers,
  the same ATTR0 bits 13:12 and 7:0 (palette, blend and bit 15 may differ:
  `sprite_set_palette_range` and `sprite_set_blend_range` change them in the
  buffer), and one common (dx, dy) for every record. A coordinate at one of
  `sprite_put_clipped`'s limits (x = −0x60 or 0x19F, y = −0x80 or 0x177) is left
  out of that test, since clamping lost the offset. These limits are the
  top-left mode's available region, (−96, −128) to (415, 375) (docs/ppu.md §5.3).
  The game's RAM copy must still hold the block's characters and attributes.
- A block that was on screen on 30 consecutive frames (each route counts its own
  frames) is composed from the ROM records, as in §1.4, once the palette banks
  it uses are stable. Both routes write it under the same name,
  `b<bank>_<record address>_n<count>.png`, and only once. For the RAM-copy route,
  index.csv adds `via=ram:<RAM address of the game's copy>`. Lines for the DMA
  route are as before.

Not grouped: an object shown for fewer than 30 consecutive frames, and records a
game edits in its RAM copy or in the buffer beyond position, palette and blend.

### 1.5 Palettes (code: `load_palette_set` 0x0950A6, `palette_load` 0x094FAD)

- A palette set is {count, then count pairs (destination, source)}.
  - destination is a palette index, a multiple of 16 below 256 (one 16-colour bank).
  - source is a word offset into the colour data.
- `load_palette_set(index)` DMAs 0x21 words from palette-set table + index, then
  copies each pair's 16 colours. The **index is a word offset** into the table,
  not a set number.
  - The tool names sets by that offset: `set1D_…png` is what `load_palette_set(0x1D)` loads.
- Colours are RGB555 with bit 15 = transparent (docs/ppu.md §4.1).
  - PNGs carry them as PLTE + tRNS, expanded as `c << 3 | c >> 2`, the same as `-H`.

Choosing a palette for an image ((inferred), the game decides at run time):

1. Try first the sets that game code passes as constants to `load_palette_set`,
   `load_palette_set2`, `load_palette_set3` or `palette_load`:
   - from routines that open this resource; then
   - from routines used only by games that use it.
2. Then try the rest of the table in order.
3. For each 16-colour bank the image needs, the first set that writes that bank is used.

The resource's entry in `manifest.json` lists the sets the code loads (`code_loaded_sets`).
`--all-palettes` writes one more image per other matching set.

### 1.6 Finding resources

- **(code)** Code builds far addresses as two 16-bit immediates, `R1 = imm16`
  (opcode 0x9309) for each half. The tool collects such constant pairs from
  every routine it can trace (`Code.const_pairs`) and keeps those that pass
  the header test.
- It also scans every 0x40-aligned address from 0x20000 upward.
  - (observed) The scan finds only one resource that no constant references:
    bank 0 0x3B4980.
  - The three resources at unaligned addresses are bank 0's menu resources at
    0x1A027D, 0x1D5AEF and 0x1DFFD8. All three are referenced by code.
- (observed) Every bank has a resource at 0x200000.
  - In bank 0 it is shared by several games' screens (Boxing, Golf, Darts, Find
    Fault and others). The manifest also lists a few routines whose constants only
    happen to form 0x200000, such as `tv_set_mode`, which writes TV-encoder
    registers and calls nothing.
  - In other banks it is often a game's own resource.

---

## 2. Sound library

`resource_init` (0x09E09B, (code)) takes a library's far address.

- (observed) Each bank has one library, except bank 3, which has two.
  The second one, at 0x368CC0, belongs to Mini Fighter (catalog 256).

### 2.1 Directory (code: 0x09E09B)

- The directory has three 8-word entries, one per type. Each entry is four
  32-bit values: {type, count, table offset, data offset}.
- Offsets are in **bytes** from the library start.

| Type | Table entries | Data |
|---|---|---|
| 0 | songs: {offset, size} in bytes from the music data | music sequences (§2.4) |
| 1 | sound effects: {offset, size} in bytes from the sfx data | sample headers + data (§2.2) |
| 2 | instrument bank: five {offset, size} pairs for tables A–E, bytes from the type-2 data | see below |

- (observed) The tables follow the directory without gaps. The table offsets are
  0x30, 0x30 + 8·n₀ and that + 8·n₁. The music data starts after the last table.
  The tool uses this as its signature.

Instrument bank tables:

| Table | Contents |
|---|---|
| A | u16 per program: index of its first sample. Programs = entries − 1; program p uses samples A[p] … A[p+1]−1. |
| B | one word per sample: root note << 8 \| highest key. |
| C | u32 per instrument sample: offset of its header, in **words** from table E. |
| D | u32 per drum note: offset of the drum sample header, in words from table E. |
| E | sample headers and data. |

`spu_music_note_on` (0x084837, (code)) picks a sample for a note:

- It scans the program's samples for the first one whose highest key ≥ the note.
- If none matches, the scan stops at A[p+1].
- Track 9 is the drum track. Its note number indexes table D.

### 2.2 Sample header: 20 words (code: `spu_load_sample_header` 0x08539F, copied to RAM 0x1F08)

| Words | Field |
|---|---|
| 0–3 | magic "SPF2ALP\0" (observed in all 2165 samples) |
| 8–9 | sample rate in Hz. The driver programs Phase = rate × 0x1DD / 256 (code) |
| 10–11 | size in bytes, header included (inferred) |
| 12–13 | loop start, words from the header |
| 14–15 | envelope, words from the header |
| 16 | low byte: flags (0x40 ADPCM, 0x80 ADPCM36, 0x10 16-bit); high byte: root note |
| 18 | high byte << 1 → RampDownOffset, low byte → RampDownClk (code) |

Flags seen (observed):

| Sample kind | Flags |
|---|---|
| Sound effects | 0x05 (8-bit PCM) ×936, 0x15 (16-bit PCM) ×416 |
| Instrument and drum samples | 0x44 / 0x45 (ADPCM) ×718, 0x14 / 0x15 (16-bit PCM) ×95 |

- No sample uses ADPCM36.
- The low nibble's meaning is not known.

### 2.3 How the driver plays a sample (code)

- **Sound effects** (`spu_sfx_setup_channel` 0x084438) and **drums**
  (`spu_start_drum` 0x084DE1):
  - wave address = header + 0x14;
  - for ADPCM, the word at +0x14 is the initial predictor and the wave starts at +0x15;
  - ToneMode 01 (auto-end);
  - ADPCM leaves the 16M bit clear.
- **Instrument notes** (`spu_start_note` 0x084B1A):
  - ToneMode 10 (auto-repeat);
  - loop address = header + words 12–13;
  - envelope = header + words 14–15;
  - at the first end code the hardware drops ADPCM and plays the loop as PCM,
    8- or 16-bit according to flag 0x10 (docs/spu.md §2.7).
- **Decoding** (docs/spu.md §2.7):
  - 8-bit PCM: low byte first, value (b − 0x80) << 8, end at byte 0xFF.
  - 16-bit PCM: value w − 0x8000, end at 0xFFFF.
  - ADPCM: IMA, low nibble first, step index 0 at the start, end at a 0xFFFF word checked at nibble 0.

The WAVs hold exactly those 16-bit values at the header's rate:

- Instrument WAVs contain the first pass followed by the loop region. A `smpl`
  chunk marks the loop.
- When an 8/16-bit PCM loop lies inside the first pass, nothing is repeated.
  The `smpl` chunk points into the first pass.

### 2.4 Music sequences (code: `spu_beat_handler` 0x08467A)

Each event starts with a word whose top nibble gives the event type:

| Type | Event | Extra words |
|---|---|---|
| 0 | note: track in bits 3:0; then note << 8 \| velocity; then duration | 2 |
| 1 | delay | 1 if bit 11 is set |
| 2 | pitch bend | 1 |
| 3 | controller | 1 |
| 4 | program change: track in bits 11:8, program in bits 6:0 | — |
| 5 | tempo | — |
| 6 | end of song | — |
| 7 / 8 | skipped block | 1, then (w & 0x7F) more |

The tool does not render songs. `songs.csv` lists, for each song:

- its address and event count;
- the first tempo;
- the programs per track;
- the instrument and drum samples it plays.

(observed) All 181 songs parse to their end event.

---

## 3. Linking assets to games

- **Game handlers.** Every routine that symbols/bankN.sym marks with
  `; catalog N` is a game handler. In bank 0, `; screen N` marks a menu
  screen. In game banks, "screen" numbers a game's sub-screens and is
  ignored.
- **Reach.** The tool follows direct CALLs from each handler (`Code.reach`).
  A game is tied to a resource or library when a routine it reaches loads the
  resource's address as a constant pair.
- **Sound IDs.** Sound-effect and song numbers come from the first argument of
  `sound_play_sfx` (0x09E5B6), `sound_play_sfx_ex` and `sound_play_music`
  (0x09E4C4). (code) The compiler pushes the first argument last: `R1 = imm`,
  then `[SP--] = R1` (0xD2C8), then the CALL. The 6-bit form `R1 = imm6`
  (0x9240 | imm) counts too.
- **Instrument samples** inherit the games of the songs that use them.
- **`--game N`** dumps only the bank in docs/game-list.csv that holds game N, and from
  it only the resources, sound effects and songs the game's code reaches. It
  also dumps the samples those songs use.

(observed) Coverage in this ROM:

- Every handler reaches its bank's sound library.
- Some games are linked only to their bank's 0x200000 resource. Their other
  resources are opened through computed pointers that the constant search cannot follow:
  - bank 0: 45;
  - bank 1: 41, 81, 82, 84, 86;
  - bank 2: 31, 244;
  - bank 3: 29, 256, 273;
  - bank 4: 215;
  - bank 5: 420;
  - bank 6: 252;
  - bank 7: 450.

---

## 4. What the tool finds (observed, full run)

In the table below:

- "Frames" counts distinct record blocks.
- "Sprite chars" counts distinct characters (address, size, depth, palette bank) used by the records.
- "Palette sets" counts swatches written.

| Bank | Resources | Maps | Tile sheets | Frames | Sprite chars | Palette sets | Libraries | SFX | Inst. samples | Drum samples | Songs |
|---|---|---|---|---|---|---|---|---|---|---|---|
| 0 | 28 | 97 | 44 | 9071 | 15193 | 341 | 1 | 227 | 58 | 34 | 14 |
| 1 | 42 | 111 | 54 | 8572 | 13874 | 530 | 1 | 145 | 96 | 43 | 37 |
| 2 | 34 | 104 | 45 | 8865 | 14613 | 332 | 1 | 108 | 77 | 29 | 32 |
| 3 | 30 | 92 | 37 | 6917 | 12514 | 340 | 2 | 185 | 79 | 34 | 27 |
| 4 | 33 | 99 | 48 | 8262 | 15663 | 317 | 1 | 154 | 74 | 29 | 25 |
| 5 | 26 | 102 | 29 | 6077 | 9670 | 229 | 1 | 126 | 70 | 35 | 19 |
| 6 | 19 | 49 | 21 | 2720 | 6026 | 364 | 1 | 232 | 45 | 15 | 7 |
| 7 | 26 | 79 | 54 | 3429 | 6227 | 427 | 1 | 175 | 82 | 13 | 20 |
| all | 238 | 733 | 332 | 53913 | 93780 | 2880 | 9 | 1352 | 581 | 232 | 181 |

Sound library addresses:

| Bank | Address |
|---|---|
| 0 | 0x0A7B1B |
| 1 | 0x0CC602 |
| 2 | 0x0868A0 |
| 3 | 0x0B78D9 and 0x368CC0 |
| 4 | 0x092E9C |
| 5 | 0x09640D |
| 6 | 0x03B4B4 |
| 7 | 0x03E5E9 |

Banks 6 and 7 place their library below 0x40000, so it can also be reached
through the alias 0x1xxxx. The tool reports each library once.

---

## 5. Validation (2026-12-08, scratch scripts, nothing kept)

**Graphics vs `myac220emu -H`.**

- Setup: ten harvest runs (menu; catalogs 10, 14, 20, 233, 250, 252, 256, 420, 450; all eight banks),
  1500 frames each.
- **Sprites.**
  - Every one of the 727 harvested sprite PNGs equals a fixed mapping from the
    pixel values the tool decodes at that address. The pixel decoding agrees everywhere.
  - 480 of them are also written by the static dump under the same file name.
  - 285 of those 480 are identical RGBA.
  - The other 195 have the same pixel values but a different palette:
    - another palette set was live; or
    - the harvest caught a fade (some 6-bpp sprites in catalog 450 were harvested all black).
  - For catalog 14 every one of its 22 sprites matched exactly once the tool preferred the
    sets the game code loads.
- **Meta-sprite frames.** 33 frames were harvested.
  - 30 are identical.
  - The other 3 have identical size, origin and opacity mask, and the same pixel values; only
    the palette differs.
- **Layers.** Of the 96 layers harvested, 94 are fully explained, tile by tile with colour-relabelled
  matching, by the static maps of the same character segment, placed at
  tile-aligned offsets with wrap-around.
  - Explained means every non-transparent cell. Mean coverage over all 96 layers was 98.7 %.
  - The two exceptions are built by game code:
    - Move Box (14) composes its playfield from a one-tile map.
    - Catalog 450 writes about 21 % of one layer itself.
  - 5 layers are pixel-identical to a static map.
- **Not in the static dump.** 247 harvested sprites lie inside a resource's
  sprite-character segment, but no sprite record uses them. Catalogs 20, 252 and 256
  draw them with CPU-built sprites. (The 2026-12-15 survey below saw catalogs 20 and
  256 put every sprite with the DMA route of §1.4, and 252 use both routes.)

**Meta-sprite routes (2026-12-15, scratch instrumentation, nothing kept).**

- **Setup.** Catalog runs of 1000 frames: A pressed four times, then the four directions in turn.
  The counts start at frame 300.
- **Who writes the sprites.** A build that tags every RAM word with where its value came
  from was run on 69 games.
  - 1,687,930 character words reached the sprite buffer by DMA from ROM.
  - 368,672 were written by the CPU, in 22 of the 69 games. Every one was written by
    `memcpy16` (bank 0 0x0A7981, bank 1 0x00F7F3, bank 3 0x00FFE1, bank 6 0x03B347). Every
    one copied a RAM word that a DMA had brought from ROM.
  - The caller of `memcpy16` was checked by breakpoint in catalogs 10, 15, 67 and 252.
    It was `sprite_put_clipped` each time (bank 0 0x089940, bank 1 0x0B43F5, bank 6 0x02544D).
- **Coverage of the grouping rule.** A second build was run on 95 games: every third
  catalog number plus 22 chosen ones. In each frame it counted the enabled sprites in
  sprite RAM, 3,036,243 in all:
  - 2,849,239 (93.8 %) came from a ROM-to-buffer DMA;
  - 186,979 (6.2 %) were in a RAM-copy match, in 17 games;
  - 25 were in neither, all in catalog 15, on single frames.
- **Output.** In those 95 runs, `-H` wrote 333 meta-sprites by the DMA route and 172 by
  the RAM-copy route.
- **DMA route unchanged.** With and without the RAM-copy route, the menu run gave
  identical `-H` output, index.csv included. On 15 games, every meta-sprite of the
  DMA route kept its name and pixels.
- **Looked at.** The RAM-copy groups of 13 games were checked by eye. All are whole
  objects, not fragments or screens:
  - Tennis (10): the net and its posts;
  - 100 Floor (15): platforms and their shadows;
  - Sea Fight (67): ships and islands;
  - Highway Racing (68): cars, a truck, the speedometer, fuel cans and lamp posts;
  - Jumping Mary (44): blocks;
  - Pair Match (43): card pictures;
  - Bumper Balls (66): balls and the side picture;
  - Motorboat (76): life rings;
  - Transmover (79): key, ladder and box;
  - Move Box (14), Color Stone (26): tiles;
  - GT Racing (42), Crazy Moto (252): HUD digits and labels.

**Sound vs `src/spu.c`.**

- **Decoding.** A scratch harness compiled `src/spu.c` and ran its own `fetch()`
  for every sample in the dump:
  - channel registers set as the driver sets them;
  - for instruments, a second pass from the loop address with ADPCM cleared, as the hardware does.
  - Result: all 1352 sfx, 581 instrument and 232 drum WAVs are **bit-identical** to what
    `fetch()` produces.
- **Addresses.** `MYAC_SPU_TRACE=1` runs were made for the menu and catalogs 14, 215, 234, 251,
  256, 269, 420, 451 and 460 (1800 frames each; banks 0–7).
  - They logged 4376 channel starts.
  - Every start's wave address is a sample in the static tables of the bank live
    at the time.
  - For instrument notes, the loop and envelope addresses also equal header +
    words 12–13 and 14–15.
- **`-a` output.** The emulator's `-a` WAV was recorded for the same runs. It is a
  48 kHz mix of up to 32 pitched, enveloped channels, so it cannot be compared
  sample by sample with single samples. The decoder check above replaces it.

---

## 6. Not covered

- **Sprites and layers built by game code.** Layers written cell by cell can only be
  seen with `-H`. The sprites that games write with the CPU are copies of
  frame-table records (`metasprite_load` + `sprite_put_clipped`, §1.4), so their frames
  are in the dump. The tool dumps any other character only when a record or a map
  uses it.
- **Run-time palette choice.** Palette fades, palette-RAM writes by code, and the set a
  game picks from a variable are not modelled. The chosen palette is a best guess (§1.5).
  The pixel values in the PNGs are exact.
- **ADPCM36.** Not decoded: no sample uses it and its format is unknown
  (docs/spu.md §2.7). The tool would list such a sample without a WAV.
- **Envelopes.** Envelope tables and ramp-down are listed by address only. They are not
  applied to the WAVs, which hold the raw samples.
- **Songs.** Sequences are parsed and indexed but not rendered to audio.
- **Other data.** Data not reached through these libraries is not extracted. This includes
  text strings, level data and the menu's own catalog tables (see docs/menu.md).

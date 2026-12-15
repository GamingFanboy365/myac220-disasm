# GPL16250-family PPU: implementation spec (clean-room, from vendor docs)

Sources:
- **[G]** = GeneralPlus *GPL32900A Programming Guide* V0.1 (Dec 2010), ch. 12–13. "p.N" = printed
  page N. In this PDF the printed page number equals the PDF page index, so `pdftoppm -f N -l N`
  renders printed page N.
- **[H]** = `GPL951_Body.h` (16-bit family register header).
- **INFERRED** = my deduction, not stated in either document. **UNKNOWN** = the documents do not say.

All bit numbers below are for the 16-bit register as the CPU sees it, unless marked "(32-bit only)".

---

## 0. Mapping the GPL32900A register map onto the 16-bit family

[G] gives ARM byte addresses `0x9302_0xxx`. For the **register block**, dividing the GPL32900A byte
offset by 4 gives the 16-bit word offset from `0x7000`. This holds for every register that both
documents name (checked against [H]):

| [G] name (byte offset)              | /4   | [H] name / 16-bit addr          |
|-------------------------------------|------|---------------------------------|
| TEXT3_X_POSITION … TEXT3_A_PTR (0x00–0x1C) | 0x00–0x07 | P_Tx3_X_Position … P_Tx3_A_PTR 0x7000–0x7007 |
| TEXT1_X_POS, Y_POS, ATTR, CTRL, N_PTR, A_PTR (0x40,44,48,4C,50,54) | 0x10–0x15 | P_Tx1_* 0x7010–0x7015 |
| TEXT2_* (0x58–0x6C)                 | 0x16–0x1B | P_Tx2_* 0x7016–0x701B |
| VCOMP_VALUE/OFFSET/STEP (0x70–0x78) | 0x1C–0x1E | P_VComp_* 0x701C–0x701E |
| TEXT1/2/SPRITE/TEXT3_SEGMENT (0x80,84,88,8C) | 0x20–0x23 | P_Segment_Tx1/Tx2/Sp/Tx3 0x7020–0x7023 |
| BLENDING (0xA8)                     | 0x2A | P_Blending 0x702A |
| FADE_CTRL (0xC0)                    | 0x30 | P_Fade_Control 0x7030 |
| PALETTE_CTRL (0xE8)                 | 0x3A | P_Palette_Control 0x703A |
| SPRITE_CTRL (0x108)                 | 0x42 | P_Sp_Control 0x7042 |
| PPU_IRQ_EN / IRQ_STATUS (0x188/0x18C) | 0x62/0x63 | P_PPU_IRQ_Control/Status 0x7062/0x7063 |
| SPRITE_DMA_SOURCE/TARGET/NUMBER (0x1C0–0x1C8) | 0x70–0x72 | P_SPDMA_* 0x7070–0x7072 |
| HB_CTRL / HB_GO (0x1CC/0x1D0)       | 0x73/0x74 | P_HB_Ctrl/P_HB_GO 0x7073/0x7074 |
| BLD_COLOR (0x1F4)                   | 0x7D | P_BLD_Color 0x707D |
| PPU_MISC (0x1F8)                    | 0x7E | **P_PPU_RAM_Bank 0x707E** (repurposed on 16-bit) |
| PPU_ENABLE (0x1FC)                  | 0x7F | P_PPU_Enable 0x707F |
| FREE_SIZE (0x36C)                   | 0xDB | P_PPU_Free_Height 0x70DB (+Free_Width 0x70DC) |
| RANDOM0/1 (0x380/0x384)             | 0xE0/0xE1 | P_RANDOM0/1 0x70E0/0x70E1 |

Consequences:
- Each 16-bit register = **bits 15:0** of the corresponding 32-bit register. Fields at bit 16+
  in [G] (e.g. TEXT attribute CMASK/PB/EFF/WINDOW/SIZE[2], sprite-control CDM/LS/FRAC/INTP,
  PPU_ENABLE TFT_SIZE/YUV_TYPE, BLD_COLOR TRAEN) are **not reachable** through these 16-bit
  registers. INFERRED: the 16-bit chip either lacks them or exposes them elsewhere; [H] has
  P_BLD_Color_En at 0x70D8 (probably the TRAEN enable), and the 32-bit segment and pointer
  registers have high halves at 0x702B–0x702E (segments) and 0x70B4–0x70B9 (N_PTR/A_PTR high).
- INFERRED register addresses not in [H], by the same /4 rule: IRQTMV 0x7036, IRQTMH 0x7037,
  LINE_COUNTER 0x7038, LIGHTPEN_CTRL 0x7039, LPHPOS 0x703E, LPVPOS 0x703F, Y25D_COMPRESS 0x7041,
  WINDOW0..3 X/Y 0x7048–0x704F (these clash with P_TFT_Base 0x7050 only from 0x7050 on), TEXT4
  regs 0x7008–0x700F.
- The **RAM areas do not follow /4**: in [H], palette is at 0x7300 and sprite RAM at 0x7400
  ([G] puts them at byte offsets 0x1000 and 0x2000). Line HV-offset RAM 0x7100 and HComp RAM 0x7200
  do match /4 ([G] 0x400 and 0x800).

---

## 1. TEXT layers

Three layers on the 16-bit part (TEXT1, TEXT2, TEXT3). [G] has four.
16-bit register sets: Tx1 0x7010–0x7015, Tx2 0x7016–0x701B, Tx3 0x7000–0x7007
(Tx3 also has X_Offset 0x7002 and Y_Offset 0x7003, the rotate-centre screen location; [G] §13.3.4.5).

### 1.1 TEXT control register (Tx1 0x7013, Tx2 0x7019, Tx3 0x7005) — [G] §13.3.4 p.214, §13.3.1 p.205
| bits  | name        | meaning |
|-------|-------------|---------|
| 0     | TXN_BMP     | 0 = character (tile) mode, 1 = bitmap (line) mode ([G] p.200, p.210) |
| 1     | TXN_REGM    | 0 = per-tile attribute comes from the attribute array in RAM; 1 = attribute comes from the attribute register ([G] p.200) |
| 2     | TXN_WALL    | wallpaper: 1 = every tile (or every bitmap line) uses entry 0 of the arrays ([G] p.210–211) |
| 3     | TXN_EN      | layer enable ([G] p.215) |
| 4     | TXN_MVE     | per-line horizontal movement enable (uses the 0x7100 line-offset RAM) ([G] §13.3.5 p.231) |
| 6:5   | TXN_MODE    | see table below |
| 7     | TXN_RGBM    | 0 = palette modes (2/4/6/8 bpp); 1 = high-colour modes ([G] p.200) |
| 8     | TXN_BLD     | blend enable (ignored when REGM=0: the BLD bit of the per-tile attribute is used instead) ([G] p.190) |
| 9     | TXN_BLDMODE | 0 = use the global 4-level P_Blending value; 1 = use TXN_BLDLVL (64-level) ([G] p.191) |
| 15:10 | TXN_BLDLVL  | 6-bit blend level (0–63) ([G] p.205 summary shows BLDLVL in bits 15:10) |
| 16    | INTP        | (32-bit only) bilinear filter |

TXN_MODE ([G] p.214–215). Meaning depends on PPU_ENABLE.HVCMP_DIS (bit 12):
- HVCMP_DIS = 0 (default): TEXT1: 00 2D, 01 HCMP, 10 VCMP, 11 HCMP+VCMP. TEXT2: 00 2D, 10 VCMP.
  TEXT3: 01 rotate, 10 virtual-3D. (TEXT4: 01 rotate.) So with the default setting, **bit 5 = horizontal
  compression enable (TEXT1 only) and bit 6 = vertical compression enable (TEXT1/TEXT2)**.
- HVCMP_DIS = 1: every TEXT: 00 2D, 01 rotate; TEXT3: 10 virtual-3D.
- The TEXT1 HCMP mode is disabled automatically while TEXT3 virtual 3D is on ([G] p.215).

### 1.2 TEXT attribute register (Tx1 0x7012, Tx2 0x7018, Tx3 0x7004) — [G] p.174, p.205
| bits  | name        | meaning |
|-------|-------------|---------|
| 1:0   | TXN_COLOR   | colour depth: 0 = 2 bpp, 1 = 4 bpp, 2 = 6 bpp, 3 = 8 bpp (when RGBM=0); see §3.1 for RGBM=1 |
| 3:2   | TXN_FLIP    | 0 none, 1 H-flip, 2 V-flip, 3 H+V ([G] p.189). Used only when REGM=1 |
| 5:4   | TXN_HS      | tile width: 8 << HS → 8/16/32/64 px ([G] p.188) |
| 7:6   | TXN_VS      | tile height: 8 << VS → 8/16/32/64 px |
| 11:8  | TXN_PALETTE | 4-bit palette select (see §4.2). Used only when REGM=1 |
| 13:12 | TXN_DEPTH   | depth 0–3 (see §6) |
| 15:14 | TXN_SIZE[1:0] | layer size; with SIZE[2] (32-bit bit 16) = 0: 0 = 512×256, 1 = 512×512, 2 = 1024×512, 3 = 1024×1024 ([G] p.210) |
| 17:16, 19, 21:20, 23:22 | SIZE[2], WINDOW, EFF, PB | (32-bit only) SIZE[2] chooses the 2048/4096 sizes with 32–256 px tiles; window select; special effect; palette bank |

INFERRED: on the 16-bit part the map is 512×256 when bits 15:14 = 0. Whether bits 15:14 really select larger
maps on this chip is UNKNOWN; if a game sets them, honour [G].

Tile sizes for maps up to 1024×1024: {8,16,32,64}×{8,16,32,64}. For the 2048/4096 sizes (and sprites with
large size on): {32,64,128,256} ([G] p.188).

### 1.3 Position / scroll — [G] §13.3.4.1 p.215–217
- X_POSITION / Y_POSITION: unsigned (12 bits in [G]). They give the layer coordinate that appears at the
  screen's top-left pixel. Screen pixel (sx, sy) shows layer pixel
  `((X + sx) mod W, (Y + sy) mod H)`.
- In 2D mode the layer **wraps** on both axes ([G] p.216). In VGA modes a 512-wide layer repeats
  ([G] p.217). In HCMP mode there is no horizontal wrap: the edge pixel is extended ([G] p.219). In rotate
  mode there is no wrap, and outside the layer is transparent ([G] p.227).
- With MVE=1, TX_HVOFFSET[line] (0x7100 + line, see §1.6) is added to X for that screen line. In 2D mode it
  is unsigned: 9 bits used in QVGA, 10 bits in VGA ([G] §13.3.5.1 p.231). The same RAM is shared by all
  TEXT layers. In HCMP mode the value is a signed 9-bit compression-centre offset ([G] p.232).

### 1.4 Number array / attribute array — [G] §13.2.11.1 p.200–203, §13.3.3 p.210–214
- N_PTR (Tx1 0x7014, high part 0x70B4) points to the **number array**. A_PTR (Tx1 0x7015, high 0x70B5)
  points to the **attribute array**. [G] uses byte addresses. INFERRED: on the 16-bit part these are word
  addresses (low 16 bits plus the high register).
- Tile order is row-major: entry index = `row * (W / tileW) + col` ([G] p.211 figure).
  Wallpaper mode uses entry 0 for every tile ([G] p.211).
- **Character mode, relative addressing (TX_DIRECT=0, BMP=0, RGBM=0)** ([G] p.201–202 figures):
  - Number array: one 16-bit entry per tile = character number [15:0].
  - Attribute array: one **8-bit** entry per tile, packed 4 per 32-bit word on the ARM (entry 0 in
    bits 7:0). INFERRED for 16-bit: 2 per word, the even tile in the low byte and the odd tile in the high
    byte.
  - Attribute byte (used only when REGM=0): bits 3:0 = PALETTE[3:0], bits 5:4 = FLIP[1:0] (same encoding
    as §1.2), bit 6 = BLD (blend enable), bit 7 unused ([G] p.202, zoomed figure).
  - When REGM=1 the attribute array is not read. FLIP, PALETTE and BLD come from the attribute and
    control registers ([G] p.202, p.214).
  - Colour depth, tile size and depth always come from the attribute register.
- Memory needed for a 512×256 layer with 8×8 tiles: 2048 number entries and 1024 attribute half-words
  ([G] p.212 table). That matches 64×32 tiles, with 2 attribute bytes per half-word.
- **Bitmap mode (BMP=1), RGB mode, or TX_DIRECT=1**: the number array holds a 32-bit address per line
  (bitmap) or per tile (direct). The table gives 256×2 half-words for a 512×256 bitmap, i.e. one 32-bit
  pointer per line ([G] p.202, p.212). The address is used as `{CharNum[31:1],0}`, plus the segment.
  Flip, palette and blend come from the registers. Note: in BMP mode the segment base is treated as 0
  ([G] p.197 note 1). The table on p.202 says start = CharNum, and note 2 says the segment is added.
  The two statements conflict, so treat the segment in BMP mode as UNKNOWN or zero.
  INFERRED for 16-bit: the per-line pointer is probably two 16-bit words (low, high).
- Special BMP mode (HS=3, REGM=1, BMP=1): no arrays. Line L starts at `segment + L * halfwords_per_line`.
  The half-words per line are given in a table: e.g. at 320 px per line, 4bpp = 80 and 8bpp = 160 ([G] p.203).
- **CH0_BLK** (PPU_ENABLE bit 1): when set, character number 0 is transparent without being fetched.
  This applies in character mode only, not bitmap mode ([G] §13.3.7 p.233–234).

### 1.5 Calculation order (TX_BOTUP, PPU_ENABLE bit 3) — [G] §13.3.6 p.232–233
Bottom-up mode is recommended when blending. In this mode, TEXTs at the same depth draw in the order
TEXT1, then TEXT2, then TEXT3, and each later one overwrites the earlier.

### 1.6 Per-line RAMs
- 0x7100–0x71EF: TX_HVOFFSET[line], 240 entries, value in bits 9:0 ([G] §12.7.1 p.165, p.208, p.231).
  [H] also puts P_Tx3_CosineN/SineN at 0x7100/0x7101 (interleaved). INFERRED: the area is reused for
  TEXT3 virtual-3D coefficients on the 16-bit part, while [G] places those at the HCMP RAM address.
- 0x7200–0x72EF: HCMP_VALUE[line], bits 7:0, 240 entries ([G] p.209, p.218).
  Compression ratio = value / 128 (valid 1–128). Compression is centred on the visible region's centre.
  In VGA modes even and odd lines share an entry. This RAM is not valid while TEXT3 virtual 3D is on.
- VCMP ([G] §13.3.4.3 p.220–222): source line Y' = TxN_Y + (Y − VCOMP_OFFSET) × VCOMP_VALUE / 0x20.
  0x20 means 1:1. The per-line value is VCOMP_VALUE + (Y × STEP) / 256 in QVGA (/512 in VGA). STEP is a
  signed 9-bit value. Output is transparent above VCOMP_OFFSET and past the bottom edge of the layer.
- Rotate ([G] §13.3.4.5 p.224–227): COS/SIN are 13 bits. Bits 11:0 are signed with 0x400 = 1.0, and
  bit 12 multiplies by 64. To rotate by θ clockwise at zoom k, write (1/k)·cosθ and (1/k)·sinθ.
  X/Y_POSITION is the rotation centre in the layer, and X/Y_OFFSET is that centre's position on screen.

---

## 2. Number/attribute arrays, map sizes, scroll
Covered in §1.2 (map size bits), §1.3 (scroll and wrap) and §1.4 (array formats).

---

## 3. Character pixel data

### 3.1 Colour modes — [G] §13.2.1 p.174–175
TEXT, with RGBM = 0: COLOR 0/1/2/3 = 2/4/6/8 bpp, palette-indexed. Transparency comes from the palette
entry.
TEXT, with RGBM = 1:
- COLOR=0, PALETTE=0000: 15-bit direct colour. Bit 15 = transparent flag, R[14:10], G[9:5], B[4:0].
- COLOR=0, PALETTE=1001: 8 bpp + 6-bit per-pixel blend. COLOR=0, PALETTE=1011: ARGB4444.
- COLOR=1: RGB565. Transparent where the value equals BLD_COLOR and TRAEN=1.
- COLOR=2: RGBG (or 32-bit RGBA if MISC.TXT_RGBA).
- COLOR=3: YUYV.

Sprite (ATTR0 COLOR / PALETTE): COLOR 0/1/2 = 2/4/6 bpp. COLOR 3 depends on PALETTE[3:0]:
- 0000/0010/0100/0110: 8 bpp from the palette.
- 0001: 15-bit (bit 15 = transparent). 0011: RGB565 with colour-key transparency.
- 0101: RGBG/RGBA. 0111: YUYV. 1001: 8 bpp + 6-bit blend. 1011: ARGB4444.
- So for 8 bpp sprites, PALETTE bit 0 must be 0.

INFERRED: the 16-bit games probably use only the 2/4/6/8 bpp palette modes. The high-colour modes may not
exist on the 16-bit part.

### 3.2 Pixel packing — [G] p.177–178 (figures)
- Pixels inside a tile run row-major: index = y·W + x ([G] p.177 figure).
- The figure on p.178 numbers the bits of each half-word as **7..0 then 15..8**. Treat the data as a byte
  stream: low byte of half-word 0, high byte of half-word 0, low byte of half-word 1, and so on. Pixels
  are taken **MSB-first** from that stream:
  - 2 bpp: px0 = bits 7:6, px1 = 5:4, px2 = 3:2, px3 = 1:0, px4 = 15:14, … px7 = 9:8.
  - 4 bpp: px0 = bits 7:4, px1 = 3:0, px2 = 15:12, px3 = 11:8.
  - 6 bpp: px0 = HW0[7:2]; px1 = HW0[1:0]:HW0[15:12]; px2 = HW0[11:8]:HW1[7:6]; px3 = HW1[5:0];
    px4 = HW1[15:10]; px5 = HW1[9:8]:HW2[7:4]; px6 = HW2[3:0]:HW2[15:14]; px7 = HW2[13:8].
    So 8 pixels take 3 half-words.
  - 8 bpp: px0 = bits 7:0, px1 = bits 15:8.
  - 15/16 bpp: one pixel per half-word.
  - General rule: for pixel i, the bit offset is o = i·bpp. Byte k = o >> 3 is half-word k >> 1, in its
    low byte if k is even and its high byte if k is odd. Bits are read from bit 7 of each byte downward.
- **CAUTION, INFERRED:** this layout describes a byte-addressed little-endian ARM. On the word-addressed
  unSP, it is UNKNOWN whether the PPU keeps "low byte first" or reads each 16-bit word MSB-first (pixel 0
  in bits 15:14 for 2 bpp). Support both and check against a known graphic such as a font tile.
- H-flip mirrors x and V-flip mirrors y inside the tile ([G] p.189).

### 3.3 Character address — [G] §13.2.11 p.197–199
- Relative mode (TX_DIRECT=0 or SP_DIRECT=0, the default):
  `addr = base + CharNum[15:0] × CharSize`. CharSize is in half-words: W·H·bpp/16.
  Examples: 8×8 tiles = 8/16/24/32 half-words at 2/4/6/8 bpp; 16×16 at 4 bpp = 64; 64×64 at 8 bpp = 2048
  (full table on [G] p.199). [G] multiplies by 2 only to turn half-words into bytes.
  **INFERRED for 16-bit: everything is in 16-bit words**, so `word_addr = base + CharNum × W·H·bpp/16`.
- Bitmap and RGB modes use a character size of 1 ([G] p.199 note).
- Base address = the segment register ([G] p.197): TEXT1 = 0x7020, TEXT2 = 0x7021, sprites = 0x7022,
  TEXT3 = 0x7023. The high halves are at 0x702B–0x702E ([H]). [G] treats the segment as a 32-bit byte
  address with bit 0 ignored. **INFERRED for 16-bit:** `base = (SegH << 16) | Seg`, as a CPU word address.
  The scale is UNKNOWN: [H] defines no constants. Confirm it from the values the game writes, e.g. whether
  base lands on tile data in ROM.
- Direct mode: TEXT start = `{CharNum[31:1],0}`. Sprite start = CHARNUM[23:0]×2 (SP_FAR=0) or ×16 (SP_FAR=1),
  in bytes ([G] p.204). Both add the segment.
- ROM-saving mode (PPU_ENABLE bit 15): tiles store only even lines, and the PPU repeats each line, so
  CharSize is halved ([G] §13.12 p.303).

---

## 4. Palette

### 4.1 Colour word — [G] p.184
16-bit palette entry: **bit 15 = T (transparent flag)**, bits 14:10 = R[4:0], bits 9:5 = G[4:0], bits 4:0 = B[4:0]
(RGB555). INFERRED: T=1 means the pixel is transparent. [G] says only "T is the transparent flag". It also
says transparent colours are output as black after colour mapping ([G] p.304).
A 25-bit palette mode (PAL_TYPE[1]=1) splits each entry over two RAMs: G:B in RAM0/1 and T:R in RAM2/3
([G] p.184).

### 4.2 Index formation — [G] p.181 figure
- 2 bpp: index = PALETTE[3:0]<<4 | 0b00<<2 | pix(2 bits).
- 4 bpp: index = PALETTE[3:0]<<4 | pix.
- 6 bpp: index = PALETTE[3:2]<<6 | pix.
- 8 bpp: index = pix.
- PALETTE comes from the TEXT attribute register (REGM=1), the attribute array byte (REGM=0), or sprite
  ATTR0 bits 11:8.

### 4.3 Palette control register 0x703A — [G] p.181–182
| bits | name     | meaning |
|------|----------|---------|
| 1:0  | PAL_TYPE | bit 0: 0 = TEXT and sprites share palette RAM, 1 = sprites use separate RAM (RAM1/3). bit 1: 0 = 16-bit palette, 1 = 25-bit palette |
| 4    | P1024    | 1 = four independent 256-entry banks (RAM0–3) selectable per layer or sprite |

Bank rule ([G] p.182–183). With P1024=0:
- TEXT palette bank PB[1] picks RAM0 or RAM2.
- Sprite bank SPB_PB[1] (ATTR0 bit 15) picks RAM0 or RAM2 (shared) or RAM1 or RAM3 (PAL_TYPE[0]=1).
- With P1024=1, sprite PB[0] (ATTR1 bit 7) is also used. Otherwise that bit is CHARNUM[23].
- TEXT PB is in attribute bits 23:22, so it is not reachable on 16-bit.

**For the 16-bit part:** 0x7300–0x73FF holds 256 words, so with PAL_TYPE=0 and P1024=0 it is one RGB555
palette shared by TEXT and sprites (= RAM0). INFERRED: the other RAMs, if they exist, would be reached via
0x707E or the bank bits. UNKNOWN.

Writes to the palette while the PPU is drawing set the PALERR IRQ status (bit 3). Update the palette in
vblank or when the PPU is off ([G] p.183).

---

## 5. Sprites

### 5.1 Sprite RAM layout
[G] p.167, p.235: each sprite is 8 half-words (16 bytes), 1024 sprites:
`+0 CHARNUM, +1 X/ROTATE, +2 Y/ZOOM, +3 ATTR0, +4 ATTR1, +5 X1, +6 X2, +7 X3`.

[H] defines 0x7400 = CharNum, 0x7401 = X, 0x7402 = Y, 0x7403 = Attribute0. It also defines, at the same
addresses, 0x7400 = Attribute1, 0x7401 = X1, 0x7402 = X2, 0x7403 = X3.
**INFERRED:** PPU RAM bank 0x707E selects which half of each 8-word record appears at 0x7400:
- bank 0: words 0–3. 0x400 words cover **256 sprites × 4 words**, sprite N at 0x7400 + 4N.
- bank 1: words 4–7 (ATTR1, X1, X2, X3) of sprite N at 0x7400 + 4N.

The game's DMA of 0x100 words in bank 1 would then fill the extra attributes of sprites 0–63.
INFERRED: the sprite count is 256 on this part. [G] has 1024 internal sprites plus 4096 extended sprites
held in system memory; extended sprites are not reachable via [H].

### 5.2 Word fields (normal 2D mode) — [G] p.235, p.241, p.190–195
- **CHARNUM** (word 0): character number [15:0]. **A sprite with CHARNUM[15:0] == 0 is disabled** ([G] p.240).
  Used sprites must be contiguous from sprite 0 ([G] p.241).
- **X** (word 1): bits 9:0 = X (signed 10-bit), bits 15:10 = ANGLE (rotate, 0–63 × 5.625° clockwise; needs
  SP_ROTEN). In sprite virtual 3D mode, bits 15:10 = Y1[5:0].
- **Y** (word 2): bits 9:0 = Y (signed 10-bit), bits 15:10 = ZOOM (needs SP_ZOOMEN; 0 = none, 1–31 = n/32,
  32 = none, 33–63 = (n−28)/4, i.e. 5/4 … 35/4; [G] p.194). In virtual 3D mode, bits 15:10 = Y2[5:0].
- **ATTR0** (word 3) ([G] p.175, p.235):

  | bits  | field | meaning |
  |-------|-------|---------|
  | 1:0   | COLOR | 2/4/6/8 bpp (see §3.1) |
  | 3:2   | FLIP  | 0 none, 1 H, 2 V, 3 HV |
  | 5:4   | HS    | width 8<<HS (or 32<<HS with large size) |
  | 7:6   | VS    | height 8<<VS |
  | 11:8  | PALETTE | 4-bit palette select (see §4.2) |
  | 13:12 | DEPTH | 0–3 |
  | 14    | BLD   | blend enable |
  | 15    | PB[1] | palette bank bit 1 |

- **ATTR1** (word 4, bank 1) ([G] p.181, p.235):

  | bits  | field | meaning |
  |-------|-------|---------|
  | 6:0   | CHARNUM[22:16] | high character-number bits (direct mode) |
  | 7     | PB[0] or CHARNUM[23] | PB[0] only when P1024=1 |
  | 13:8  | BLDLVL | 64-level blend; used when SP_BLDMODE=1 |
  | 15:14 | MOSAIC | 0 none, 1 = 2 px, 2 = 4 px, 3 = 8 px; needs SP_MOSEN. With large sprites: 8/16/32 px ([G] p.196) |

  With the sprite window function on (PPU_ENABLE.SPR_WIN), bits 9:8 = window and BLDLVL shrinks to
  bits 13:10 ([G] p.284).
- **X1/X2/X3** (words 5–7): used only in sprite virtual-3D mode (PPU_ENABLE.SPR25D, bit 9). They give
  the 4 vertex coordinates, clockwise ([G] p.250–251):
  - X1: [9:0] = X1, [15:10] = Y3[5:0].
  - X2: [9:0] = X2, [13:10] = Y1[9:6], [15:14] = Y3[7:6].
  - X3: [9:0] = X3, [13:10] = Y2[9:6], [15:14] = Y3[9:8].
  - (X0, Y0) = the X/Y words.

### 5.3 Coordinate system — [G] §13.4.4 p.241–245 (figures p.242–243)
- **COORD_SEL = 0 (centre mode)**:
  - The origin is the screen centre. X increases to the right and **Y increases upward**.
  - The QVGA visible area is X −160…159 and Y 127 (top)…−112 (bottom). (For 640×480: X −320…319,
    Y 255…−224.)
  - (SpN_X, SpN_Y) marks the **centre** of the sprite (figure). 9 significant bits are used in QVGA
    (available region ±256).
  - INFERRED screen mapping for a W×H sprite:
    `left = 160 + X − W/2`, `top = 128 − Y − H/2` (QVGA, with YT = 127 meaning screen row 0).
    Verify the half-pixel convention empirically.
- **COORD_SEL = 1 (top-left mode, QVGA only)**:
  - (X, Y) is the sprite's top-left pixel in screen coordinates, with Y down. 10 bits.
  - The available region runs from (−96, −128) to (415, 375).
  - INFERRED: values wrap or sign-extend so that the region spans 512×512.
- Other resolutions support centre mode only. For TFT_SIZE 0 (320×240): XL = −160, XR = 159, YT = 127,
  YB = −112 ([G] p.244 table).
- (32-bit only: 2-bit fractional coordinates in the extended attribute; SP_ADDR_X2 doubles coordinates.)

### 5.4 Sprite control 0x7042 — [G] §13.4.3 p.239–240
| bits | name | meaning |
|------|------|---------|
| 0    | SP_EN | sprites on |
| 1    | COORD_SEL | 0 centre, 1 top-left |
| 2    | SP_BLDMODE | 0 = 4-level global P_Blending for all sprites; 1 = per-sprite BLDLVL (64 levels) |
| 3    | (reserved) | must be 0 |
| 4    | SP_DIRECT | 0 relative addressing, 1 direct addressing |
| 5    | SP_MOSEN | mosaic enable |
| 6    | SP_ROTEN | rotation enable |
| 7    | SP_ZOOMEN | zoom enable |
| 15:8 | SPRITE_NUMBER | 0 = all sprites active; n = sprites 0…4n−1 active |
| 16–23 | EFFEN, CDM, SP_FAR, SP_INTP, SP_LS, SP_GRP, SP_FRAC, SP_CMASK | (32-bit only) |

INFERRED: with 256 sprites on the 16-bit part, SPRITE_NUMBER = n still means 4n sprites.

### 5.5 Sprite DMA 0x7070–0x7072 — [G] §13.4.5 p.246–248
- SOURCE = system-memory address. TARGET = PPU-internal offset; in [G] these are byte offsets:
  - 0x400–0x7FF = HV-offset RAM
  - 0x800–0xFFF = rotate/HCMP RAM
  - 0x1000–0x1FFF = palette
  - 0x2000–0x5FFF = sprite RAM
  - 0x6000–0x6FFF = sprite extended attributes
- NUMBER = count − 1 (0 means 1). The unit is 32-bit words for sprite RAM; the field is 12 bits.
  For palette, HV and rotate targets the unit is half-words and the range is 1–256.
- Sprite RAM can only be updated in vblank, which is why the DMA exists.
- The DMA-complete status is IRQ status bit 2.
- **INFERRED for 16-bit:** TARGET is the low word address in the 0x7000 page (e.g. 0x7400 sprites, 0x7300
  palette, 0x7100 HV offsets), and the transfer unit is 16-bit words. Whether NUMBER is "count" or
  "count−1" on this part is UNKNOWN. Check against the game's writes (0x3FF vs 0x400).
  INFERRED: the destination for sprite RAM follows the 0x707E bank.

### 5.6 What the meta-sprite harvest relies on
The emulator's `-H` composes meta-sprites by finding a ROM block of sprite
records in sprite RAM (docs/assets.md §1.4). It relies only on these facts, checked
against [G] and [H]:
- One sprite is CHARNUM, X, Y, ATTR0 in that order: [G] p.167 (sprite-RAM table,
  `P_PPU_SPRITEn_CHARNUM` … `_ATTRIBUTE0` at +0 … +6 bytes) and [H] 0x7400–0x7403.
  The game's 4-word records have the same layout. The ROM block is matched
  against bank 0 of sprite RAM only (§5.1).
- CHARNUM[15:0] = 0 disables the sprite ([G] p.240). Such records are not drawn
  and their other words are not compared.
- ATTR0 bit fields ([G] p.175): 1:0 COLOR, 3:2 FLIP, 5:4 HS, 7:6 VS, 11:8 PALETTE,
  13:12 DEPTH, 14 BLD, 15 PB[1]. The match requires 13:12 and 7:0 to be
  equal. PALETTE, BLD and PB[1] may differ, because games change them in
  the buffer after copying a frame.
- X and Y are compared as whole words. A frame moved by one (dx, dy) keeps
  every record's difference, in both coordinate modes (§5.3). The library
  clamps coordinates to the top-left mode's available region, (−96, −128) to
  (415, 375) ([G] p.241–245). A record at one of those limits is left out of the
  offset test.

---

## 6. Priority, depth and transparency

- There are eight depth layers ([G] §13.2.3 p.185–186):
  - TEXT depth d (0–3) → layer 2d (0, 2, 4, 6).
  - Sprite depth d (0–3) → layer 2d+1 (1, 3, 5, 7).
  - **Higher layer numbers are drawn in front.** The figure shows layer 7 (sprite depth 3) frontmost and
    layer 0 (TEXT depth 0) at the back. So a sprite at depth d covers a TEXT at depth d.
- At the same depth, TEXT4 > TEXT3 > TEXT2 > TEXT1 (higher-numbered TEXT in front), and sprite 1023 > …
  > sprite 0 (**the higher sprite index is in front**) ([G] p.186).
- Transparency:
  - Palette modes: the T bit (15) of the looked-up palette entry ([G] p.175 "From Palette").
  - Direct 15-bit modes: bit 15 of the pixel.
  - RGB565, RGBG and YUYV: equal to BLD_COLOR and the transparency enable is set ([G] p.176–177).
  - CH0_BLK makes TEXT character 0 transparent.
  - **Pixel value 0 is not transparent per se.** That only happens if palette entry 0 (of the selected
    bank/row) has T set. INFERRED: games usually set T in those entries.
  - VCMP and rotate out-of-range areas are transparent.
  - If no layer is opaque the backdrop is UNKNOWN; INFERRED: black.

---

## 7. Blending, fade, IRQs, PPU enable

### 7.1 Blending — [G] §13.2.6 p.190–191
- `out = (upper × L + lower × (64 − L)) / 64`, per channel.
- TEXT: blending applies when TXN_BLD=1 (or the attribute-array BLD bit when REGM=0).
  L = TXN_BLDLVL if BLDMODE=1. Otherwise L = BLDLVL/4 of the global 4-level register.
- Sprite: blending applies when ATTR0 bit 14 = 1. L = ATTR1.BLDLVL if SP_BLDMODE=1, otherwise the global
  4-level value.
- Global register P_Blending 0x702A: bits 1:0 = BLDLVL (4 levels). [G] writes the factor as "BLDLVL/4".
  INFERRED: L = BLDLVL × 16. Whether 0 means 0% or 25% is UNKNOWN.
- [G] recommends TX_BOTUP=1 and sorting sprites by depth for correct results ([G] p.191).

### 7.2 Fade 0x7030 — [G] §13.2.10 p.196
- Bits 7:0 = FADE_OFFSET. This amount is subtracted from the intensity of every visible pixel:
  0x00 = no change, 0xFF = black.
- INFERRED: subtract per R/G/B channel on an 8-bit scale and clamp at 0, i.e. for RGB555 subtract
  FADE_OFFSET>>3 from each 5-bit channel. The exact arithmetic is not documented.

### 7.3 PPU IRQ enable 0x7062 / status 0x7063 — [G] §13.5 p.263–266
Enable bit n arms source n. Status bits read 1 when the event has occurred; **write 1 to clear**.

| bit | source |
|-----|--------|
| 0   | **VBLANK**: set on entering vertical blank, and (per [G]) also auto-clears on leaving vblank |
| 1   | video-position hit: raster reaches IRQTMV/IRQTMH (INFERRED 0x7036/0x7037) |
| 2   | **sprite DMA transfer complete** |
| 3   | palette RAM write error (CPU/PPU collision) |
| 4   | TEXT engine under-run |
| 5   | sprite engine under-run |
| 6–9, 15 | sensor/motion-detect (n/a) |
| 10  | TV frame-buffer under-run |
| 11  | TV frame-mode vblank |
| 12  | TFT frame-buffer under-run |
| 13  | TFT frame-mode vblank |
| 14  | horizontal-blank stop (HB_CTRL) |

- How the PPU IRQ reaches the CPU interrupt vector is not in [H]. INFERRED: it is a dedicated IRQ line
  ("PPU" IRQ); P_INT_Status1 in [H] lists only peripherals. Determine it from the game's vector use.
- HB_CTRL 0x7073: bit 15 HB_EN, bits 9:0 HB_LINE. The PPU stops before HB_LINE and raises status bit 14.
  Writing 1 to HB_GO 0x7074 bit 0 resumes it ([G] §13.15 p.309–310).

### 7.4 PPU enable 0x707F (low half of PPU_ENABLE) — [G] p.169, p.178, p.197, p.214, p.232–240, p.303
| bit | name | meaning |
|-----|------|---------|
| 0   | PPU_EN | PPU on (reset default 1 in [G]) |
| 1   | CH0_BLK | TEXT character 0 transparent |
| 2   | TX_DIRECT | TEXT direct addressing |
| 3   | TX_BOTUP | bottom-up TEXT calculation |
| 4   | VGA_EN | 0 = QVGA 320×240, 1 = VGA 640×480 |
| 5   | VGA_NOINTL | VGA only: 0 interlaced, 1 non-interlaced (640×240 "HVGA") |
| 6   | – | |
| 7   | FB_EN | frame-buffer mode |
| 8   | FB_FORMAT | |
| 9   | SPR25D | sprite virtual 3D (disables rotate and zoom unless FLIP=3) |
| 11:10 | FB_MONO | |
| 12  | HVCMP_DIS | 1 = TEXT modes become rotate/V3D (§1.1) |
| 13  | SPR_WIN | sprite windows |
| 14  | FB_SEL | |
| 15  | SAVE_ROM | ROM-saving: line doubling, CharSize halved |

OBSERVED on this ROM: the menu leaves 0x707F with bits 5 and 6 set (it writes the register bit by
bit from a settings record, 0x0A50A8), and games test **bit 6** before they program the sprite
segment 0x7022 (bank 3: 0x0B5924 and 0x082C80 test `[0x707F] & 0x40`). A game started without
bit 6 picks the other branch and its sprites come out as garbage in the emulator. The
documents give no name for bit 6. UNKNOWN: what the hardware does with it. INFERRED: it selects a
sprite-addressing mode that the renderer here already assumes.

Bits 16+ (TFT_SIZE, LB, YUV_TYPE, CM_EN, TFTLB, DEFEN) are 32-bit only. [H] has separate TFT
registers at 0x7050.
INFERRED: when the PPU is off, sprite RAM is ordinary RAM ([G] p.167).

### 7.5 0x707E
On the 32-bit chip this is PPU_MISC (FB_LOCK, TXT_RGBA, SPR_RGBA, DUAL_BLD, SP_ADDR_X2, TXT_ALPHA,
NEW_CMP, INTP_MODE…; [G] p.176, p.180, p.218, p.246). On the 16-bit part [H] names it
**P_PPU_RAM_Bank**. INFERRED: bit 0 selects sprite-RAM half 0 or 1 at 0x7400 (§5.1). Any effect on
palette banking is UNKNOWN.

---

## 8. Resolution and timing

- Modes ([G] §13.1 p.169–170):
  - QVGA 320×240 at 60 fps (NTSC) or 50 fps (PAL).
  - HVGA 640×240.
  - VGA 640×480 interlaced at 30/25 fps.
  - D1 720×480.
  - TFT-only sizes 480×234, 480×272, 800×480 and others via TFT_SIZE.
  - Free mode via FREE_SIZE (0x70DB/0x70DC in [H]): width 16–1920 (a multiple of 16), height 1–1024.
- INFERRED: the handheld uses QVGA 320×240 (VGA_EN=0) on a TFT driven by the 0x7050 TFT registers.
- Line counter ([G] §13.7 p.270): NTSC lines 0–262 (263 lines per frame), PAL lines 0–312 (313 lines).
  Visible lines are 0–239 in QVGA (the per-line RAMs have 240 entries).
  INFERRED: vblank covers lines 240–262 (NTSC). For a TFT, the timing comes from the TFT V/H registers
  ([H] P_TFT_V_Width etc.), which the PPU guide does not cover.
- Line-based rendering ([G] §12.2): the PPU renders line by line in line-base mode. Mid-frame register
  changes are possible via the HB stop/IRQ. Under-run IRQs (bits 4/5) occur when a line's work exceeds
  the time budget.
- Other features in [G] that the 16-bit games are unlikely to use: windows (§13.9), the GTE, colour
  mapping, special effects (negative/gray/mono via EFF), color-dither sprites, sprite groups and bilinear
  filtering.

---

## Major gaps / things to verify in the emulator
1. Pixel bit order within a 16-bit word on the unSP (low-byte-first per [G] vs. MSB-of-word-first).
2. Segment register scale and units (word address assumed; high halves at 0x702B–0x702E).
3. Meaning of 0x707E (bank select assumed) and sprite RAM geometry (256×4 words per bank assumed).
4. DMA NUMBER encoding (n or n−1), target-address encoding, and unit size on 16-bit.
5. Whether TEXT attribute bits 15:14 select map sizes larger than 512×256 on this chip.
6. Exact centre-mode sprite anchor (half-pixel) and the top-left mode wrap rules.
7. Fade arithmetic, the 4-level global blend scale, and the backdrop colour.
8. Bitmap-mode line-pointer format on 16-bit (two words assumed).
9. Which CPU IRQ vector carries the PPU IRQs.

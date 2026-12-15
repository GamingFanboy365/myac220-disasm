#!/usr/bin/env python3
"""dump_assets.py - static BYOR asset dumper for the My Arcade Go Gamer Portable.  CC0 1.0.

    tools/dump_assets.py --rom ROM --out DIR [--bank N ...] [--game CATALOG]
                         [--syms DIR] [--all-palettes] [--no-sprites]

Reads YOUR OWN dump of the 128 MiB flash and writes graphics (PNG), sound
samples (WAV) and index files (CSV, JSON) under DIR.  Nothing is run: the
tool reads the resource tables that the ROM's libraries read (see
docs/assets.md for the formats and the code each one comes from).  DIR must
be outside the repository; the tool refuses to write into it.

What it writes, per bank (DIR/bankN/):

  manifest.json    every graphics resource and sound library found, the code
                   that references it (routine, address) and the games
                   (catalog numbers) whose code reaches that reference
  graphics.csv     one line per image: kind, file, resource, ROM address,
                   size, depth, palette bank, palette set used
  sound.csv        one line per sample: kind, file, library, header address,
                   format, rate, length, loop start/end, what references it
  songs.csv        one line per music sequence: address, programs per track,
                   the instrument and drum samples it plays
  gfx_AAAAAA/      one directory per graphics resource (AAAAAA = header address)
      maps/        each tilemap of the resource as one image
      tiles/       the character (tile) sheet behind each tilemap
      frames/      each meta-sprite frame composed from its sprite records
                   (named like the emulator's -H metasprites/)
      sprites/     each distinct sprite character (named like -H sprites/)
      palettes/    each palette set as a 16x16 swatch
  snd_AAAAAA/      one directory per sound library
      sfx/ inst/ drums/   WAV files (16-bit mono, the values src/spu.c
                   produces; looping samples carry a 'smpl' loop chunk)

Images are 8-bit indexed PNGs: the pixel values are the PPU palette indices,
so another palette can be applied by replacing PLTE/tRNS.  For each needed
16-colour bank the palette comes from the first palette set that writes it,
trying first the sets the game code loads as constants (load_palette_set,
palette_load) from routines that open the resource or belong only to its
games, then the rest of the table in order.  Sets are named by the word
offset load_palette_set takes.  --all-palettes also writes one image per
further matching set.  The game can still pick another set at run time.

Addresses are 22-bit CPU word addresses as in docs/memory-map.md (flash word
A - 0x20000 of the bank; the PPU/SPU/DMA reach past 0x3FFFFF the same way).

Games are tied to assets through symbols/bankN.sym: every routine labelled
with "; catalog N" or "; screen N" is a game's (or menu screen's) top-level
handler; the tool follows direct CALLs from it and records which resource
addresses the reached code loads as constants.  Without symbol files the
assets are still extracted, only the game columns stay empty.

Python 3 standard library only.
"""

import argparse
import array
import bisect
import collections
import csv
import json
import os
import re
import struct
import sys
import time
import zlib

REPO = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
ROM_BYTES = 134217728
BANK_BYTES = 0x1000000
BANK_WORDS = 0x800000
SPACE = 0x400000            # CPU code space (22 bits)
TOP = 0x820000              # highest address + 1 the PPU/SPU/DMA reach in a bank

# ---------------------------------------------------------------- ROM access


class Bank:
    """One 16 MiB flash bank.  Addresses are CPU word addresses."""

    def __init__(self, raw, n):
        self.n = n
        self.raw = raw
        self.w = array.array("H")
        self.w.frombytes(raw)
        if sys.byteorder == "big":
            self.w.byteswap()

    @staticmethod
    def fw(a):
        return a if a < 0x20000 else a - 0x20000

    def rd(self, a):
        if a < 0x8000 or a >= TOP:
            return 0xFFFF
        return self.w[self.fw(a)]

    def words(self, a, n):
        i = self.fw(a)
        if a < 0x8000 or i < 0 or i + n > BANK_WORDS:
            return [self.rd(a + k) for k in range(n)]
        return self.w[i:i + n].tolist()

    def u32(self, a):
        return self.rd(a) | self.rd(a + 1) << 16

    def bytes_at(self, a, nbytes):
        i = self.fw(a) * 2
        return self.raw[i:i + nbytes]


# ---------------------------------------------------------------- u'nSP decoder
# Length and control flow only, ported from src/unsp.c (unsp_decode).

F_NORMAL, F_BRANCH, F_JUMP, F_CALL, F_RETURN, F_INDIRECT, F_INDCALL, F_STOP = range(8)


def decode(pc, w0, w1, w2):
    """Returns (length, flow, target, imm) where imm = (reg, value) for a
    load of a constant into R1-R4, else None."""
    if w0 == 0xFF80:                                    # ISA 2.0 extension
        e = w1
        op1, b54, op = (e >> 6) & 7, (e >> 4) & 3, e >> 12
        ln, mode, ra = 2, None, 0
        if op1 in (0, 4):
            if b54 == 0:
                mode, ra = "reg", ((e >> 9) & 7) | (((e >> 8) & 1) << 3)
            elif b54 == 2 and op1 == 0:
                return (2, F_NORMAL, 0, None) if (e >> 12) & 7 else (1, F_STOP, 0, None)
            else:
                return (1, F_STOP, 0, None)
        elif op1 in (1, 5):
            ra, ln = ((e >> 9) & 7) | (((e >> 8) & 1) << 3), 3
            mode = {0: "imm16", 2: "a16r", 3: "a16w"}.get(b54)
            if mode is None:
                return (1, F_STOP, 0, None)
        else:
            ra = 8 + ((e >> 9) & 7)
            mode = {2: "ind", 3: "bp6", 6: "imm6", 7: "dir6"}[op1]
        if op in (5, 7, 14, 15) or (op == 13 and mode in ("imm6", "imm16")):
            return (1, F_STOP, 0, None)
        if ra == 7 and mode != "a16w" and op not in (13, 4, 12):
            return (ln, F_INDIRECT, 0, None)
        return (ln, F_NORMAL, 0, None)
    op0, opa, op1, opn = w0 >> 12, (w0 >> 9) & 7, (w0 >> 6) & 7, (w0 >> 3) & 7
    if op0 != 15 and opa == 7 and op1 < 2:              # relative branch
        off = w0 & 0x3F
        t = (pc + 1 + (-off if op1 else off)) & 0x3FFFFF
        return (1, F_JUMP if op0 == 14 else F_BRANCH, t, None)
    if op0 == 15:
        if op1 == 0:
            ok = opa == 7 or opn in (1, 4, 5, 6, 7)
            return (1, F_NORMAL, 0, None) if ok else (1, F_STOP, 0, None)
        if op1 == 1:
            if not opa & 1:
                return (2, F_CALL, ((w0 & 0x3F) << 16) | w1, None)
            return (2, F_NORMAL, 0, None)
        if op1 in (2, 3):
            if opa == 7:
                if op1 == 2:
                    return (2, F_JUMP, ((w0 & 0x3F) << 16) | w1, None)
                return (1, F_INDIRECT, 0, None)
            return (1, F_NORMAL, 0, None)
        if op1 == 4:
            return (1, F_NORMAL, 0, None) if opn == 1 else (1, F_STOP, 0, None)
        if op1 == 5:
            i6 = w0 & 0x3F
            if not i6 & 0x20:
                return (1, F_NORMAL, 0, None) if (i6 & 0x1F) <= 15 else (1, F_STOP, 0, None)
            k = i6 & 7
            if k == 0:
                return (1, F_STOP, 0, None)
            if k == 1:
                return (1, F_INDCALL, 0, None)
            return (1, F_NORMAL, 0, None) if k <= 5 else (1, F_STOP, 0, None)
        return (1, F_NORMAL, 0, None)
    if op0 == 14:
        if op1 == 0 and opn != 1 and opn & 1:
            return (1, F_STOP, 0, None)
        return (1, F_NORMAL, 0, None)
    if op0 in (5, 7):
        return (1, F_STOP, 0, None)
    # data operation
    ln, mode = 1, None
    if op1 == 0:
        mode = "bp6"
    elif op1 == 1:
        if op0 == 13:
            return (1, F_STOP, 0, None)
        mode = "imm6"
    elif op1 == 2:
        if op0 == 9:                                    # POP
            hi = opa + opn
            if opa == 5 and opn == 3:
                return (1, F_RETURN, 0, None)           # RETI
            if opn == 0 or hi > 7:
                return (1, F_STOP, 0, None)
            return (1, F_RETURN if hi == 7 else F_NORMAL, 0, None)
        if op0 == 13:                                   # PUSH
            if opn == 0 or opa - opn + 1 < 0:
                return (1, F_STOP, 0, None)
            return (1, F_NORMAL, 0, None)
        return (1, F_STOP, 0, None)
    elif op1 == 3:
        mode = "ind"
    elif op1 == 4:
        if opn == 0:
            mode = "reg"
        elif opn == 1:
            if op0 == 13:
                return (1, F_STOP, 0, None)
            mode, ln = "imm16", 2
        elif opn == 2:
            mode, ln = "a16r", 2
        elif opn == 3:
            mode, ln = "a16w", 2
        else:
            mode = "sft"
    else:
        mode = "sft" if op1 in (5, 6) else "dir6"
    writes_pc = op0 not in (13, 4, 12) and mode != "a16w" and opa == 7
    if writes_pc:
        if op0 == 9 and mode == "imm16":
            return (2, F_JUMP, (pc & 0x3F0000) | w1, None)
        return (ln, F_INDIRECT, 0, None)
    imm = None
    if op0 == 9 and 1 <= opa <= 4:
        if mode == "imm16":
            imm = (opa, w1)
        elif mode == "imm6":
            imm = (opa, w0 & 0x3F)
    return (ln, F_NORMAL, 0, imm)


# ---------------------------------------------------------------- symbols

CAT_RE = re.compile(r"^(catalog|screen)\s+(\d+)(?:/(\d+))?")


class Symbols:
    def __init__(self, path, menu_screens=True):
        self.labels = {}          # addr -> name
        self.code = set()         # @code seeds
        self.data = []            # (addr, n) from @data
        self.owner = {}           # addr -> list of catalog numbers ("; catalog N" / "; screen N")
        if not path or not os.path.exists(path):
            return
        with open(path) as f:
            for line in f:
                s = line.strip()
                if not s or s.startswith("#"):
                    continue
                m = re.match(r"([0-9A-Fa-f]+)\s+(.*)$", s)
                if not m:
                    continue
                a, rest = int(m.group(1), 16) & 0x3FFFFF, m.group(2).strip()
                if rest.startswith(";"):
                    c = CAT_RE.match(rest[1:].strip())
                    # "; screen N" marks the bank-0 menu screens; in game banks
                    # it numbers a game's own sub-screens, which are not games
                    if c and a in self.labels and (c.group(1) == "catalog" or menu_screens):
                        cats = [int(c.group(2))] + ([int(c.group(3))] if c.group(3) else [])
                        self.owner.setdefault(a, []).extend(cats)
                elif rest.startswith("@data"):
                    try:
                        self.data.append((a, int(rest.split()[1], 0)))
                    except (IndexError, ValueError):
                        pass
                elif rest.startswith("@code"):
                    self.code.add(a)
                elif rest:
                    self.labels[a] = rest.split()[0]

    def addr_of(self, name):
        for a, n in self.labels.items():
            if n == name:
                return a
        return None


# ---------------------------------------------------------------- code analysis


class Code:
    """Recursive-traversal view of one bank's code: functions, calls, the
    constants each function loads, and which games reach each function."""

    def __init__(self, bank, syms):
        self.b, self.syms = bank, syms
        self.isdata = bytearray(SPACE)
        for a, n in syms.data:
            for k in range(n):
                if a + k < SPACE:
                    self.isdata[a + k] = 1
        self.cache = {}
        entries = set(a for a in syms.labels if 0x8000 <= a < SPACE)
        for v in range(0xFFF5, 0x10000):                 # vectors
            t = bank.rd(v)
            if t >= 0x8000:
                entries.add(t)
        self.isstart = bytearray(SPACE)
        self.funcs = {}            # entry -> {calls, imms, callsites}
        seeds = collections.defaultdict(list)
        assigned = set()
        pending = set(entries)
        while pending:
            while pending:
                e = pending.pop()
                if e in self.funcs or not (0x8000 <= e < SPACE) or self.isdata[e]:
                    continue
                f = self._walk([e] + seeds[e])
                self.funcs[e] = f
                pending |= f["calls"] - set(self.funcs)
            # jump-table case seeds (@code) belong to the routine they sit in
            ent_sorted = sorted(self.funcs)
            touched = set()
            for s in sorted(syms.code - assigned):
                if s in self.funcs:
                    assigned.add(s)
                    continue
                i = bisect.bisect_right(ent_sorted, s) - 1
                if i < 0:
                    continue
                assigned.add(s)
                seeds[ent_sorted[i]].append(s)
                touched.add(ent_sorted[i])
            for e in touched:
                f = self._walk([e] + seeds[e])
                self.funcs[e] = f
                pending |= f["calls"] - set(self.funcs)
        self.entries = sorted(self.funcs)

    def dec(self, a):
        r = self.cache.get(a)
        if r is None:
            r = decode(a, self.b.rd(a), self.b.rd(a + 1), self.b.rd(a + 2))
            self.cache[a] = r
        return r

    def _walk(self, starts):
        calls, imms, callsites = set(), [], []
        stack, seen = list(starts), set()
        while stack:
            a = stack.pop()
            while 0x8000 <= a < SPACE and a not in seen and not self.isdata[a]:
                ln, flow, t, imm = self.dec(a)
                if flow == F_STOP:
                    break
                seen.add(a)
                self.isstart[a] = 1
                if imm:
                    imms.append((a, imm[0], imm[1]))
                if flow == F_CALL:
                    calls.add(t)
                    callsites.append((a, t))
                elif flow in (F_BRANCH, F_JUMP):
                    stack.append(t)
                if flow in (F_JUMP, F_RETURN, F_INDIRECT):
                    break
                a = (a + ln) & 0x3FFFFF
        imms.sort()
        return {"calls": calls, "imms": imms, "callsites": callsites}

    def reach(self, root):
        out, todo = set(), [root]
        while todo:
            e = todo.pop()
            if e in out or e not in self.funcs:
                continue
            out.add(e)
            todo.extend(self.funcs[e]["calls"])
        return out

    def const_pairs(self):
        """(site, value32) for two constant loads close together that can
        form a 32-bit address (high word first or second)."""
        out = []
        for e, f in self.funcs.items():
            im = f["imms"]
            for i in range(len(im)):
                a1, _, v1 = im[i]
                for j in range(i + 1, min(i + 4, len(im))):
                    a2, _, v2 = im[j]
                    if a2 - a1 > 8:
                        break
                    for hi, lo in ((v1, v2), (v2, v1)):
                        if hi < 0x82:
                            out.append((e, a1, hi << 16 | lo))
        return out

    def first_arg_consts(self, target):
        """Constant first arguments of calls to `target`: the compiler pushes
        the first argument last, as 'R1 = imm' then '[SP--] = R1'."""
        out = []
        for e, f in self.funcs.items():
            for site, t in f["callsites"]:
                if t != target:
                    continue
                rd = self.b.rd
                if rd(site - 1) != 0xD2C8:
                    continue
                v = None
                if self.isstart[site - 3] and rd(site - 3) == 0x9309:
                    v = rd(site - 2)
                elif self.isstart[site - 2] and (rd(site - 2) & 0xFFC0) == 0x9240:
                    v = rd(site - 2) & 0x3F
                if v is not None:
                    out.append((e, site, v))
        return out

    def name_of(self, e):
        return self.syms.labels.get(e, "sub_%06X" % e)


# ---------------------------------------------------------------- PNG / WAV


def png_bytes(w, h, idx, pal):
    """8-bit indexed PNG.  idx: bytes/bytearray of w*h palette indices.
    pal: list of 256 (r, g, b, a)."""
    def chunk(t, d):
        c = struct.pack(">I", len(d)) + t + d
        return c + struct.pack(">I", zlib.crc32(t + d) & 0xFFFFFFFF)
    rows = bytearray()
    for y in range(h):
        rows += b"\x00" + idx[y * w:(y + 1) * w]
    plte = b"".join(bytes(p[:3]) for p in pal)
    trns = bytes(p[3] for p in pal)
    n = len(trns)
    while n and trns[n - 1] == 255:
        n -= 1
    out = b"\x89PNG\r\n\x1a\n" + chunk(b"IHDR", struct.pack(">IIBBBBB", w, h, 8, 3, 0, 0, 0))
    out += chunk(b"PLTE", plte)
    if n:
        out += chunk(b"tRNS", trns[:n])
    out += chunk(b"IDAT", zlib.compress(bytes(rows), 6)) + chunk(b"IEND", b"")
    return out


def write_png(path, w, h, idx, pal):
    with open(path, "wb") as f:
        f.write(png_bytes(w, h, idx, pal))


def write_wav(path, rate, pcm16, loop=None):
    """pcm16: little-endian signed 16-bit mono bytes.  loop = (start, end)
    in samples, end exclusive; written as a RIFF 'smpl' chunk."""
    fmt = struct.pack("<HHIIHH", 1, 1, rate, rate * 2, 2, 16)
    body = b"fmt " + struct.pack("<I", len(fmt)) + fmt
    if loop and loop[1] > loop[0]:
        period = int(1e9 / rate) if rate else 0
        smpl = struct.pack("<9I", 0, 0, period, 60, 0, 0, 0, 1, 0)
        smpl += struct.pack("<6I", 0, 0, loop[0], loop[1] - 1, 0, 0)
        body += b"smpl" + struct.pack("<I", len(smpl)) + smpl
    body += b"data" + struct.pack("<I", len(pcm16)) + pcm16
    if len(pcm16) & 1:
        body += b"\x00"
    with open(path, "wb") as f:
        f.write(b"RIFF" + struct.pack("<I", 4 + len(body)) + b"WAVE" + body)


# ---------------------------------------------------------------- graphics

def rgba(c):
    """RGB555 palette word -> (r, g, b, a); bit 15 = transparent (docs/ppu.md 4.1).
    Transparent entries are (0,0,0,0), as the emulator's harvest writes them."""
    if c is None or c & 0x8000:
        return (0, 0, 0, 0)
    r, g, b = (c >> 10) & 31, (c >> 5) & 31, c & 31
    return (r << 3 | r >> 2, g << 3 | g >> 2, b << 3 | b >> 2, 255)


_T4H = bytes(b >> 4 for b in range(256))
_T4L = bytes(b & 15 for b in range(256))
_T2 = [bytes((b >> s) & 3 for b in range(256)) for s in (6, 4, 2, 0)]


def unpack_pixels(raw, bpp, npix):
    """PPU pixel stream -> one byte per pixel.  The stream is the bytes of
    the words low byte first, each byte read from its top bit down
    (docs/ppu.md 3.2; src/ppu.c fetch_bits with pix_order 0).  The ROM file
    stores words little-endian, so the stream is the raw file bytes."""
    if bpp == 8:
        return bytearray(raw[:npix])
    if bpp == 4:
        out = bytearray(len(raw) * 2)
        out[0::2] = raw.translate(_T4H)
        out[1::2] = raw.translate(_T4L)
        return out[:npix]
    if bpp == 2:
        out = bytearray(len(raw) * 4)
        for k in range(4):
            out[k::4] = raw.translate(_T2[k])
        return out[:npix]
    # 6 bpp: 3 bytes -> 4 pixels
    n3 = len(raw) // 3
    b0, b1, b2 = raw[0:3 * n3:3], raw[1:3 * n3:3], raw[2:3 * n3:3]

    def orb(x, y):
        return (int.from_bytes(x, "big") | int.from_bytes(y, "big")).to_bytes(len(x), "big")
    p0 = b0.translate(bytes(b >> 2 for b in range(256)))
    p1 = orb(b0.translate(bytes((b & 3) << 4 for b in range(256))), b1.translate(_T4H))
    p2 = orb(b1.translate(bytes((b & 15) << 2 for b in range(256))), b2.translate(bytes(b >> 6 for b in range(256))))
    p3 = b2.translate(bytes(b & 63 for b in range(256)))
    out = bytearray(4 * n3)
    out[0::4], out[1::4], out[2::4], out[3::4] = p0, p1, p2, p3
    return out[:npix]


def pal_base(bpp, pal):
    """Palette index of pixel value 0 (docs/ppu.md 4.2)."""
    if bpp in (2, 4):
        return pal << 4
    if bpp == 6:
        return (pal >> 2) << 6
    return 0


def banks_used(bpp, pal):
    if bpp in (2, 4):
        return {pal}
    if bpp == 6:
        return set(range((pal >> 2) * 4, (pal >> 2) * 4 + 4))
    return set(range(16))


class GfxResource:
    """Graphics resource as read by ppu_init (bank 0 0x0A5154): a 12-word
    header of six 32-bit offsets, relative to the header."""
    NAMES = ("maps", "frames", "records", "spritechars", "palsets", "colours")

    def __init__(self, bank, a):
        self.b, self.a = bank, a
        self.off = [bank.u32(a + 2 * i) for i in range(6)]
        o = self.off
        self.t = {n: a + o[i] for i, n in enumerate(self.NAMES)}
        self.maps = []
        # a zero tilemap offset means the resource has no tilemaps (Ice Hockey's
        # 0x4A5000 in bank 3, which its code loads as a constant)
        for i in range((o[3] - o[0]) // 7 if o[0] else 0):
            e = bank.words(self.t["maps"] + 7 * i, 7)
            ch, mp = e[0] | e[1] << 16, e[2] | e[3] << 16
            if ch == 0 and mp == 0:
                break
            self.maps.append({"index": i, "chars": a + ch, "map": a + mp, "w": e[4], "h": e[5],
                              "attr": e[6], "entry": self.t["maps"] + 7 * i})
        nf = (o[2] - o[1]) // 2
        fw = bank.words(self.t["frames"], 2 * nf)
        self.frames = [(fw[2 * i], fw[2 * i + 1]) for i in range(nf)]
        self.nrec = (o[5] - o[2]) // 4
        ncol = o[4] - o[5]
        self.colours = bank.words(self.t["colours"], ncol)
        self.palsets = []                 # (word offset, [(dst, src), ...])
        p, off = self.t["palsets"], 0
        while off < 0x4000:
            c = bank.rd(p + off)
            if not 1 <= c <= 16:
                break
            prs = [(bank.rd(p + off + 1 + 2 * k), bank.rd(p + off + 2 + 2 * k)) for k in range(c)]
            if any(d & 15 or d >= 256 or s + 16 > ncol for d, s in prs):
                break
            self.palsets.append((off, prs))
            off += 1 + 2 * c

    @staticmethod
    def check(bank, a, no_maps_ok=False):
        """Strict header test: offsets inside the bank, tables in the order the
        ROM's resource builder writes them (maps < sprite chars < frames <
        records < colours < palette sets) and a valid first palette set.
        With no_maps_ok (for addresses the code loads as constants) the
        tilemap offset may be 0: a resource without tilemaps, whose sprite
        characters then start right after the 12-word header (0x40)."""
        if a < 0x8000 or a >= TOP:
            return False
        h = bank.words(a, 12)
        o = [h[2 * i] | h[2 * i + 1] << 16 for i in range(6)]
        no_maps = no_maps_ok and o[0] == 0 and o[3] == 0x40
        if any((x == 0 and not (no_maps and i == 0)) or x >= BANK_WORDS or a + x >= TOP
               for i, x in enumerate(o)):
            return False
        if not (o[0] < o[3] < o[1] < o[2] < o[5] < o[4]):
            return False
        if (o[2] - o[1]) & 1 or (o[3] - o[0] < 7 and not no_maps):
            return False
        c = bank.rd(a + o[4])
        if not 1 <= c <= 16:
            return False
        ncol = o[4] - o[5]
        for k in range(c):
            d, s = bank.rd(a + o[4] + 1 + 2 * k), bank.rd(a + o[4] + 2 + 2 * k)
            if d & 15 or d >= 256 or s + 16 > ncol:
                return False
        if no_maps:
            return True
        e = bank.words(a + o[0], 7)
        if (e[0] | e[1] << 16) >= o[0] or (e[2] | e[3] << 16) >= o[0]:
            return False
        return True

    def set_banks(self, k):
        return {d >> 4: s for d, s in self.palsets[k][1]}

    def palette(self, need, prefer=()):
        """256-entry RGBA palette, the palette sets used (as word offsets, the
        number load_palette_set takes) and the needed banks no set writes.
        For each bank the first set in `prefer` (set indices) that writes it
        wins, then the first set of the table that does."""
        pal = [(0, 0, 0, 0)] * 256
        used = {}
        if isinstance(prefer, int):
            prefer = [prefer]
        order = [k for k in prefer if k is not None]
        order += [k for k in range(len(self.palsets)) if k not in order]
        for bk in range(16):
            for k in order:
                sb = self.set_banks(k)
                if bk in sb:
                    s = sb[bk]
                    for i in range(16):
                        pal[bk * 16 + i] = rgba(self.colours[s + i])
                    if bk in need:
                        used[bk] = k
                    break
        sets = ["%02X" % self.palsets[k][0] for k in sorted(set(used.values()))]
        missing = sorted(need - set(used))
        return pal, sets, missing

    def palette_options(self, need):
        """Palette sets that write at least one of the needed banks."""
        return [k for k in range(len(self.palsets)) if need & set(self.set_banks(k))]


def char_pixels(bank, addr, w, h, bpp, cache):
    key = (addr, w, h, bpp)
    r = cache.get(key)
    if r is None:
        r = unpack_pixels(bank.bytes_at(addr, (w * h * bpp + 7) // 8), bpp, w * h)
        if len(r) < w * h:
            r = r + bytearray(w * h - len(r))
        cache[key] = r
    return r


def render_map(bank, m, cache):
    attr = m["attr"]
    bpp = 2 + 2 * (attr & 3)
    tw, th = 8 << ((attr >> 4) & 3), 8 << ((attr >> 6) & 3)
    flip, palb = (attr >> 2) & 3, (attr >> 8) & 15
    W, H = m["w"], m["h"]
    cols, rows = max(1, W // tw), max(1, H // th)
    W, H = cols * tw, rows * th
    nums = bank.words(m["map"], cols * rows)
    csize = tw * th * bpp // 16
    base = pal_base(bpp, palb)
    img = bytearray(W * H)
    shift = shift_table(base)
    for t, num in enumerate(nums):
        px = char_pixels(bank, m["chars"] + num * csize, tw, th, bpp, cache)
        if flip:
            px = flip_tile(px, tw, th, flip)
        if base:
            px = px.translate(shift)
        x0, y0 = (t % cols) * tw, (t // cols) * th
        for y in range(th):
            o = (y0 + y) * W + x0
            img[o:o + tw] = px[y * tw:(y + 1) * tw]
    return W, H, img, nums, (tw, th, bpp, palb, flip)


def flip_tile(px, w, h, flip):
    rows = [px[y * w:(y + 1) * w] for y in range(h)]
    if flip & 1:
        rows = [r[::-1] for r in rows]
    if flip & 2:
        rows = rows[::-1]
    return bytearray(b"".join(rows))


def frame_records(bank, src, n):
    recs = []
    for i in range(n):
        num, x, y, a0 = bank.words(src + 4 * i, 4)
        if not num:
            continue
        x = x - 0x10000 if x & 0x8000 else x
        y = y - 0x10000 if y & 0x8000 else y
        recs.append((num, x, y, a0))
    return recs


def frame_need(recs):
    need = set()
    for _, _, _, a0 in recs:
        need |= banks_used(2 + 2 * (a0 & 3), (a0 >> 8) & 15)
    return need


def compose_frame(bank, res, recs, pal, cache):
    """Meta-sprite: 4-word sprite records {char, x, y, attr0} composed with
    their own offsets in top-left coordinate mode (ppu_init sets COORD_SEL =
    1), drawn depth by depth, later records in front, transparent pixels
    (palette bit 15) leaving what is below.  Same rule as the emulator's
    meta_emit (src/ppu.c).  Returns (W, H, indices, origin) or None."""
    x0 = min(r[1] for r in recs)
    y0 = min(r[2] for r in recs)
    x1 = max(r[1] + (8 << ((r[3] >> 4) & 3)) for r in recs)
    y1 = max(r[2] + (8 << ((r[3] >> 6) & 3)) for r in recs)
    W, H = x1 - x0, y1 - y0
    if W <= 0 or H <= 0 or W > 1024 or H > 1024:
        return None
    clear = next((i for i, p in enumerate(pal) if p[3] == 0), 0)
    img = bytearray([clear]) * (W * H)
    opq = bytes(0xFF if p[3] else 0 for p in pal)        # index -> opaque mask
    seg = res.t["spritechars"]
    for d in range(4):
        for num, x, y, a0 in recs:
            if (a0 >> 12) & 3 != d:
                continue
            bpp, palb, flip = 2 + 2 * (a0 & 3), (a0 >> 8) & 15, (a0 >> 2) & 3
            w, h = 8 << ((a0 >> 4) & 3), 8 << ((a0 >> 6) & 3)
            px = char_pixels(bank, seg + num * (w * h * bpp // 16), w, h, bpp, cache)
            if flip:
                px = flip_tile(px, w, h, flip)
            px = px.translate(shift_table(pal_base(bpp, palb)))
            mask = px.translate(opq)
            for yy in range(h):
                o = (y - y0 + yy) * W + (x - x0)
                row, m = px[yy * w:(yy + 1) * w], mask[yy * w:(yy + 1) * w]
                if not any(m):
                    continue
                old = img[o:o + w]
                mi = int.from_bytes(m, "big")
                v = (int.from_bytes(row, "big") & mi) | (int.from_bytes(old, "big") & ~mi)
                img[o:o + w] = v.to_bytes(w, "big")
    return W, H, img, (-x0, -y0)


_SHIFT = {}


def shift_table(base):
    t = _SHIFT.get(base)
    if t is None:
        t = _SHIFT[base] = bytes((v + base) & 0xFF for v in range(256))
    return t


# ---------------------------------------------------------------- sound

MAGIC = [0x5053, 0x3246, 0x4C41, 0x0050]          # "SPF2ALP\0"

IMA_STEP = [
    7, 8, 9, 10, 11, 12, 13, 14, 16, 17, 19, 21, 23, 25, 28, 31, 34, 37, 41, 45,
    50, 55, 60, 66, 73, 80, 88, 97, 107, 118, 130, 143, 157, 173, 190, 209, 230,
    253, 279, 307, 337, 371, 408, 449, 494, 544, 598, 658, 724, 796, 876, 963,
    1060, 1166, 1282, 1411, 1552, 1707, 1878, 2066, 2272, 2499, 2749, 3024, 3327,
    3660, 4026, 4428, 4871, 5358, 5894, 6484, 7132, 7845, 8630, 9493, 10442,
    11487, 12635, 13899, 15289, 16818, 18500, 20350, 22385, 24623, 27086, 29794,
    32767]
IMA_INDEX = [-1, -1, -1, -1, 2, 4, 6, 8]
MAX_SAMPLES = 1 << 22


def adpcm_decode(bank, pos, pred):
    """Plain ADPCM as src/spu.c decodes it (docs/spu.md 2.7): IMA steps,
    four codes per word low nibble first, step index 0 at the start, the
    predictor from the word before the data; ends at a 0xFFFF word.
    Returns (int16 list, address of the end word or None)."""
    out, idx = [], 0
    step_t, idx_t = IMA_STEP, IMA_INDEX
    i0 = bank.fw(pos)
    w = bank.w
    lim = min(BANK_WORDS, i0 + MAX_SAMPLES // 4)
    i = i0
    while i < lim:
        word = w[i]
        if word == 0xFFFF:
            return out, pos + (i - i0)
        for sh in (0, 4, 8, 12):
            code = (word >> sh) & 15
            step = step_t[idx]
            diff = step >> 3
            if code & 1:
                diff += step >> 2
            if code & 2:
                diff += step >> 1
            if code & 4:
                diff += step
            pred = pred - diff if code & 8 else pred + diff
            if pred > 32767:
                pred = 32767
            elif pred < -32768:
                pred = -32768
            idx += idx_t[code & 7]
            if idx < 0:
                idx = 0
            elif idx > 88:
                idx = 88
            out.append(pred)
        i += 1
    return out, None


def pcm_decode(bank, pos, sixteen):
    """8-bit PCM (two samples per word, low byte first, 0x80 = 0, 0xFF ends)
    or 16-bit PCM (offset binary, 0xFFFF ends), scaled as src/spu.c does:
    (byte - 0x80) << 8 and word - 0x8000.  Returns (pcm16 bytes, nsamples,
    address of the word holding the end code or None)."""
    i0 = bank.fw(pos) * 2
    raw = bank.raw
    lim = min(len(raw), i0 + MAX_SAMPLES * (2 if sixteen else 1))
    if sixteen:
        j = i0
        while True:
            j = raw.find(b"\xff\xff", j, lim)
            if j < 0 or not (j - i0) & 1:
                break
            j += 1
        end = j if j >= 0 else lim
        data = bytearray(raw[i0:end])
        data[1::2] = bytes(data[1::2]).translate(bytes(b ^ 0x80 for b in range(256)))
        return bytes(data), len(data) // 2, (pos + (end - i0) // 2) if j >= 0 else None
    j = raw.find(b"\xff", i0, lim)
    end = j if j >= 0 else lim
    body = raw[i0:end]
    data = bytearray(2 * len(body))
    data[1::2] = body.translate(bytes(b ^ 0x80 for b in range(256)))
    return bytes(data), len(body), (pos + (end - i0) // 2) if j >= 0 else None


def i16_bytes(vals):
    return array.array("h", vals).tobytes() if sys.byteorder == "little" else \
        b"".join(struct.pack("<h", v) for v in vals)


class Sample:
    """A 20-word sample header (spu_load_sample_header) and its data."""

    def __init__(self, bank, a):
        self.a = a
        h = bank.words(a, 20)
        self.ok = h[:4] == MAGIC
        self.rate = h[8] | h[9] << 16
        self.size = h[10] | h[11] << 16          # bytes, header included (inferred)
        self.loop_off = h[12] | h[13] << 16      # words from the header
        self.env_off = h[14] | h[15] << 16       # words from the header
        self.flags = h[16] & 0xFF
        self.root = h[16] >> 8
        self.h17, self.h18, self.h19 = h[17], h[18], h[19]

    def fmt(self):
        if self.flags & 0x40:
            return "ADPCM36" if self.flags & 0x80 else "ADPCM"
        return "PCM16" if self.flags & 0x10 else "PCM8"

    def decode(self, bank, looping):
        """Decode as the driver programs the channel.  One-shot (sfx, drums):
        ToneMode 01, play to the end code.  Instrument (looping): ToneMode 10,
        on the end code jump to the loop address; ADPCM then turns into PCM
        (8- or 16-bit by flag bit 4).  Returns (pcm16, loop) with loop =
        (start, end) in samples, or (None, None) for ADPCM36."""
        f = self.fmt()
        if f == "ADPCM36":
            return None, None, "ADPCM36 not decoded (format unknown, docs/spu.md 2.7)"
        wave = self.a + 0x14
        note = ""
        if f == "ADPCM":
            pred = bank.rd(wave) - 0x8000
            vals, end = adpcm_decode(bank, wave + 1, pred)
            first = i16_bytes(vals)
            n1 = len(vals)
            if end is None:
                note = "no end code"
            sixteen_loop = bool(self.flags & 0x10) and looping
        else:
            first, n1, end = pcm_decode(bank, wave, f == "PCM16")
            if end is None:
                note = "no end code"
            sixteen_loop = f == "PCM16"
        if not looping:
            return first, None, note
        lp = self.a + self.loop_off
        spw = 1 if sixteen_loop else 2
        if f != "ADPCM" and wave <= lp and (end is None or lp < end):
            return first, ((lp - wave) * spw, n1), note        # loop inside the data
        second, n2, _ = pcm_decode(bank, lp, sixteen_loop)
        if n2 == 0:
            return first, None, (note + " empty loop").strip()
        return first + second, (n1, n1 + n2), note


class SoundLib:
    """Sound library as read by resource_init (bank 0 0x09E09B): a directory
    of three 8-word entries {type, count, table offset, data offset} (32-bit
    values, byte offsets from the library start): type 0 = music sequences,
    1 = sound effects, 2 = the instrument bank."""

    def __init__(self, bank, a):
        self.b, self.a = bank, a
        e = [[bank.u32(a + 8 * k + 2 * j) for j in range(4)] for k in range(3)]
        self.dir = e

        def table(k):
            t, n = a + e[k][2] // 2, e[k][1]
            return [(bank.u32(t + 4 * i), bank.u32(t + 4 * i + 2)) for i in range(n)]
        self.songs_t = a + e[0][2] // 2
        self.music_data = a + e[0][3] // 2
        self.songs = [(self.music_data + off // 2, sz) for off, sz in table(0)]
        self.sfx_t = a + e[1][2] // 2
        self.sfx_data = a + e[1][3] // 2
        self.sfx = [(self.sfx_data + off // 2, sz) for off, sz in table(1)]
        self.inst_dir = a + e[2][2] // 2
        D = a + e[2][3] // 2
        self.inst_data = D
        t2 = table(2)
        self.inst_tables = [(D + off // 2, sz) for off, sz in t2]
        if len(t2) >= 5:
            (pa, pn), (ka, kn), (ca, cn), (da, dn), (ea, _) = self.inst_tables[:5]
            self.prog_first = bank.words(pa, pn // 2)          # program -> first sample
            self.keys = bank.words(ka, kn // 2)                # per sample: root << 8 | top key
            self.samples_base = ea
            self.inst = [ea + bank.u32(ca + 2 * i) for i in range(cn // 4)]
            self.drums = [ea + bank.u32(da + 2 * i) for i in range(dn // 4)]
        else:
            self.prog_first, self.keys, self.inst, self.drums, self.samples_base = [], [], [], [], None

    @staticmethod
    def check(bank, a):
        h = bank.words(a, 24)
        e = [[h[8 * k + 2 * j] | h[8 * k + 2 * j + 1] << 16 for j in range(4)] for k in range(3)]
        return ([x[0] for x in e] == [0, 1, 2] and e[0][2] == 0x30
                and e[1][2] == e[0][2] + 8 * e[0][1] and e[2][2] == e[1][2] + 8 * e[1][1]
                and e[0][3] == e[2][2] + 8 * e[2][1])

    def sample_for(self, prog, note):
        """Note-on sample choice of spu_music_note_on (bank 0 0x084837): from
        the program's first sample, the first whose top key >= note.  Past the
        last one the driver ends on index first[prog + 1]."""
        if prog + 1 >= len(self.prog_first):
            return None
        i, end = self.prog_first[prog], self.prog_first[prog + 1]
        while i < end and i < len(self.keys) and note > (self.keys[i] & 0xFF):
            i += 1
        return i

    def parse_song(self, k):
        """Event stream read by spu_beat_handler (bank 0 0x08467A); one word
        per event plus operands, the type in bits 15:12."""
        start, size = self.songs[k]
        b = self.b
        p, end = start, start + size // 2
        prog = collections.defaultdict(int)
        tempo, notes, drums, ended, nev = None, collections.Counter(), collections.Counter(), False, 0
        tracks = collections.defaultdict(set)
        while p < end:
            w = b.rd(p)
            t = w >> 12
            p += 1
            nev += 1
            if t == 0 or t >= 9:                       # note: track, note<<8|vel, length
                tr, nv = w & 15, b.rd(p)
                p += 2
                key = (nv >> 8) & 0x7F
                if tr == 9:
                    drums[key] += 1
                else:
                    notes[(prog[tr], key)] += 1
                    tracks[tr].add(prog[tr])
            elif t == 1:                               # delay (11 or 14 bits)
                if w & 0x800:
                    p += 1
            elif t in (2, 3):                          # pitch bend / controller
                p += 1
            elif t == 4:                               # program change
                prog[(w >> 8) & 15] = w & 0x7F
            elif t == 5:                               # tempo
                if tempo is None:
                    tempo = w & 0xFF
            elif t == 6:                               # end of song
                ended = True
                break
            else:                                      # 7/8: skipped block
                p += 1 + (w & 0x7F)
        inst = collections.Counter()
        for (pg, key), c in notes.items():
            s = self.sample_for(pg, key)
            if s is not None:
                inst[s] += c
        return {"events": nev, "tempo": tempo, "ended": ended,
                "tracks": {tr: sorted(v) for tr, v in sorted(tracks.items())},
                "inst": inst, "drums": drums}


# ---------------------------------------------------------------- game list


def load_games():
    names = {}
    p = os.path.join(REPO, "docs", "game-list.csv")
    if os.path.exists(p):
        with open(p) as f:
            for r in csv.DictReader(f):
                try:
                    names.setdefault(int(r["catalog"]), r["name"])
                except (KeyError, ValueError):
                    pass
    return names


def game_name(names, c):
    if c in names:
        return names[c]
    if c >= 100 and c % 100 in names and c < 600:
        return "%s (settings/twin %d)" % (names[c % 100], c)
    return {0: "menu", 1: "menu", 2: "menu", 3: "menu"}.get(c, "")


# ---------------------------------------------------------------- dumper


class Dumper:
    def __init__(self, args):
        self.args = args
        self.names = load_games()
        self.stats = collections.OrderedDict()

    def log(self, *a):
        if not self.args.quiet:
            print(*a, file=sys.stderr)

    def run_bank(self, raw, n):
        t0 = time.time()
        bank = Bank(raw, n)
        sp = os.path.join(self.args.syms, "bank%d.sym" % n) if self.args.syms else None
        syms = Symbols(sp, menu_screens=(n == 0))
        code = Code(bank, syms)
        self.log("bank %d: %d routines traced (%.1fs)" % (n, len(code.funcs), time.time() - t0))

        # game owners and what each reaches
        owners = {}
        for e, cats in syms.owner.items():
            if e in code.funcs:
                owners[e] = (cats, code.reach(e))
        func_games = collections.defaultdict(set)
        for e, (cats, r) in owners.items():
            for f in r:
                func_games[f].update(cats)

        # resources: code constants, then scans
        gfx, snd = collections.OrderedDict(), collections.OrderedDict()
        for e, site, v in code.const_pairs():
            for kind, store, chk in (("gfx", gfx, lambda b, x: GfxResource.check(b, x, True)),
                                     ("snd", snd, SoundLib.check)):
                if v in store or chk(bank, v):
                    store.setdefault(v, []).append((site, e))
        seen = {bank.fw(x) for x in gfx}
        for a in range(0x20000, TOP, 0x40):              # aligned graphics headers
            if bank.fw(a) not in seen and bank.rd(a + 1) < 0x80 and GfxResource.check(bank, a):
                gfx[a] = []
        for m in re.finditer(rb"\x00\x00\x00\x00..\x00\x00\x30\x00\x00\x00", raw, re.S):
            if m.start() & 1:
                continue
            w = m.start() // 2
            if w < 0x8000:
                continue
            a = w + 0x20000 if w >= 0x20000 else w
            if any(bank.fw(x) == w for x in snd):        # already found via an alias
                continue
            if SoundLib.check(bank, a):
                snd[a] = []

        def refs_info(refs):
            out, games = [], set()
            for site, e in refs:
                g = sorted(func_games.get(e, ()))
                games.update(g)
                out.append({"site": "%06X" % site, "routine": code.name_of(e), "games": g})
            return out, sorted(games)

        # --game: keep only what the game's code reaches
        want = self.args.game
        if want is not None:
            gfx = collections.OrderedDict((a, r) for a, r in gfx.items()
                                          if want in refs_info(r)[1])
            snd = collections.OrderedDict((a, r) for a, r in snd.items()
                                          if want in refs_info(r)[1] or (not r and len(snd) == 1))
            if not gfx and not snd:
                return
        out = os.path.join(self.args.out, "bank%d" % n)
        os.makedirs(out, exist_ok=True)

        # sound ids the game code passes as constants
        sym_call = {}
        for nm in ("sound_play_sfx", "sound_play_sfx_ex", "sound_play_music"):
            a = syms.addr_of(nm)
            if a is not None:
                for e, site, v in code.first_arg_consts(a):
                    sym_call.setdefault(nm, []).append((e, site, v))
        # palette sets the code loads (load_palette_set(index), palette_load(index, slot))
        pal_calls = []
        for nm in ("load_palette_set", "load_palette_set2", "load_palette_set3", "palette_load"):
            a = syms.addr_of(nm)
            if a is not None:
                pal_calls += code.first_arg_consts(a)
        pal_calls.sort(key=lambda t: t[1])
        sfx_games = collections.defaultdict(set)
        song_games = collections.defaultdict(set)
        for nm, lst in sym_call.items():
            for e, site, v in lst:
                g = func_games.get(e, set())
                (song_games if nm == "sound_play_music" else sfx_games)[v].update(g if g else {None})

        manifest = {"bank": n, "tool": "tools/dump_assets.py", "graphics": [], "sound": [],
                    "games": {}}
        gcsv = open(os.path.join(out, "graphics.csv"), "w", newline="")
        gw = csv.writer(gcsv)
        gw.writerow(["kind", "file", "resource", "address", "index", "width", "height", "bpp",
                     "palette_bank", "palette_sets", "missing_banks", "detail", "games"])
        scsv = open(os.path.join(out, "sound.csv"), "w", newline="")
        sw = csv.writer(scsv)
        sw.writerow(["kind", "file", "library", "bank", "address", "format", "rate", "root_note",
                     "samples", "loop_start", "loop_end", "envelope", "referenced_by", "games", "note"])
        songf = open(os.path.join(out, "songs.csv"), "w", newline="")
        songw = csv.writer(songf)
        songw.writerow(["library", "song", "address", "bytes", "events", "tempo", "ends",
                        "track_programs", "instrument_samples", "drum_samples", "games"])
        st = {"gfx_resources": 0, "maps": 0, "tilesheets": 0, "frames": 0, "sprites": 0,
              "palettes": 0, "sound_libraries": 0, "sfx": 0, "instrument_samples": 0,
              "drum_samples": 0, "songs": 0}

        for a, refs in gfx.items():
            info, games = refs_info(refs)
            if want is not None:
                games = [want]
            # sets loaded by the routines that open this resource, then by
            # routines used only by the games that use it (inferred link)
            mine = {e for _, e in refs}
            gset = set(games)
            loaded = [v for e, _, v in pal_calls if e in mine]
            loaded += [v for e, _, v in pal_calls
                       if e not in mine and func_games.get(e) and func_games[e] <= gset]
            ent = self.dump_gfx(bank, a, out, gw, games, st, list(dict.fromkeys(loaded)))
            ent["referenced_by"] = info
            ent["games"] = games
            manifest["graphics"].append(ent)
        for a, refs in snd.items():
            info, games = refs_info(refs)
            ent = self.dump_snd(bank, a, out, sw, songw, games, st, sfx_games, song_games, want)
            ent["referenced_by"] = info
            ent["games"] = games
            manifest["sound"].append(ent)
        gcsv.close()
        scsv.close()
        songf.close()

        # per-game view
        allg = set()
        for e in manifest["graphics"] + manifest["sound"]:
            allg.update(e["games"])
        for e, (cats, _) in owners.items():
            for c in cats:
                if want is not None and c != want:
                    continue
                d = manifest["games"].setdefault(str(c), {"name": game_name(self.names, c),
                                                         "handler": code.name_of(e), "graphics": [],
                                                         "sound_libraries": [], "sfx": [], "songs": []})
                d["graphics"] = ["%06X" % r["address_int"] for r in manifest["graphics"] if c in r["games"]]
                d["sound_libraries"] = ["%06X" % r["address_int"] for r in manifest["sound"] if c in r["games"]]
                d["sfx"] = sorted(v for v, gs in sfx_games.items() if c in gs)
                d["songs"] = sorted(v for v, gs in song_games.items() if c in gs)
        for r in manifest["graphics"] + manifest["sound"]:
            r.pop("address_int", None)
        with open(os.path.join(out, "manifest.json"), "w") as f:
            json.dump(manifest, f, indent=1, sort_keys=False)
        self.stats[n] = st
        self.log("bank %d: %s (%.1fs)" % (n, ", ".join("%s %d" % kv for kv in st.items()), time.time() - t0))

    # ---------------------------------------------------------------- graphics

    def dump_gfx(self, bank, a, out, gw, games, st, loaded=()):
        args = self.args
        res = GfxResource(bank, a)
        by_off = {off: k for k, (off, _) in enumerate(res.palsets)}
        pref = [by_off[v] for v in loaded if v in by_off]
        tag = "gfx_%06X" % a
        d = os.path.join(out, tag)
        for sub in ("maps", "tiles", "frames", "palettes") + (() if args.no_sprites else ("sprites",)):
            os.makedirs(os.path.join(d, sub), exist_ok=True)
        gs = " ".join(str(g) for g in games)
        cache = {}
        st["gfx_resources"] += 1
        ent = {"address": "%06X" % a, "address_int": a, "directory": "%s/" % tag,
               "tables": {k: "%06X" % v for k, v in res.t.items()},
               "maps": len(res.maps), "frames": len(res.frames), "sprite_records": res.nrec,
               "palette_sets": len(res.palsets), "colours": len(res.colours),
               "code_loaded_sets": ["%02X" % res.palsets[k][0] for k in pref]}

        # palette sets
        for k, (off, prs) in enumerate(res.palsets):
            pal = [(0, 0, 0, 0)] * 256
            for dst, src in prs:
                for i in range(16):
                    pal[dst + i] = rgba(res.colours[src + i])
            img = bytearray(128 * 128)
            for y in range(128):
                for x in range(128):
                    img[y * 128 + x] = (y // 8) * 16 + x // 8
            fn = "%s/palettes/set%02X_%06X.png" % (tag, off, res.t["palsets"] + off)
            write_png(os.path.join(out, fn), 128, 128, img, pal)
            gw.writerow(["palette", fn, "%06X" % a, "%06X" % (res.t["palsets"] + off), "%02X" % off, 16, 16, "",
                         " ".join("%X" % (dst >> 4) for dst, _ in prs), "", "",
                         "pairs " + " ".join("%02X<-%06X" % (dst, res.t["colours"] + src) for dst, src in prs), gs])
            st["palettes"] += 1

        # tilemaps and their character sheets
        sheets = {}
        for m in res.maps:
            W, H, img, nums, (tw, th, bpp, palb, flip) = render_map(bank, m, cache)
            need = banks_used(bpp, palb)
            options = [None] + (res.palette_options(need) if args.all_palettes else [])
            for j, pk in enumerate(options):
                pal, sets, missing = res.palette(need, [pk] + pref)
                suf = "" if pk is None else "_set%02X" % res.palsets[pk][0]
                fn = "%s/maps/map%02d_%06X_%dx%d%s.png" % (tag, m["index"], m["map"], W, H, suf)
                write_png(os.path.join(out, fn), W, H, img, pal)
                gw.writerow(["map", fn, "%06X" % a, "%06X" % m["map"], m["index"], W, H, bpp, "%X" % palb,
                             " ".join(map(str, sets)), " ".join("%X" % x for x in missing),
                             "chars %06X tile %dx%d attr %04X entry %06X" % (m["chars"], tw, th, m["attr"], m["entry"]), gs])
                st["maps"] += 1
            key = (m["chars"], tw, th, bpp, palb)
            sheets.setdefault(key, set()).update(nums)
        for (chars, tw, th, bpp, palb), used in sheets.items():
            top = max(used) + 1
            cols = 16
            rows = (top + cols - 1) // cols
            W, H = cols * tw, rows * th
            img = bytearray(W * H)
            base = pal_base(bpp, palb)
            csize = tw * th * bpp // 16
            shift = shift_table(base)
            for num in range(top):
                px = char_pixels(bank, chars + num * csize, tw, th, bpp, cache).translate(shift)
                x0, y0 = (num % cols) * tw, (num // cols) * th
                for y in range(th):
                    o = (y0 + y) * W + x0
                    img[o:o + tw] = px[y * tw:(y + 1) * tw]
            pal, sets, missing = res.palette(banks_used(bpp, palb), pref)
            fn = "%s/tiles/chars_%06X_%dx%d_%dbpp_p%X.png" % (tag, chars, tw, th, bpp, palb)
            write_png(os.path.join(out, fn), W, H, img, pal)
            gw.writerow(["tiles", fn, "%06X" % a, "%06X" % chars, top, W, H, bpp, "%X" % palb,
                         " ".join(map(str, sets)), " ".join("%X" % x for x in missing),
                         "%d characters %dx%d, %d used by the maps" % (top, tw, th, len(used)), gs])
            st["tilesheets"] += 1

        # meta-sprite frames and sprite characters
        done_src = {}
        seg = res.t["spritechars"]
        sprites = {}
        for i, (first, cnt) in enumerate(res.frames):
            if not cnt or first + cnt > res.nrec:
                continue
            src = res.t["records"] + 4 * first
            if src in done_src:
                done_src[src].append(i)
                continue
            done_src[src] = [i]
            for k in range(cnt):
                num, _, _, a0 = bank.words(src + 4 * k, 4)
                if num:
                    bpp, w, h = 2 + 2 * (a0 & 3), 8 << ((a0 >> 4) & 3), 8 << ((a0 >> 6) & 3)
                    sprites.setdefault((seg + num * (w * h * bpp // 16), w, h, bpp, (a0 >> 8) & 15), i)
        for src, idxs in done_src.items():
            cnt = res.frames[idxs[0]][1]
            recs = frame_records(bank, src, cnt)
            if not recs:
                continue
            need = frame_need(recs)
            options = [None] + (res.palette_options(need) if args.all_palettes else [])
            for j, pk in enumerate(options):
                pal, sets, missing = res.palette(need, [pk] + pref)
                r = compose_frame(bank, res, recs, pal, cache)
                if not r:
                    break
                W, H, img, origin = r
                suf = "" if pk is None else "_set%02X" % res.palsets[pk][0]
                fn = "%s/frames/b%d_%06X_n%d%s.png" % (tag, bank.n, src, cnt, suf)
                write_png(os.path.join(out, fn), W, H, img, pal)
                gw.writerow(["frame", fn, "%06X" % a, "%06X" % src, " ".join(map(str, idxs)), W, H, "",
                             "", " ".join(map(str, sets)), " ".join("%X" % x for x in missing),
                             "%d records, origin %d:%d (top-left mode)" % (cnt, origin[0], origin[1]), gs])
                st["frames"] += 1
        if not args.no_sprites:
            for (base, w, h, bpp, palb), fi in sorted(sprites.items()):
                img = char_pixels(bank, base, w, h, bpp, cache).translate(shift_table(pal_base(bpp, palb)))
                pal, sets, missing = res.palette(banks_used(bpp, palb), pref)
                fn = "%s/sprites/b%d_%06X_%dx%d_%dbpp_p%X.png" % (tag, bank.n, base, w, h, bpp, palb)
                write_png(os.path.join(out, fn), w, h, img, pal)
                gw.writerow(["sprite", fn, "%06X" % a, "%06X" % base, fi, w, h, bpp, "%X" % palb,
                             " ".join(map(str, sets)), " ".join("%X" % x for x in missing),
                             "char %d of segment %06X" % ((base - seg) // (w * h * bpp // 16), seg), gs])
                st["sprites"] += 1
        return ent

    # ---------------------------------------------------------------- sound

    def dump_snd(self, bank, a, out, sw, songw, games, st, sfx_games, song_games, want):
        lib = SoundLib(bank, a)
        tag = "snd_%06X" % a
        d = os.path.join(out, tag)
        for sub in ("sfx", "inst", "drums"):
            os.makedirs(os.path.join(d, sub), exist_ok=True)
        st["sound_libraries"] += 1
        gs = " ".join(str(g) for g in games)
        ent = {"address": "%06X" % a, "address_int": a, "directory": "%s/" % tag,
               "songs_table": "%06X" % lib.songs_t, "music_data": "%06X" % lib.music_data,
               "sfx_table": "%06X" % lib.sfx_t, "sfx_data": "%06X" % lib.sfx_data,
               "instrument_tables": ["%06X" % t for t, _ in lib.inst_tables],
               "songs": len(lib.songs), "sfx": len(lib.sfx), "programs": max(0, len(lib.prog_first) - 1),
               "instrument_samples": len(lib.inst), "drum_samples": len(lib.drums)}

        def gl(gset):
            return " ".join(str(g) for g in sorted(x for x in gset if x is not None))

        # songs first: they tell which instrument samples are used where
        inst_refs = collections.defaultdict(list)
        drum_refs = collections.defaultdict(list)
        sel_song = None
        if want is not None and any(want in g for g in song_games.values()):
            sel_song = {k for k, g in song_games.items() if want in g}
        used_inst, used_drum = set(), set()
        for k, (sa, sz) in enumerate(lib.songs):
            if sel_song is not None and k not in sel_song:
                continue
            s = lib.parse_song(k)
            used_inst.update(s["inst"])
            used_drum.update(s["drums"])
            for i in s["inst"]:
                inst_refs[i].append(k)
            for i in s["drums"]:
                drum_refs[i].append(k)
            songw.writerow(["%06X" % a, k, "%06X" % sa, sz, s["events"], s["tempo"], int(s["ended"]),
                            " ".join("%d:%s" % (tr, "/".join(map(str, p))) for tr, p in s["tracks"].items()),
                            " ".join(str(i) for i in sorted(s["inst"])),
                            " ".join(str(i) for i in sorted(s["drums"])), gl(song_games.get(k, ()))])
            st["songs"] += 1

        def emit(kind, idx, ha, looping, refs, gset, sub):
            smp = Sample(bank, ha)
            if not smp.ok:
                sw.writerow([kind, "", "%06X" % a, bank.n, "%06X" % ha, "?", "", "", "", "", "", "",
                             refs, gl(gset), "no SPF2ALP header"])
                return
            pcm, loop, note = smp.decode(bank, looping)
            fn = "%s/%s/%s%03d_%06X.wav" % (tag, sub, kind, idx, ha)
            if pcm is None:
                fn = ""
            else:
                write_wav(os.path.join(out, fn), smp.rate or 8000, pcm, loop)
            fmt = smp.fmt() + ("+PCM16 loop" if smp.fmt() == "ADPCM" and looping and smp.flags & 0x10 else
                               "+PCM8 loop" if smp.fmt() == "ADPCM" and looping else "")
            sw.writerow([kind, fn, "%06X" % a, bank.n, "%06X" % ha, fmt, smp.rate, smp.root,
                         len(pcm) // 2 if pcm else "", loop[0] if loop else "", loop[1] if loop else "",
                         "%06X" % (ha + smp.env_off) if looping else "", refs, gl(gset), note])
            st[{"sfx": "sfx", "inst": "instrument_samples", "drum": "drum_samples"}[kind]] += 1

        sel_sfx = None
        if want is not None and sfx_games:
            sel_sfx = {v for v, g in sfx_games.items() if want in g}
        for k, (ha, sz) in enumerate(lib.sfx):
            if sel_sfx is not None and k not in sel_sfx:
                continue
            emit("sfx", k, ha, False, "sfx table %06X entry %d (sound_play_sfx id %d)" % (lib.sfx_t, k, k),
                 sfx_games.get(k, ()), "sfx")
        progs = collections.defaultdict(list)
        for p in range(len(lib.prog_first) - 1):
            for i in range(lib.prog_first[p], lib.prog_first[p + 1]):
                progs[i].append(p)
        for i, ha in enumerate(lib.inst):
            if sel_song is not None and i not in used_inst:
                continue
            key = lib.keys[i] if i < len(lib.keys) else 0
            r = "program %s keys <=%d; songs %s" % ("/".join(map(str, progs.get(i, []))) or "-", key & 0xFF,
                                                    " ".join(map(str, inst_refs.get(i, []))) or "-")
            gset = set()
            for sg in inst_refs.get(i, []):
                gset |= song_games.get(sg, set())
            emit("inst", i, ha, True, r, gset, "inst")
        for i, ha in enumerate(lib.drums):
            if sel_song is not None and i not in used_drum:
                continue
            r = "drum note %d; songs %s" % (i, " ".join(map(str, drum_refs.get(i, []))) or "-")
            gset = set()
            for sg in drum_refs.get(i, []):
                gset |= song_games.get(sg, set())
            emit("drum", i, ha, False, r, gset, "drums")
        return ent


def main():
    ap = argparse.ArgumentParser(description="Static BYOR asset dumper (see the docstring).")
    ap.add_argument("--rom", required=True, help="your own 128 MiB flash dump")
    ap.add_argument("--out", required=True, help="output directory (outside the repository)")
    ap.add_argument("--bank", type=int, action="append", help="bank 0-7 (repeatable; default all)")
    ap.add_argument("--game", type=int, help="catalog number: only the assets its code reaches")
    ap.add_argument("--syms", default=os.path.join(REPO, "symbols"), help="symbol directory")
    ap.add_argument("--all-palettes", action="store_true",
                    help="also write maps and frames with every other matching palette set")
    ap.add_argument("--no-sprites", action="store_true", help="skip the single sprite characters")
    ap.add_argument("--quiet", action="store_true")
    args = ap.parse_args()

    out = os.path.realpath(args.out)
    if out == REPO or out.startswith(REPO + os.sep):
        sys.exit("refusing to write into the repository (%s): ROM-derived files stay outside it" % REPO)
    args.out = out
    if os.path.getsize(args.rom) != ROM_BYTES:
        print("warning: %s is not %d bytes" % (args.rom, ROM_BYTES), file=sys.stderr)
    banks = sorted(set(args.bank)) if args.bank else list(range(8))
    if args.game is not None and not args.bank:
        p = os.path.join(REPO, "docs", "game-list.csv")
        gb = set()
        if os.path.exists(p):
            with open(p) as f:
                for r in csv.DictReader(f):
                    if r.get("catalog") == str(args.game):
                        gb.add(int(r["bank"]))
        if gb:
            banks = sorted(gb)
    os.makedirs(out, exist_ok=True)
    dm = Dumper(args)
    t0 = time.time()
    with open(args.rom, "rb") as f:
        for n in banks:
            f.seek(n * BANK_BYTES)
            raw = f.read(BANK_BYTES)
            if len(raw) < BANK_BYTES:
                print("bank %d: ROM too short" % n, file=sys.stderr)
                continue
            dm.run_bank(raw, n)
    with open(os.path.join(out, "summary.json"), "w") as f:
        json.dump({"banks": {str(k): v for k, v in dm.stats.items()},
                   "seconds": round(time.time() - t0, 1)}, f, indent=1)
    dm.log("done in %.1fs" % (time.time() - t0))


if __name__ == "__main__":
    main()

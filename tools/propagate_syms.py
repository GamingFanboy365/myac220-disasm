#!/usr/bin/env python3
"""propagate_syms.py - copy routine names between flash banks.  CC0 1.0.

    tools/propagate_syms.py --rom ROM [--dry-run] [--targets 1-7]
                            [--clusters [MINBANKS]] [-v]

The eight 16 MiB flash banks are separate programs, but they were linked from
the same vendor SDK and shared game libraries, so the same routine (DMA copy,
SPU driver, launch code, ...) sits at a different address in each bank.  This
script finds those copies and copies hand-written names to them.

How it works
------------
1. For every bank 0-7 it runs `build/myac220dasm ROM -b N -s SYMS -o TMP` (one
   process at a time, as tools/progress.py does).  SYMS is a temporary copy of
   symbols/bankN.sym *without* the block this script generated earlier, so
   re-running is deterministic.  The listing goes to a temporary directory
   that is deleted afterwards.

2. Routine entries are found exactly as tools/progress.py counts them (a
   "LABEL:" line after a blank line, followed by an instruction).  A routine's
   extent runs from its entry to the next entry or to the next
   "not traced as code" gap.  Small ".DW" gaps inside count as one token "DW".

3. Each routine becomes a list of normalised instruction texts (the listing
   text without the address/hex comment), at three levels:

   strict  - CALL targets are replaced by "@".  Jumps (Jcc, JMP, GOTO and
             "PC = imm16", which jumps inside the current 64K segment) whose
             target lies inside the routine become "+offset from the entry";
             targets outside become "@".  16-bit numbers in 0x0800-0x6FFF
             (RAM variables, which move between banks: e.g. 0x2044 in bank 1
             is 0x204A in bank 3) are replaced by "@ram", both as [A16]
             memory operands and as immediates.  Everything else is kept:
             I/O addresses 0x7000-0x7FFF, low RAM 0x0000-0x07FF (the fixed
             hand-off area 0x0400-0x0602), other constants, registers.
   loose   - as strict, and also every other 16-bit immediate, and every
             [A16] memory operand outside the I/O range 0x7000-0x7FFF,
             becomes "@" (offsets of far pointers into ROM tables, which can
             fall anywhere including 0x7xxx, and code addresses pushed as
             return addresses); "DS = imm6" becomes "DS = @".
   shape   - as loose, and also every 6-bit immediate ("0xNN") becomes "@"
             (the segment half of a far pointer, e.g. "R1 = 0x0A" / "R1 =
             0x08" in the launch routine).  I/O memory operands such as
             [0x7A80] are kept at every level.

   A SHA-1 of the joined list is the fingerprint.  Fingerprints and listings
   exist only in memory.

4. Matching, for every ordered pair of banks (s, t), routine A in s -> B in t:
   a) Try strict, then loose, then shape.  At a level, if A's fingerprint
      occurs in bank t exactly once AND in bank s exactly once, and A has at
      least --min-strict / --min-loose / --min-shape instructions (default
      6 / 10 / 16), A and B match.  If the fingerprint occurs more than once
      in either bank, stop (ambiguous; looser levels would be worse).  If it
      does not occur in t, try the next level.
   b) Call-graph check: every CALL in A is paired with the CALL at the same
      position in B.  If a callee of A already matched a different routine in
      t than the corresponding callee of B, the pair (A, B) is dropped.
   c) Anchored matches: for every accepted pair, the k-th callees of A and B
      are paired as well if their loose fingerprints are equal, whatever
      their length (they are reached from the same call site of identical
      code), and neither already has a different partner.  A callee shorter
      than --min-loose is paired only if its own callees have equal loose
      fingerprints position by position (or are already paired): a one-line
      wrapper's text says nothing about which routine it wraps.  This is repeated
      until nothing changes, then check (b) runs again.  The routines behind
      the same reset/interrupt vector slot (vector words 0xFFF5-0xFFFF, read
      from the ROM) are paired the same way, as extra anchors.

5. Names: every name in the hand-written part of any symbols/bankN.sym whose
   address is a routine entry (in that bank's listing) is a source.  For each
   matched routine in a target bank the name is written, with the source's
   comment lines and the marker
       ADDR ; (propagated from bank S SRCADDR)
   Addresses inside a copied comment refer to the source bank.
   Rules:
   - game-specific names are not copied into another game's code.  A name
     is game-specific when its prefix is a game of the source bank (the
     bank has a hand-written "<prefix>_main" handler).  Two games often
     share a template whose identical routines mean different things (a
     "level 5 frame" in one game is a "state_play" in another), so such a
     name is only copied into a bank that has a game with the same prefix.
     Library names (any other prefix) are copied everywhere;
   - a hand-written name in the target file always wins.  If it differs from
     the propagated one, that is reported as a conflict and nothing is
     written for that address;
   - if two source banks give different names for one target routine, the
     source bank listed first in --priority (default 0,1,2,...,7) wins and
     the conflict is reported.  A source whose comment is only a "same code
     as bank N ..." pointer ranks after every source with a description, so
     the copied comment is the full one;
   - if a name would land on two addresses in one target bank, or is already
     used by hand at another address there, the extra one is skipped and
     reported;
   - names are written only at routine entries, so the number of routines
     the disassembler discovers does not change.

6. Output: in each target file (default banks 1-7; bank 0 is maintained by
   hand) everything between
       # ---- BEGIN propagated by tools/propagate_syms.py ...
       # ---- END propagated ----
   is regenerated; everything else is left as it is.  A missing file is
   created with a short header.  Only addresses, names and the source
   comments are written: no ROM bytes, listings or fingerprints.

--clusters [N] prints (to stdout only) every group of matched routines that
spans at least N banks (default 4) with their addresses and current names,
to help find shared libraries worth naming by hand.

Python 3 standard library only.
"""

import argparse
import collections
import hashlib
import os
import re
import subprocess
import sys
import tempfile

REPO = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
DASM = os.path.join(REPO, "build", "myac220dasm")
SYMDIR = os.path.join(REPO, "symbols")
BANKS = range(8)
ROM_BYTES = 134217728

BEGIN = ("# ---- BEGIN propagated by tools/propagate_syms.py "
         "(do not edit inside this block; re-run the tool) ----")
END = "# ---- END propagated ----"
MARK = "(propagated from bank"

LABEL_RE = re.compile(r"^([A-Za-z_.$][\w.$]*):\s*$")
INS_RE = re.compile(r"^    (.*?)\s*; ([0-9A-F]{6})  [0-9A-F ]+$")
HEX4_RE = re.compile(r"0x([0-9A-F]{4})\b")
HEX2_RE = re.compile(r"0x([0-9A-F]{2})\b")
AUTO_RE = re.compile(r"^(sub|loc)_[0-9A-F]{6}$|^vec_")
POINTER_RE = re.compile(r"^same code as bank [0-7] 0x[0-9A-Fa-f]+ ")
LEVELS = ("strict", "loose", "shape")


# ---------- symbol files ----------

def sym_path(b):
    return os.path.join(SYMDIR, "bank%d.sym" % b)


def read_sym(b):
    """Return (hand_lines, had_block).  hand_lines excludes the generated block."""
    p = sym_path(b)
    if not os.path.exists(p):
        return None, False
    hand, inblock, had = [], False, False
    with open(p, encoding="utf-8") as f:
        for line in f.read().split("\n"):
            if line.startswith("# ---- BEGIN propagated"):
                inblock, had = True, True
                continue
            if inblock:
                if line.startswith(END):
                    inblock = False
                continue
            hand.append(line)
    while hand and not hand[-1].strip():
        hand.pop()
    return hand, had


def parse_sym_lines(lines):
    """names: addr -> name, comments: addr -> [text]."""
    names, comments = {}, collections.defaultdict(list)
    for line in lines or ():
        p = line.strip()
        if not p or p.startswith("#"):
            continue
        parts = p.split(None, 1)
        if len(parts) < 2 or not re.fullmatch(r"[0-9A-Fa-f]+", parts[0]):
            continue
        a = int(parts[0], 16) & 0x3FFFFF
        rest = parts[1]
        if rest.startswith(";"):
            comments[a].append(rest[1:].strip())
        elif rest.startswith("@"):
            continue
        else:
            names[a] = rest.split()[0]
    return names, comments


# ---------- listing ----------

def run_dasm(rom, b, hand_lines, tmp):
    out = os.path.join(tmp, "bank%d.asm" % b)
    cmd = [DASM, rom, "-b", str(b), "-o", out]
    if hand_lines is not None:
        sp = os.path.join(tmp, "bank%d.sym" % b)
        with open(sp, "w", encoding="utf-8") as f:
            f.write("\n".join(hand_lines) + "\n")
        cmd += ["-s", sp]
    subprocess.run(cmd, check=True, stderr=subprocess.DEVNULL)
    return out


def parse_listing(path):
    """Return (routines, labaddr).

    routines: entry addr -> {"label": str, "ins": [(addr, text)]}
    labaddr:  label -> addr for every label in the listing."""
    routines, labaddr = {}, {}
    cur = None
    after_blank = False
    pend, pend_entry = None, False
    with open(path, encoding="utf-8", errors="replace") as f:
        for line in f:
            line = line.rstrip("\n")
            m = INS_RE.match(line)
            if m:
                a = int(m.group(2), 16)
                text = m.group(1).strip()
                is_dw = text.startswith(".DW")
                if pend is not None:
                    labaddr[pend] = a
                    if pend_entry and not is_dw:
                        cur = routines[a] = {"label": pend, "ins": []}
                pend = None
                if cur is not None:
                    cur["ins"].append((a, "DW" if is_dw else text))
                after_blank = False
                continue
            if not line.strip():
                after_blank = True
                continue
            if line.startswith(";"):
                if "not traced as code" in line:
                    cur = None
                if after_blank:
                    continue
                after_blank = False
                continue
            lm = LABEL_RE.match(line)
            if lm:
                pend, pend_entry = lm.group(1), after_blank
            after_blank = False
    return routines, labaddr


# ---------- normalisation ----------

def normalise(r, labaddr):
    """Return ({level: [tokens]}, [callee addr or None, ...])."""
    ins = r["ins"]
    entry = ins[0][0]
    end = ins[-1][0] + 1
    out = {lv: [] for lv in LEVELS}
    calls = []

    def jump_tok(op, tgt):
        if tgt is not None and entry <= tgt < end:
            return "%s +%X" % (op, tgt - entry)
        return "%s @" % op

    for a, t in ins:
        w = t.split()
        tok = None
        if len(w) == 2 and w[0] == "CALL" and w[1] != "MR":
            calls.append(labaddr.get(w[1]))
            tok = "CALL @"
        elif len(w) == 2 and (w[0].startswith("J") or w[0] == "GOTO") and w[1] != "MR":
            tgt = labaddr.get(w[1])
            if tgt is None and w[1].startswith("0x"):
                tgt = int(w[1], 16)
            tok = jump_tok(w[0], tgt)
        elif re.fullmatch(r"PC = 0x[0-9A-F]{4}", t):
            tok = jump_tok("PC =", (a & 0x3F0000) | int(t[7:], 16))
        if tok is not None:
            for lv in LEVELS:
                out[lv].append(tok)
            continue

        def sub16(loose):
            def rep(m):
                v = int(m.group(1), 16)
                inmem = m.string[m.start() - 1:m.start()] == "["
                if 0x7000 <= v < 0x8000 and (inmem or not loose):
                    return m.group(0)            # I/O register
                if 0x0800 <= v < 0x7000:
                    return "@ram"                # relocatable RAM variable
                return "@" if loose else m.group(0)
            return rep

        s = HEX4_RE.sub(sub16(False), t)
        out["strict"].append(s)
        l = HEX4_RE.sub(sub16(True), t)
        l = l.replace("@ram", "@")
        if re.match(r"DS = 0x[0-9A-F]{2}$", l):
            l = "DS = @"
        out["loose"].append(l)
        out["shape"].append(HEX2_RE.sub("@", l))
    return out, calls


def fingerprint(tokens):
    return hashlib.sha1("\n".join(tokens).encode()).hexdigest()


# ---------- matching ----------

def read_vectors(rom, b):
    """The 11 interrupt/reset vector words (CPU 0xFFF5-0xFFFF) of bank b.
    Read from the ROM only to pair the vector routines; nothing is kept."""
    with open(rom, "rb") as f:
        f.seek(2 * (b * 0x800000 + 0xFFF5))
        raw = f.read(22)
    return [raw[2 * i] | raw[2 * i + 1] << 8 for i in range(len(raw) // 2)]


class Bank:
    def __init__(self, b, routines, labaddr, vectors=()):
        self.b = b
        self.vectors = list(vectors)
        self.r = routines
        self.n = {}
        self.fp = {lv: {} for lv in LEVELS}
        self.idx = {lv: collections.defaultdict(list) for lv in LEVELS}
        self.calls = {}
        for a, r in routines.items():
            toks, calls = normalise(r, labaddr)
            self.n[a] = len(toks["strict"])
            self.calls[a] = calls
            for lv in LEVELS:
                h = fingerprint(toks[lv])
                self.fp[lv][a] = h
                self.idx[lv][h].append(a)


def match_pair(S, T, mins):
    """Return dict src addr -> (tgt addr, how) for banks S -> T."""
    fwd, rev = {}, {}
    for a in S.r:
        for lv in LEVELS:
            h = S.fp[lv][a]
            ts = T.idx[lv].get(h, [])
            if not ts:
                continue
            if len(ts) == 1 and len(S.idx[lv][h]) == 1 and S.n[a] >= mins[lv]:
                fwd[a] = (ts[0], lv)
                rev[ts[0]] = a
            break

    def consistent(a, b):
        ca, cb = S.calls[a], T.calls[b]
        if len(ca) != len(cb):
            return False
        for x, y in zip(ca, cb):
            if x in fwd and fwd[x][0] != y:
                return False
            if y in rev and rev[y] != x:
                return False
        return True

    def prune():
        changed = True
        while changed:
            changed = False
            for a in list(fwd):
                b = fwd[a][0]
                if not consistent(a, b):
                    del fwd[a]
                    del rev[b]
                    changed = True

    prune()

    def callees_agree(x, y):
        # A short routine (under --min-loose instructions) is mostly its
        # calls: "CALL @ / RETF" fits every one-line wrapper.  Pair it only
        # if each of its callees has the same loose fingerprint as the
        # callee at the same position on the other side, or is already
        # paired with it.
        if S.n[x] >= mins["loose"]:
            return True
        for cx, cy in zip(S.calls[x], T.calls[y]):
            if cx in fwd and fwd[cx][0] == cy:
                continue
            if (cx is None or cy is None or cx not in S.r or cy not in T.r
                    or S.fp["loose"][cx] != T.fp["loose"][cy]):
                return False
        return True

    for x, y in zip(S.vectors, T.vectors):       # same vector slot
        if (x in S.r and y in T.r and x not in fwd and y not in rev
                and S.fp["loose"][x] == T.fp["loose"][y]
                and callees_agree(x, y)):
            fwd[x] = (y, "vector")
            rev[y] = x
    queue = list(fwd)
    while queue:
        a = queue.pop()
        b = fwd[a][0]
        for x, y in zip(S.calls[a], T.calls[b]):
            if x is None or y is None or x not in S.r or y not in T.r:
                continue
            if x in fwd or y in rev:
                continue
            if S.fp["loose"][x] == T.fp["loose"][y] and callees_agree(x, y):
                fwd[x] = (y, "anchored")
                rev[y] = x
                queue.append(x)
    prune()
    return fwd


# ---------- main ----------

def parse_banks(spec):
    out = set()
    for part in spec.split(","):
        if "-" in part:
            lo, hi = part.split("-")
            out.update(range(int(lo), int(hi) + 1))
        elif part:
            out.add(int(part))
    return sorted(b for b in out if b in BANKS)


def main():
    ap = argparse.ArgumentParser(description=__doc__.split("\n")[0])
    ap.add_argument("--rom", default=os.environ.get("MYAC220_ROM"),
                    help="your own ROM dump (or set MYAC220_ROM)")
    ap.add_argument("--targets", default="1-7",
                    help="banks whose symbol files may be written (default 1-7)")
    ap.add_argument("--dry-run", action="store_true",
                    help="report only, write nothing")
    ap.add_argument("--priority", default="0,1,2,3,4,5,6,7",
                    help="source banks in order of preference when two banks "
                         "name the same routine differently")
    ap.add_argument("--min-strict", type=int, default=6)
    ap.add_argument("--min-loose", type=int, default=10)
    ap.add_argument("--min-shape", type=int, default=16)
    ap.add_argument("--clusters", type=int, nargs="?", const=4, default=None,
                    metavar="MINBANKS",
                    help="print groups of matched routines spanning at least "
                         "MINBANKS banks (default 4)")
    ap.add_argument("-v", "--verbose", action="store_true",
                    help="list every propagated name")
    args = ap.parse_args()
    if not args.rom:
        sys.exit("give --rom ROM (your own dump)")
    if not os.path.exists(DASM):
        sys.exit("%s not found; run `make` first" % DASM)
    if os.path.getsize(args.rom) != ROM_BYTES:
        print("warning: %s is not %d bytes" % (args.rom, ROM_BYTES), file=sys.stderr)
    mins = {"strict": args.min_strict, "loose": args.min_loose,
            "shape": args.min_shape}
    targets = parse_banks(args.targets)

    hand, hand_names, hand_comments, banks = {}, {}, {}, {}
    with tempfile.TemporaryDirectory(prefix="myac220-prop-") as tmp:
        for b in BANKS:
            hand[b], _ = read_sym(b)
            hand_names[b], hand_comments[b] = parse_sym_lines(hand[b])
            path = run_dasm(args.rom, b, hand[b], tmp)
            routines, labaddr = parse_listing(path)
            banks[b] = Bank(b, routines, labaddr, read_vectors(args.rom, b))
            os.remove(path)

    pairs = {}
    for s in BANKS:
        for t in BANKS:
            if s != t:
                pairs[s, t] = match_pair(banks[s], banks[t], mins)

    # sources: hand-written names at routine entries
    order = [int(x) for x in args.priority.split(",") if x.strip()]
    order += [b for b in BANKS if b not in order]
    sources = []
    for s in order:
        for a, name in sorted(hand_names[s].items()):
            if AUTO_RE.match(name):
                continue
            if a in banks[s].r:
                sources.append((s, a, name))
            else:
                print("note: bank %d %06X %s is not a routine entry; not propagated"
                      % (s, a, name))

    # A source whose only comment is a pointer to another bank ("same code as
    # bank N 0xADDR name ...", as bank 0's hand-copied library names have)
    # carries no description of its own.  Rank it after every source with a
    # real comment, so a target gets the full description from the bank that
    # documents the routine rather than the pointer note.  The order among
    # sources of each kind stays --priority order.
    def pointer_only(s, a):
        cs = [c for c in hand_comments[s].get(a, ()) if c]
        return bool(cs) and all(POINTER_RE.match(c) for c in cs)

    sources.sort(key=lambda x: pointer_only(x[0], x[1]))   # stable

    # Game prefixes per bank: "<game>_main" handlers.  A name whose prefix is
    # a game of its SOURCE bank is game-specific; matching code in another
    # game is usually the same template doing something else, so such a name
    # is only copied into a bank that has the same game.  Library names
    # (prefixes that are not a game of the source bank) are copied as before.
    games = {b: {n[:-5] for n in hand_names[b].values() if n.endswith("_main")}
             for b in BANKS}

    def game_prefix(name, s):
        """The game of bank s that name belongs to, or None.  Games can have
        multi-word prefixes (swing_warning_main), so test whole prefixes."""
        for g in games[s]:
            if name.startswith(g + "_"):
                return g
        return None

    def game_specific(name, s):
        return game_prefix(name, s) is not None

    conflicts = []
    skipped_game = collections.Counter()
    cands = {t: collections.defaultdict(list) for t in targets}
    for s, a, name in sources:            # in --priority order
        for t in targets:
            if t == s or a not in pairs[s, t]:
                continue
            if game_specific(name, s) and game_prefix(name, s) not in games[t]:
                skipped_game[t] += 1
                continue
            b, how = pairs[s, t][a]
            hn = hand_names[t].get(b)
            if hn is not None:
                if hn != name:
                    conflicts.append("bank %d %06X: hand-written name %s kept; "
                                     "bank %d %06X suggests %s" % (t, b, hn, s, a, name))
                continue
            cands[t][b].append((name, s, a, how))

    plan = {}
    for t in targets:
        hand_used = {n: a for a, n in hand_names[t].items()}
        cand = cands[t]
        while True:
            # a name that is the first choice at two addresses, or is
            # hand-written at another address, is dropped there; the next
            # candidate (if any) is tried instead
            first = collections.defaultdict(list)
            for b, lst in cand.items():
                if lst:
                    first[lst[0][0]].append(b)
            bad = []
            for name, bs in first.items():
                if len(bs) > 1:
                    bad += [(b, name, "is also the first choice at %s" % ", ".join(
                        "%06X" % x for x in sorted(bs) if x != b)) for b in bs]
                elif name in hand_used and hand_used[name] != bs[0]:
                    bad.append((bs[0], name, "is hand-written at %06X" % hand_used[name]))
            if not bad:
                break
            for b, name, why in bad:
                _, s, a, _ = cand[b][0]
                conflicts.append("bank %d %06X: name %s (from bank %d %06X) skipped: it %s"
                                 % (t, b, name, s, a, why))
                cand[b] = [c for c in cand[b] if c[0] != name]
        plan[t] = {}
        for b, lst in sorted(cand.items()):
            if not lst:
                continue
            plan[t][b] = lst[0]
            for other in lst[1:]:
                if other[0] != lst[0][0]:
                    conflicts.append("bank %d %06X: %s from bank %d kept; bank %d "
                                     "%06X suggests %s" % (t, b, lst[0][0], lst[0][1],
                                                           other[1], other[2], other[0]))

    # report
    print("matched routines (S -> T, any name):")
    for s in BANKS:
        print("  bank %d -> " % s + " ".join(
            "%d:%d" % (t, len(pairs[s, t])) for t in BANKS if t != s))
    hows = collections.Counter(v[3] for t in targets for v in plan[t].values())
    print("propagated names per target bank: " + ", ".join(
        "bank %d: %d" % (t, len(plan[t])) for t in targets)
        + "  (by level: %s)" % ", ".join("%s %d" % kv for kv in sorted(hows.items())))
    print("game-specific names not copied into another game's code: " + ", ".join(
        "bank %d: %d" % (t, skipped_game[t]) for t in targets))
    for c in conflicts:
        print("conflict: " + c)
    if args.verbose:
        for t in targets:
            for b in sorted(plan[t]):
                name, s, a, how = plan[t][b]
                print("  bank %d %06X %-28s <- bank %d %06X (%s)" % (t, b, name, s, a, how))

    if args.clusters is not None:
        print_clusters(banks, pairs, hand_names, plan, args.clusters)

    if args.dry_run:
        return
    for t in targets:
        write_sym(t, hand[t], plan[t], hand_comments)


def write_sym(t, hand_lines, entries, hand_comments):
    if hand_lines is None:
        if not entries:
            return
        hand_lines = ["# Symbols for flash bank %d.  Format: see src/dasm.c." % t,
                      "# Addresses are 22-bit CPU word addresses."]
    lines = list(hand_lines)
    if entries:
        lines += ["", BEGIN,
                  "# Names copied from other banks' hand-written names to routines with",
                  "# the same normalised code.  Addresses in a copied comment are the",
                  "# source bank's: RAM variables sit elsewhere in some banks (see",
                  "# docs/memory-map.md).  To rename one, write it above this block."]
        for b in sorted(entries):
            name, s, a, how = entries[b]
            lines.append("%06X %s" % (b, name))
            lines.append("%06X ; %s %d %06X)" % (b, MARK, s, a))
            for c in hand_comments[s].get(a, []):
                lines.append("%06X ; %s" % (b, c))
        lines.append(END)
    text = "\n".join(lines) + "\n"
    p = sym_path(t)
    old = None
    if os.path.exists(p):
        with open(p, encoding="utf-8") as f:
            old = f.read()
    if old != text:
        with open(p, "w", encoding="utf-8") as f:
            f.write(text)
        print("wrote %s" % os.path.relpath(p, REPO))


def print_clusters(banks, pairs, hand_names, plan, minbanks):
    parent = {}

    def find(x):
        while parent.setdefault(x, x) != x:
            parent[x] = parent[parent[x]]
            x = parent[x]
        return x

    for (s, t), m in pairs.items():
        for a, (b, _) in m.items():
            parent[find((s, a))] = find((t, b))
    groups = collections.defaultdict(list)
    for x in list(parent):
        groups[find(x)].append(x)
    rows = []
    for g in groups.values():
        bs = {b for b, _ in g}
        if len(bs) < minbanks:
            continue
        g.sort()
        names = set()
        for b, a in g:
            n = hand_names[b].get(a) or plan.get(b, {}).get(a, (None,))[0]
            if n:
                names.add(n)
        size = max(banks[b].n[a] for b, a in g)
        rows.append((-len(bs), g[0], size, g, names))
    rows.sort()
    print("clusters spanning >= %d banks: %d" % (minbanks, len(rows)))
    for nb, _, size, g, names in rows:
        print("%d banks, %3d insns  %-24s %s" % (
            -nb, size, ",".join(sorted(names)) or "-",
            " ".join("%d:%06X" % x for x in g)))


if __name__ == "__main__":
    main()

#!/usr/bin/env python3
"""find_unused.py - list candidates for unused content in the game banks.  CC0 1.0.

    tools/find_unused.py --rom ROM [--banks 0-7] [--asm-dir DIR] [--out FILE] [-v]

For every flash bank the script disassembles the bank with build/myac220dasm
and symbols/bankN.sym (into a temporary directory unless --asm-dir is given;
keep that directory outside the repository, the listings come from your own
ROM dump), then reports four kinds of candidates:

  dead   Code that nothing reaches.  First the untraced gaps of the listing
         are scanned for C function prologues (PUSH BP TO [SP]; SP -= n;
         BP = SP + 1).  The bank is disassembled a second time with those
         addresses added as @code seeds, so the dead functions are decoded.
         Then an instruction-level reachability pass runs from the reset/IRQ
         vectors, following fall-through, calls, jumps, "PC = imm" jumps and
         the switch tables of symbols/bankN.sym ("switch table of X").
         Code addresses that appear in data as a far pointer (low word next
         to segment word, either order) or as an immediate near their
         segment number in code are treated as reached (function pointers).
         A routine entry (prologue or label after a blank line) whose first
         instruction is not reached is reported, with its size, the routines
         it calls and the game it sits among (by name prefix, else by its
         nearest named neighbours).
  state  Switch cases that no store selects.  For each switch table the
         switched value is found ("Rn = [0xVVVV]" before the CMP); every store
         "[0xVVVV] = Rn" in the bank is resolved to a constant where the
         same block loaded "Rn = imm" before it.  Stores that are not a
         constant (increments, computed values) make the result "open".
         Cases whose target is the switch's default are holes, not cases.
         Stores are only counted from routines owned by the same game as the
         switch (reached from the same *_main) or by no game.
  sound  Constant song / sound-effect numbers passed to sound_play_music,
         sound_play_sfx and sound_play_sfx_ex, per game.  (The library sizes
         are not decoded here; the list is for comparison with traces.)
  combo  Two input_get_key / key_bit_state tests for different keys where the
         second is only reached when the first one passed: key combinations,
         often developer shortcuts.

Output is a plain-text report (stdout or --out).  It is a list of candidates
to check by hand and in the emulator, not a list of findings.

Python 3 standard library only.  Nothing is written into the repository.
"""

import argparse
import bisect
import collections
import os
import re
import subprocess
import sys
import tempfile

REPO = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
BANKW = 0x800000

INSN_RE = re.compile(r"^    (.*?)\s*; ([0-9A-F]{6})  ([0-9A-F]{4}(?: [0-9A-F]{4})*)\s*$")
DW_RE = re.compile(r"^    \.DW 0x([0-9A-F]{4})\s*; ([0-9A-F]{6})\s*$")
LABEL_RE = re.compile(r"^([A-Za-z_][\w]*):\s*$")
GAP_RE = re.compile(r"^; ---- ([0-9A-F]{6})-([0-9A-F]{6}): (\d+) words not traced")
SWITCH_RE = re.compile(r"^([0-9A-F]{6}) ; switch table of ([0-9A-F]{6}) \((?:case|index) "
                       r"(0x[0-9A-Fa-f]+|\d+)\.\.(0x[0-9A-Fa-f]+|\d+)\)")
DATA_RE = re.compile(r"^([0-9A-F]{6}) @data (0x[0-9A-Fa-f]+|\d+)")
NAME_RE = re.compile(r"^([0-9A-F]{6}) ([A-Za-z_]\w*)\s*$")
GAMEC_RE = re.compile(r"^([0-9A-F]{6}) ; (?:catalog|screen) (\d+)")

COND_JUMPS = {"JE", "JNE", "JLE", "JG", "JSC", "JSS", "JPL", "JMI", "JBE", "JA",
              "JCC", "JCS", "JVS", "JVC", "JGE", "JL", "JB", "JAE", "JNZ", "JZ"}
INPUT_FUNCS = ("input_get_key", "key_bit_state")
SOUND_FUNCS = ("sound_play_music", "sound_play_sfx", "sound_play_sfx_ex")


def parse_int(s):
    return int(s, 0)


# ---------- ROM ----------

class Bank:
    def __init__(self, rom_path, bank):
        with open(rom_path, "rb") as f:
            f.seek(bank * BANKW * 2)
            self.data = f.read(0x400000 * 2)

    def word(self, a):
        w = a if a < 0x20000 else a - 0x20000
        if a < 0x8000 or w * 2 + 2 > len(self.data):
            return 0xFFFF
        return self.data[2 * w] | (self.data[2 * w + 1] << 8)

    def has_pair(self, lo, hi):
        a = bytes((lo & 0xFF, lo >> 8, hi & 0xFF, hi >> 8))
        b = bytes((hi & 0xFF, hi >> 8, lo & 0xFF, lo >> 8))
        for pat in (a, b):
            i = self.data.find(pat)
            while i >= 0:
                if i % 2 == 0:
                    return True
                i = self.data.find(pat, i + 1)
        return False


# ---------- symbols ----------

class Syms:
    def __init__(self, path):
        self.names = {}
        self.switches = []          # (table, dispatch, lo, hi)
        self.data = []
        self.mains = {}             # addr -> (name, [catalog...])
        last_name = {}
        with open(path, encoding="utf-8") as f:
            for line in f:
                line = line.rstrip("\n")
                m = SWITCH_RE.match(line)
                if m:
                    self.switches.append((int(m.group(1), 16), int(m.group(2), 16),
                                          parse_int(m.group(3)), parse_int(m.group(4))))
                    continue
                m = DATA_RE.match(line)
                if m:
                    self.data.append((int(m.group(1), 16), parse_int(m.group(2))))
                    continue
                m = NAME_RE.match(line)
                if m:
                    a = int(m.group(1), 16)
                    self.names[a] = m.group(2)
                    last_name[a] = m.group(2)
                    continue
                m = GAMEC_RE.match(line)
                if m:
                    a = int(m.group(1), 16)
                    n = self.names.get(a, "")
                    if n.endswith("_main"):
                        self.mains.setdefault(a, [n, []])[1].append(int(m.group(2)))


# ---------- listing ----------

class Insn:
    __slots__ = ("addr", "text", "len", "op", "arg")

    def __init__(self, addr, text, n):
        self.addr, self.text, self.len = addr, text, n
        sp = text.split(" ", 1)
        self.op = sp[0]
        self.arg = sp[1] if len(sp) > 1 else ""


class Listing:
    def __init__(self, path):
        self.insns = []
        self.idx = {}
        self.label_addr = {}
        self.addr_label = {}
        self.entries = set()        # routine entries (label after a blank line)
        self.gaps = []
        pending, blank = [], False
        with open(path, encoding="utf-8", errors="replace") as f:
            for line in f:
                line = line.rstrip("\n")
                if not line:
                    blank = True
                    continue
                m = INSN_RE.match(line)
                if m:
                    a = int(m.group(2), 16)
                    ins = Insn(a, m.group(1), len(m.group(3).split()))
                    self.idx[a] = len(self.insns)
                    self.insns.append(ins)
                    for (lab, b) in pending:
                        self.label_addr[lab] = a
                        self.addr_label[a] = lab
                        if b:
                            self.entries.add(a)
                    pending, blank = [], False
                    continue
                if line.startswith(";"):
                    m = GAP_RE.match(line)
                    if m:
                        self.gaps.append((int(m.group(1), 16), int(m.group(2), 16)))
                    continue
                m = LABEL_RE.match(line)
                if m:
                    pending.append((m.group(1), blank))
                    continue
                if DW_RE.match(line):
                    pending, blank = [], False
                    self.insns.append(Insn(int(DW_RE.match(line).group(2), 16), ".DW", 1))
                    self.idx[self.insns[-1].addr] = len(self.insns) - 1

    def target(self, ins, s):
        s = s.strip()
        if s in self.label_addr:
            return self.label_addr[s]
        m = re.match(r"^(?:sub|loc)_([0-9A-F]{6})$", s)
        if m:
            return int(m.group(1), 16)
        m = re.match(r"^0x([0-9A-F]{6})$", s)
        if m:
            return int(m.group(1), 16)
        return None


REUSE = False


def run_dasm(rom, bank, syms, out):
    if REUSE and os.path.exists(out) and all(os.path.getmtime(out) >= os.path.getmtime(x) for x in syms):
        return
    cmd = [os.path.join(REPO, "build", "myac220dasm"), rom, "-b", str(bank)]
    for s in syms:
        cmd += ["-s", s]
    cmd += ["-o", out]
    subprocess.run(cmd, check=True, stderr=subprocess.DEVNULL)


def prologue_at(bk, a):
    """C prologue: PUSH BP TO [SP] (DA88); SP -= n (2041-207F) or SP = SP - imm16
    (2108 xxxx); BP = SP + 1 (0B08 0001)."""
    if bk.word(a) != 0xDA88:
        return False
    w = bk.word(a + 1)
    if 0x2040 <= w <= 0x207F:
        b = a + 2
    elif w == 0x2108:
        b = a + 3
    else:
        b = a + 1
    return bk.word(b) == 0x0B08 and bk.word(b + 1) == 0x0001


# ---------- analysis ----------

def flow(lst, ins):
    """Return (successors, falls_through).  Successors exclude fall-through."""
    op, arg = ins.op, ins.arg
    if op == ".DW":
        return [], False
    if op in ("RETF", "RETI"):
        return [], False
    if op == "CALL":
        t = lst.target(ins, arg)
        return ([t] if t is not None else []), True
    if op in ("JMP", "GOTO"):
        t = lst.target(ins, arg)
        return ([t] if t is not None else []), False
    if op in COND_JUMPS:
        t = lst.target(ins, arg)
        return ([t] if t is not None else []), True
    if op == "PC" and arg.startswith("= "):
        v = arg[2:].strip()
        if v.startswith("0x"):
            return [(ins.addr & 0x3F0000) | int(v, 16)], False
        return [], False             # PC = Rn: switch dispatch, handled separately
    return [], True


def detect_switch(lst, k):
    """Read the compiler's switch preamble before the dispatch "PC = Rn" at
    insn index k: [Rv = [0xVVVV]] [Rv -= lo] CMP Rv, n ; JA default | JBE go ;
    PC = default ; Rt = 0xTTTT ; Rv += Rt ; ... PC = Rn.
    Returns dict(table, lo, count, var, default) with None where unknown."""
    r = {"table": None, "lo": 0, "count": None, "var": None, "default": None}
    for j in range(k - 1, max(-1, k - 16), -1):
        ins = lst.insns[j]
        t = ins.text
        m = re.match(r"^R\d = 0x([0-9A-F]{4})$", t)
        if m and r["table"] is None and j + 1 < k and re.match(r"^R\d \+= R\d$", lst.insns[j + 1].text):
            r["table"] = int(m.group(1), 16)
            continue
        m = re.match(r"^CMP R\d, 0x([0-9A-F]+)$", t)
        if m and r["count"] is None:
            r["count"] = int(m.group(1), 16) + 1
            nxt = lst.insns[j + 1]
            if nxt.op == "JA":
                r["default"] = lst.target(nxt, nxt.arg)
            elif nxt.op == "JBE" and j + 2 < len(lst.insns):
                n2 = lst.insns[j + 2]
                if n2.op == "PC" and n2.arg[2:].startswith("0x"):
                    r["default"] = (n2.addr & 0x3F0000) | int(n2.arg[2:], 16)
                elif n2.op == "JMP":
                    r["default"] = lst.target(n2, n2.arg)
            continue
        if r["count"] is None:
            continue
        m = re.match(r"^R\d (?:-= |= R\d - )0x([0-9A-F]+)$", t)
        if m:
            r["lo"] = int(m.group(1), 16)
            continue
        m = re.match(r"^R\d = R\d \+ -0x([0-9A-F]+)$", t)
        if m:
            r["lo"] = int(m.group(1), 16)
            continue
        m = re.match(r"^R\d = \[0x([0-9A-F]{4})\]$", t)
        if m:
            r["var"] = int(m.group(1), 16)
            break
        if not re.match(r"^R\d = R\d$", t):
            break       # anything else between the load and the CMP: not a plain variable
    return r


def switch_list(lst, bk, syms):
    """All dispatches: {dispatch: dict(table, lo, count, var, default, targets, from_sym)}"""
    out = {}
    for k, ins in enumerate(lst.insns):
        if ins.op == "PC" and re.match(r"^= R\d$", ins.arg):
            d = detect_switch(lst, k)
            d["from_sym"] = False
            out[ins.addr] = d
    for (tab, disp, lo, hi) in syms.switches:
        d = out.setdefault(disp, {"var": None, "default": None, "table": None, "lo": 0})
        # the symbol file gives the table and its length; a bias the code
        # subtracts before the CMP (e.g. "R1 = R1 - 0x0064") is kept from the code
        auto_lo = d["lo"] if d.get("table") == tab else 0
        d.update({"table": tab, "lo": auto_lo or lo, "count": hi - lo + 1, "from_sym": True})
    for disp, d in out.items():
        if d.get("table") is not None and d.get("count") and d["count"] <= 0x400:
            d["targets"] = [(disp & 0x3F0000) | bk.word(d["table"] + i) for i in range(d["count"])]
        else:
            d["targets"] = []
    return out


def reach(lst, bk, syms, roots, switches):
    seen = set()
    stack = [r for r in roots if r in lst.idx]
    while stack:
        a = stack.pop()
        while a in lst.idx and a not in seen:
            seen.add(a)
            ins = lst.insns[lst.idx[a]]
            succ, ft = flow(lst, ins)
            if ins.op == "PC" and not ins.arg[2:].strip().startswith("0x"):
                succ = switches.get(a, {}).get("targets", [])
            for t in succ:
                if t in lst.idx and t not in seen:
                    stack.append(t)
            if not ft:
                break
            a = a + ins.len
    return seen


def owner_map(lst, syms, entries_sorted):
    """For each routine entry: set of game main addresses that reach it via calls."""
    calls = collections.defaultdict(set)     # entry -> callee entries
    for ins in lst.insns:
        if ins.op in ("CALL",):
            t = lst.target(ins, ins.arg)
            if t is not None:
                i = bisect.bisect_right(entries_sorted, ins.addr) - 1
                if i >= 0:
                    calls[entries_sorted[i]].add(t)
    owners = collections.defaultdict(set)
    for m in syms.mains:
        stack, seen = [m], set()
        while stack:
            e = stack.pop()
            if e in seen:
                continue
            seen.add(e)
            owners[e].add(m)
            stack.extend(calls.get(e, ()))
    return owners, calls


def game_prefixes(syms):
    out = {}
    for a, (n, cats) in syms.mains.items():
        out[n[:-5]] = (a, cats)
    return out


def guess_game(name, addr, prefixes, named_sorted, syms_names, owners, syms):
    if name:
        for p in sorted(prefixes, key=len, reverse=True):
            if name.startswith(p + "_"):
                return syms.mains[prefixes[p][0]][0]
    i = bisect.bisect_left(named_sorted, addr)
    def side(rng):
        for j in rng:
            a = named_sorted[j]
            o = owners.get(a, set())
            if len(o) == 1:
                return syms.mains[next(iter(o))][0]
            n = syms_names.get(a, "")
            for p in prefixes:
                if n.startswith(p + "_"):
                    return syms.mains[prefixes[p][0]][0]
        return None
    before = side(range(i - 1, max(-1, i - 30), -1))
    after = side(range(i, min(len(named_sorted), i + 30)))
    if before and before == after:
        return before
    if before or after:
        return "near %s / %s" % (before or "-", after or "-")
    return None


NUM_RE = re.compile(r"\b(?:0x[0-9A-F]{3,}|(?:sub|loc)_[0-9A-F]{6})\b")


def fingerprint(lst, k0, k1):
    """Shape of insns k0..k1-1: call targets, jump targets and 12+-bit numbers
    become "@" (RAM addresses and table offsets differ between copies)."""
    import hashlib
    parts = []
    for ins in lst.insns[k0:k1]:
        if ins.op == "CALL" or ins.op in ("JMP", "GOTO", "PC") or ins.op in COND_JUMPS:
            parts.append(ins.op + " @")
        else:
            parts.append(NUM_RE.sub("@", ins.text))
    return hashlib.sha1("\n".join(parts).encode()).hexdigest()[:12]


def const_before(lst, k, reg, limit=8):
    """Constant loaded into `reg` in the same block before insn index k."""
    for j in range(k - 1, max(-1, k - limit), -1):
        ins = lst.insns[j]
        if ins.addr in lst.addr_label:
            # a label: another path can join here; still accept a load just before
            pass
        if ins.op in COND_JUMPS or ins.op in ("JMP", "GOTO", "CALL", "RETF", "RETI", "PC", ".DW"):
            return None
        m = re.match(r"^%s = (-?0x[0-9A-F]+)$" % reg, ins.text)
        if m:
            return int(m.group(1), 16)
        if ins.text.startswith(reg + " ") or ins.text.startswith(reg + ","):
            return None
    return None


def last_push_const(lst, k, nth=0, limit=40):
    """Value of the nth-from-last pushed argument before the CALL at insn index k
    (first C argument = last push), if it is a constant."""
    pushes = 0
    for j in range(k - 1, max(-1, k - limit), -1):
        ins = lst.insns[j]
        if ins.op in ("CALL", "RETF", "RETI", ".DW"):
            return None
        m = re.match(r"^\[SP--\] = (R\d)$", ins.text)
        if m:
            if pushes == nth:
                return const_before(lst, j, m.group(1))
            pushes += 1
            continue
        if ins.text.startswith("PUSH ") and "TO [SP]" in ins.text:
            regs = ins.text[5:ins.text.index(" TO")].split(",")
            if pushes + len(regs) > nth:
                return None
            pushes += len(regs)
    return None


def analyse_bank(rom, bank, asm_dir, verbose):
    sym_path = os.path.join(REPO, "symbols", "bank%d.sym" % bank)
    syms = Syms(sym_path)
    bk = Bank(rom, bank)
    p1 = os.path.join(asm_dir, "bank%d.pass1.asm" % bank)
    run_dasm(rom, bank, [sym_path], p1)
    lst1 = Listing(p1)
    # dead C functions in untraced gaps
    seeds = []
    for (lo, hi) in lst1.gaps:
        for a in range(lo, hi + 1):
            # CPU 0x10000-0x1FFFF and 0x28000-0x2FFFF are the same flash words
            # as 0x30000-0x3FFFF and 0x08000-0x0FFFF; scan each word once
            if 0x10000 <= a < 0x30000:
                continue
            if prologue_at(bk, a):
                seeds.append(a)
    extra = os.path.join(asm_dir, "bank%d.seeds.sym" % bank)
    text = "".join("%06X @code\n" % a for a in seeds)
    if not (os.path.exists(extra) and open(extra).read() == text):
        with open(extra, "w") as f:
            f.write(text)
    p2 = os.path.join(asm_dir, "bank%d.pass2.asm" % bank)
    run_dasm(rom, bank, [sym_path, extra], p2)
    lst = Listing(p2)
    del lst1

    entries = set(lst.entries)
    for a in seeds:
        if a in lst.idx:
            entries.add(a)
    for ins in lst.insns:
        if ins.op == "CALL":
            t = lst.target(ins, ins.arg)
            if t in lst.idx:
                entries.add(t)
    entries_sorted = sorted(entries)

    # roots: vectors, plus code addresses referenced as far pointers
    roots = [bk.word(0xFFF5 + i) for i in range(11)]
    imms = collections.defaultdict(list)    # low16 -> insn indices with that immediate
    imm_re = re.compile(r"(?<!\[)0x([0-9A-F]{2,4})\b")
    for k, ins in enumerate(lst.insns):
        if ins.op in ("CALL", "JMP", "GOTO", "PC") or ins.op in COND_JUMPS:
            continue
        for v in imm_re.findall(ins.text):
            imms[int(v, 16)].append(k)
    ptr_ref = set()
    for e in entries_sorted:
        lo, seg = e & 0xFFFF, e >> 16
        ref = False
        for k in imms.get(lo, ()):
            for j in range(max(0, k - 4), min(len(lst.insns), k + 5)):
                if j != k and re.search(r"\b0x0*%X\b" % seg, lst.insns[j].text):
                    ref = True
                    break
            if ref:
                break
        if not ref and bk.has_pair(lo, seg):
            ref = True
        if ref:
            ptr_ref.add(e)
    roots += list(ptr_ref)
    switches = switch_list(lst, bk, syms)
    live = reach(lst, bk, syms, roots, switches)

    owners, calls = owner_map(lst, syms, entries_sorted)
    prefixes = game_prefixes(syms)
    named_sorted = sorted(a for a in syms.names if a in lst.idx)

    out = {"bank": bank, "seeds": len(seeds), "dead": [], "state": [], "sound": [], "combo": []}

    # ---- dead routines ----
    for e in entries_sorted:
        if e in live:
            continue
        # extent: to next entry
        i = bisect.bisect_right(entries_sorted, e)
        end = entries_sorted[i] if i < len(entries_sorted) else e + 1
        k = lst.idx[e]
        n = 0
        callees = []
        while k < len(lst.insns) and lst.insns[k].addr < end:
            ins = lst.insns[k]
            if ins.addr in live:
                break
            n += ins.len
            if ins.op == "CALL":
                t = lst.target(ins, ins.arg)
                nm = syms.names.get(t) or lst.addr_label.get(t) or ins.arg
                if nm not in callees:
                    callees.append(nm)
            k += 1
        name = syms.names.get(e) or lst.addr_label.get(e, "")
        game = guess_game(name if name in syms.names.values() else "", e, prefixes,
                          named_sorted, syms.names, owners, syms)
        fp = fingerprint(lst, lst.idx[e], k)
        out["dead"].append({"addr": e, "name": name, "words": n, "calls": callees, "fp": fp,
                            "game": game, "seed": e in seeds})

    # ---- switch states ----
    stores = collections.defaultdict(list)   # var -> [(const or None, insn addr)]
    store_re = re.compile(r"^\[0x([0-9A-F]{4})\] = (R\d)( .*)?$")
    for k, ins in enumerate(lst.insns):
        m = store_re.match(ins.text)
        if m and ins.addr in live:
            var = int(m.group(1), 16)
            if m.group(3):
                stores[var].append((None, ins.addr))
            else:
                stores[var].append((const_before(lst, k, m.group(2)), ins.addr))
    addr_taken = set()
    for v, ks in imms.items():
        if 0x0800 <= v < 0x7000:
            addr_taken.add(v)

    def routine_of(a):
        i = bisect.bisect_right(entries_sorted, a) - 1
        return entries_sorted[i] if i >= 0 else None

    for disp in sorted(switches):
        sw = switches[disp]
        if disp not in lst.idx or disp not in live or not sw["targets"]:
            continue
        var, default, lo = sw["var"], sw["default"], sw["lo"]
        rt = routine_of(disp)
        dname = syms.names.get(rt) or lst.addr_label.get(rt, "sub_%06X" % rt)
        targets = sw["targets"]
        def jump_dest(a):
            i = lst.idx.get(a)
            if i is None:
                return a
            ins = lst.insns[i]
            if ins.op == "PC" and ins.arg[2:].startswith("0x"):
                return (a & 0x3F0000) | int(ins.arg[2:], 16)
            if ins.op == "JMP":
                return lst.target(ins, ins.arg)
            return a
        end = jump_dest(default) if default is not None else None
        # a case whose code is only a jump to where the default goes is "case n: break;"
        cases = [lo + i for i in range(len(targets))
                 if targets[i] != default and jump_dest(targets[i]) not in (default, end)]
        hi = lo + len(targets) - 1
        own_g = sorted(syms.mains[x][0][:-5] for x in owners.get(rt, ()))
        gname = ",".join(own_g) if 0 < len(own_g) <= 3 else (
            "shared(%d)" % len(own_g) if own_g else "-")
        rec = {"dispatch": disp, "routine": dname, "game": gname, "var": var, "cases": cases,
               "lo": lo, "hi": hi, "unset": [], "open": False, "consts": [],
               "targets": {lo + i: targets[i] for i in range(len(targets))}}
        if var is None:
            rec["open"] = True
            out["state"].append(rec)
            continue
        own = owners.get(rt, set())
        vals = set()
        for (c, a) in stores.get(var, ()):
            o = owners.get(routine_of(a), set())
            if own and o and not (own & o):
                continue
            if c is None:
                rec["open"] = True
                rec.setdefault("open_at", []).append(a)
            else:
                vals.add(c & 0xFFFF)
        if var in addr_taken:
            rec["open_ptr"] = True
        rec["consts"] = sorted(vals)
        # value 0 at start (RAM is cleared) counts as set
        rec["unset"] = [c for c in cases if (c & 0xFFFF) not in vals and c != 0]
        out["state"].append(rec)

    # ---- sound ids and key combos ----
    for k, ins in enumerate(lst.insns):
        if ins.op != "CALL" or ins.addr not in live:
            continue
        t = lst.target(ins, ins.arg)
        nm = syms.names.get(t, "")
        rt = routine_of(ins.addr)
        o = owners.get(rt, set())
        g = ",".join(sorted(syms.mains[x][0] for x in o)) if len(o) <= 2 else "shared(%d)" % len(o)
        if nm in SOUND_FUNCS:
            out["sound"].append((g, nm, last_push_const(lst, k), ins.addr))
        if nm in INPUT_FUNCS:
            key1 = last_push_const(lst, k)
            # result compared, then a conditional jump over the second test
            # AND: "CMP R1, v ; JNE skip" jumps away when the first key test fails
            j = k + 1
            while j < len(lst.insns) and j < k + 4 and lst.insns[j].op not in COND_JUMPS:
                j += 1
            if j >= len(lst.insns) or lst.insns[j].op != "JNE":
                continue
            if not re.match(r"^CMP R1, 0x0[23]$", lst.insns[j - 1].text):
                continue        # only "held" (2) or "newly pressed" (3) tests
            skip = lst.target(lst.insns[j], lst.insns[j].arg)
            for j2 in range(j + 1, min(len(lst.insns), j + 14)):
                i2 = lst.insns[j2]
                if skip is not None and i2.addr >= skip:
                    break
                if i2.op in ("RETF", "RETI"):
                    break
                if i2.op == "CALL":
                    t2 = lst.target(i2, i2.arg)
                    if syms.names.get(t2, "") in INPUT_FUNCS:
                        key2 = last_push_const(lst, j2)
                        c2 = lst.insns[j2 + 2].text if j2 + 2 < len(lst.insns) else ""
                        if not re.match(r"^CMP R1, 0x0[23]$", c2):
                            break
                        if key2 is not None and key1 is not None and key2 != key1:
                            rname = syms.names.get(rt) or lst.addr_label.get(rt, "")
                            out["combo"].append((g, rname, ins.addr, key1, key2,
                                                 nm, syms.names.get(t2)))
                    break
    return out


def report(results, f):
    w = f.write
    w("find_unused.py report\n=====================\n\n")
    w("bank  prologue-seeds  dead-routines  dead-words  switches  switches-with-unset-cases  combos\n")
    for r in results:
        dw = sum(d["words"] for d in r["dead"])
        su = sum(1 for s in r["state"] if s["unset"] and not s["open"])
        w("%4d  %14d  %13d  %10d  %8d  %25d  %6d\n" % (r["bank"], r["seeds"], len(r["dead"]), dw,
                                                        len(r["state"]), su, len(r["combo"])))
    fam = collections.defaultdict(list)
    for r in results:
        for d in r["dead"]:
            fam[d["fp"]].append((r["bank"], d))
    w("\n-- dead-code families: identical code shape in several places (template leftovers) --\n")
    w("   copies  words  calls (first copy)                    where (bank:addr game)\n")
    for fp, lst_ in sorted(fam.items(), key=lambda kv: (-len(kv[1]), -kv[1][0][1]["words"])):
        if len(lst_) < 3 or lst_[0][1]["words"] < 20:
            continue
        b0, d0 = lst_[0]
        where = ", ".join("%d:%06X %s" % (b, d["addr"], (d["game"] or "?").replace("_main", "")) for b, d in lst_[:6])
        w("   %6d  %5d  %-36s  %s%s\n" % (len(lst_), d0["words"], ", ".join(d0["calls"][:3])[:36],
                                         where, " ..." if len(lst_) > 6 else ""))
    for r in results:
        for d in r["dead"]:
            d["copies"] = len(fam[d["fp"]])
    for r in results:
        b = r["bank"]
        w("\n\n######## bank %d ########\n" % b)
        w("\n-- dead routines (grouped by game; * = found by the prologue scan) --\n")
        by = collections.defaultdict(list)
        for d in r["dead"]:
            by[d["game"] or "?"].append(d)
        for g in sorted(by):
            ds = by[g]
            w("\n[%s] %d routines, %d words\n" % (g, len(ds), sum(d["words"] for d in ds)))
            for d in ds:
                w("  %06X%s %-34s %5d words %3dx  calls: %s\n" % (
                    d["addr"], "*" if d["seed"] else " ", d["name"] or "", d["words"], d.get("copies", 1),
                    ", ".join(d["calls"][:8]) + (" ..." if len(d["calls"]) > 8 else "")))
        w("\n-- switch cases that no constant store selects (all stores constant) --\n")
        for s in r["state"]:
            if not s["unset"] or s["open"]:
                continue
            w("  %06X %-34s [%s] var=%s cases=%s stores=%s unset=%s%s%s\n" % (
                s["dispatch"], s["routine"], s["game"],
                ("0x%04X" % s["var"]) if s["var"] is not None else "?",
                "%d..%d" % (s["lo"], s["hi"]), s["consts"],
                " ".join("%d->%06X" % (c, s["targets"][c]) for c in s["unset"]),
                ("  OPEN(non-constant stores at %s)" % " ".join("%06X" % x for x in s.get("open_at", [])[:4])) if s["open"] else "",
                "  ADDR-TAKEN" if s.get("open_ptr") else ""))
        op = [s for s in r["state"] if s["unset"] and s["open"]]
        w("\n-- the same with non-constant stores too (weaker; %d switches) --\n" % len(op))
        for s in op:
            w("  %06X %-34s [%s] var=0x%04X cases=%d..%d constants=%s unset=%s\n" % (
                s["dispatch"], s["routine"], s["game"], s["var"], s["lo"], s["hi"], s["consts"],
                ",".join(str(c) for c in s["unset"])))
        w("\n-- key combinations --\n")
        for c in r["combo"]:
            w("  %06X in %-30s keys %s + %s  (%s; %s/%s)\n" % (c[2], c[1], c[3], c[4], c[0], c[5], c[6]))
        w("\n-- constant sound ids per game --\n")
        agg = collections.defaultdict(set)
        for (g, fn, v, a) in r["sound"]:
            agg[(g, fn)].add("?" if v is None else "%d" % v)
        for (g, fn) in sorted(agg):
            w("  %-40s %-18s %s\n" % (g[:40], fn, " ".join(sorted(agg[(g, fn)], key=lambda x: (len(x), x)))))


def main():
    ap = argparse.ArgumentParser(description=__doc__.split("\n")[0])
    ap.add_argument("--rom", required=True)
    ap.add_argument("--banks", default="0-7")
    ap.add_argument("--asm-dir", help="keep listings here (outside the repository)")
    ap.add_argument("--out")
    ap.add_argument("--json", help="also write the raw candidates as JSON (outside the repository)")
    ap.add_argument("--repo", help="repository root (default: the parent of tools/)")
    ap.add_argument("--reuse", action="store_true",
                    help="reuse listings in --asm-dir that are newer than their symbol files")
    ap.add_argument("-v", action="store_true")
    a = ap.parse_args()
    global REPO, REUSE
    REUSE = a.reuse
    if a.repo:
        REPO = os.path.abspath(a.repo)
    lo, _, hi = a.banks.partition("-")
    banks = range(int(lo), int(hi or lo) + 1)
    for opt, path in (("--asm-dir", a.asm_dir), ("--out", a.out), ("--json", a.json)):
        if path and (os.path.abspath(path) + os.sep).startswith(REPO + os.sep):
            sys.exit("%s must be outside the repository" % opt)
    if a.asm_dir:
        os.makedirs(a.asm_dir, exist_ok=True)
        tmp = None
        d = a.asm_dir
    else:
        tmp = tempfile.TemporaryDirectory()
        d = tmp.name
    results = []
    for b in banks:
        if a.v:
            print("bank %d ..." % b, file=sys.stderr)
        results.append(analyse_bank(a.rom, b, d, a.v))
    f = open(a.out, "w") if a.out else sys.stdout
    report(results, f)
    if a.json:
        import json
        with open(a.json, "w") as jf:
            json.dump(results, jf, default=str)
    if a.out:
        f.close()


if __name__ == "__main__":
    main()

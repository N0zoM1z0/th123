#!/usr/bin/env python3
"""Navigate a nonexact object-update owner against the pinned target.

usage:
  owner-diff.py OWNER                  per-action bytes and differing instructions
  owner-diff.py OWNER ACTION [HUNKS]   instruction hunks of one action, with source lines
  owner-diff.py OWNER --check          literal values, symbol bindings and case order
  owner-diff.py OWNER --flow           lockstep control-flow walk (finds wrong branches)
  owner-diff.py OWNER --lines          every hunk of every action on one line, one compile

OWNER_SRC=path compiles a private copy of the owner source (see owner-sweep.py).

This is navigation, not an acceptance oracle: it normalises relocated operands and
branch targets. Exact credit still comes only from replay-exact-units.py.
Needs the private target, the pinned VC8 SP1 tools and the Python capstone package.
"""
import bisect
import collections
import difflib
import importlib.util
import os
import re
import struct
import subprocess
import sys
import tomllib
from pathlib import Path

import capstone

ROOT = Path(__file__).resolve().parents[1]
FLAGS = ["/O2", "/GS-", "/GR", "/EHsc", "/MT"]
FIRST_ACTION = 800
# name: (target address, payload bytes including jump/index tables, action count)
OWNERS = {
    "alice": (0x527280, 89084, 200),
    "patchouli": (0x558DF0, 64496, 199),
    "sakuya": (0x501BE0, 45800, 200),
    "udonge": (0x636360, 44969, 199),
    "reimu": (0x4B1070, 40128, 200),
    "youmu": (0x57D0B0, 0x5857D0 - 0x57D0B0, 200),
    "utsuho": (0x7BA1F0, 0x7CEF20 - 0x7BA1F0, 200),
    "chirno": (0x6FDFF0, 0x7120D0 - 0x6FDFF0, 200),
}

spec = importlib.util.spec_from_file_location("coff", ROOT / "scripts/compare-coff-function.py")
coff = importlib.util.module_from_spec(spec)
spec.loader.exec_module(coff)
md = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_32)


def win(path):
    return "Z:" + str(path.resolve()).replace("/", "\\")


class Owner:
    def __init__(self, name):
        self.name = name
        self.address, self.size, self.count = OWNERS[name]
        title = name.capitalize()
        self.source = ROOT / f"src/characters/{title}ObjectUpdate.cpp"
        self.symbol = f"?update_action_state@{title}ObjectUpdateView@th123@@UAEXXZ"
        work = ROOT / "build/owner-diff" / name
        extra = []
        if "OWNER_SRC" in os.environ:  # mutation sweeps work on a private copy of the source
            extra = ["/I" + win(self.source.parent)]
            self.source = Path(os.environ["OWNER_SRC"]).resolve()
            work = self.source.parent / f"owner-diff-{self.source.stem}"  # concurrent sweeps must not share objects
        work.mkdir(parents=True, exist_ok=True)
        obj, asm = work / "owner.obj", work / "owner.asm"
        obj.unlink(missing_ok=True)
        run = subprocess.run(
            [str(ROOT / "scripts/compile-unit.sh"), str(self.source), str(obj),
             *FLAGS, *extra, "/FAcs", "/Fa" + win(asm)],
            cwd=ROOT, capture_output=True, text=True, errors="replace", stdin=subprocess.DEVNULL)
        if run.returncode or not obj.exists():
            sys.exit("compile failed:\n" + "\n".join(
                l for l in (run.stdout + run.stderr).splitlines() if "error" in l)[:4000])
        function = coff.object_function(obj, self.symbol)
        self.raw = bytes(function[0])
        self.relocations = {int(r["offset"]): r for r in function[1]}
        code = bytearray(function[0])
        for offset, r in self.relocations.items():
            if r["type_id"] != coff.RELOCATION_IDS["DIR32"]:
                continue
            if r["same_section"]:
                addend = struct.unpack_from("<I", code, offset)[0]
                struct.pack_into("<I", code, offset, self.address + r["target_sym_value"] + addend)
            else:
                struct.pack_into("<I", code, offset, 0x0BADF00D)
        self.ours = bytes(code)
        self.pe = coff.verified_target()
        self.native = coff.target_bytes(self.pe, self.address, self.size)
        self.listing = self._lines(asm)

    def _lines(self, asm):
        offsets, lines, inside, current = [], [], False, 0
        for text in asm.read_text(errors="replace").splitlines():
            if " PROC" in text:
                inside = self.symbol in text
                continue
            if " ENDP" in text:
                inside = False
                continue
            m = re.match(r"^; (\d+)\s+:", text)
            if m:
                current = int(m.group(1))
                continue
            m = re.match(r"^  ([0-9a-f]{5})[ \t]", text)
            if m and inside:
                offsets.append(int(m.group(1), 16))
                lines.append(current)
        return offsets, lines

    def line(self, offset):
        offsets, lines = self.listing
        i = bisect.bisect_right(offsets, offset) - 1
        return lines[i] if i >= 0 else 0

    def dispatch(self, code):
        """Offsets of the outer index table and jump table."""
        m = re.search(rb"\x0f\xb6\x80(....)[\x50-\x57]?\xff\x24\x85(....)", code[:200], re.S)
        return tuple(struct.unpack("<I", m.group(i))[0] - self.address for i in (1, 2))

    def blocks(self, code):
        """{first action of a case: (start, end)} in code order."""
        index_at, table_at = self.dispatch(code)
        index = code[index_at:index_at + self.count]
        # An unfinished owner can have fewer entries than the index bytes of
        # the pinned target suggest, so read only what the index refers to.
        table = [struct.unpack_from("<I", code, table_at + 4 * i)[0] if table_at + 4 * i + 4 <= len(code) else 0
                 for i in range(max(index) + 1)]
        default = collections.Counter(index).most_common(1)[0][0]
        cases = {}
        for k, i in enumerate(index):
            if i != default:
                cases.setdefault(table[i] - self.address, []).append(FIRST_ACTION + k)
        starts = sorted(set(cases) | {table[default] - self.address})
        return {cases[s][0]: (s, starts[j + 1] if j + 1 < len(starts) else table_at)
                for j, s in enumerate(starts) if s in cases}

    def instructions(self, code, lo, hi):
        out = []
        for i in md.disasm(code[lo:hi], self.address + lo):
            if i.mnemonic == "int3":
                break
            t = f"{i.mnemonic} {i.op_str}"
            if i.mnemonic[0] == "j" or i.mnemonic == "call":
                t = i.mnemonic
            t = re.sub(r"ptr \[0x[0-9a-f]+\]", "ptr [ABS]", t)
            t = re.sub(r"0x[0-9a-f]{6,}", "ABS", t)
            t = re.sub(r"esp( [+-] \w+)?\]", "esp]", t)
            out.append((i.address - self.address, t, i.size, i.op_str))
        return out

    def opcodes(self, x, y):
        return difflib.SequenceMatcher(
            None, [t[1] for t in x], [t[1] for t in y], autojunk=False).get_opcodes()


def summary(o):
    native, ours = o.blocks(o.native), o.blocks(o.ours)
    total = 0
    for case in sorted(set(native) | set(ours)):
        x = o.instructions(o.native, *native[case]) if case in native else []
        y = o.instructions(o.ours, *ours[case]) if case in ours else []
        bad = sum(max(i2 - i1, j2 - j1) for op, i1, i2, j1, j2 in o.opcodes(x, y) if op != "equal")
        total += bad
        if bad:
            sizes = [b[case][1] - b[case][0] if case in b else 0 for b in (native, ours)]
            print(f"{case}: native {sizes[0]} ours {sizes[1]} diff {bad}")
    print(f"total {total}; emitted {len(o.ours)} bytes, native payload {o.size}")


def show(o, case, limit):
    native, ours = o.blocks(o.native), o.blocks(o.ours)
    x = o.instructions(o.native, *native[case])
    y = o.instructions(o.ours, *ours[case])
    shown = 0
    for op, i1, i2, j1, j2 in o.opcodes(x, y):
        if op == "equal":
            continue
        line = o.line(y[min(j1, len(y) - 1)][0])
        at = o.address + x[min(i1, len(x) - 1)][0]
        print(f"-- source line {line}, native {at:x} ({i2 - i1}/{j2 - j1})")
        for t in x[i1:i2][:12]:
            print("   T", t[1])
        for t in y[j1:j2][:12]:
            print("   O", t[1])
        shown += 1
        if shown == limit:
            break


def check(o):
    native_end, ours_end = o.dispatch(o.native)[1], o.dispatch(o.ours)[1]
    x, y = o.instructions(o.native, 0, native_end), o.instructions(o.ours, 0, ours_end)
    literals, bad, bound = 0, [], collections.defaultdict(collections.Counter)
    for op, i1, i2, j1, j2 in o.opcodes(x, y):
        if op != "equal":
            continue
        for a, b in zip(x[i1:i2], y[j1:j2]):
            for offset in range(b[0], b[0] + b[2]):
                r = o.relocations.get(offset)
                if not r or r["same_section"]:
                    continue
                name = str(r["symbol"])
                encoded = struct.unpack_from("<I", o.native, a[0] + offset - b[0])[0]
                if r["type_id"] == coff.RELOCATION_IDS["DIR32"]:
                    target = encoded - struct.unpack_from("<I", o.raw, offset)[0]
                else:
                    target = o.address + a[0] + offset - b[0] + 4 + encoded
                target &= 0xFFFFFFFF
                m = re.match(r"__real@([0-9a-f]+)$", name)
                if not m:
                    bound[name][target] += 1
                    continue
                literals += 1
                want = bytes.fromhex(m.group(1))[::-1]
                got = coff.target_bytes(o.pe, target, len(want))
                if got != want:
                    fmt = "<d" if len(want) == 8 else "<f"
                    bad.append((o.line(b[0]), hex(o.address + a[0]),
                                struct.unpack(fmt, got)[0], struct.unpack(fmt, want)[0]))
    print(f"literal references {literals}, wrong values {len(bad)}")
    for line, at, native, ours in bad[:40]:
        print(f"  source line {line}, native {at}: native {native} ours {ours}")
    units = tomllib.loads((ROOT / "config/match-units.toml").read_text())["units"]
    known = collections.defaultdict(set)
    for unit in units.values():
        for symbol, address in unit.get("symbols", {}).items():
            known[symbol].add(address)
    problems = 0
    for name, targets in sorted(bound.items()):
        address = targets.most_common(1)[0][0]
        if len(targets) > 1:
            print("  MULTI", name, {hex(a): n for a, n in targets.items()})
            problems += 1
        if name in known and address not in known[name]:
            print("  DISAGREE", name, hex(address), "manifest", [hex(a) for a in known[name]])
            problems += 1
    print(f"bound symbols {len(bound)}, conflicts {problems}")
    orders = [[k for k, _ in sorted(o.blocks(c).items(), key=lambda kv: kv[1][0])]
              for c in (o.native, o.ours)]
    if orders[0] == orders[1]:
        print("case order matches")
    else:
        for op, i1, i2, j1, j2 in difflib.SequenceMatcher(None, *orders, autojunk=False).get_opcodes():
            if op != "equal":
                print("  case order", op, "native", orders[0][i1:i2], "ours", orders[1][j1:j2])


# ---- lockstep control-flow walk -------------------------------------------------
# Follows both programs together, ignoring block placement, and reports the first
# divergence on each path. Registers are abstracted; register-held constants are
# substituted back so that hoisted constants do not count as differences.

REGISTERS = {r: full for full, names in {
    "eax": "eax ax al ah", "ebx": "ebx bx bl", "ecx": "ecx cx cl",
    "edx": "edx dx dl", "edi": "edi di", "ebp": "ebp bp"}.items() for r in names.split()}
INVERSE = {"je": "jne", "jl": "jge", "jle": "jg", "jb": "jae", "jbe": "ja", "jp": "jnp"}
INVERSE.update({v: k for k, v in INVERSE.items()})
NUMBER = r"-?(0x)?[0-9a-f]+"


def normalise(i, constants):
    t = f"{i.mnemonic} {i.op_str}"
    t = re.sub(r"0x([4-9][0-9a-f]{5}|badf00d)\b", "ABS", t)
    t = re.sub(r"esp( [+-] \w+)?\]", "esp]", t)
    if t.startswith(("sub esp", "add esp")):
        t = t.split()[0] + " esp"
    parts = t.split(" ", 1)
    if len(parts) > 1:
        operands = parts[1].split(", ")
        for k, operand in enumerate(operands):
            r = REGISTERS.get(operand)
            if r and (k > 0 or parts[0] in ("push", "cmp")) and constants.get(r) is not None:
                operands[k] = str(constants[r])
            elif re.fullmatch(NUMBER, operand):
                operands[k] = str(int(operand, 0))
        t = parts[0] + " " + ", ".join(operands)
    return re.sub(r"\b(e?[abcd]x|[abcd][lh]|e?[sd]i|e?bp)\b", "R", t)


def track(i, constants):
    c = dict(constants)
    operands = i.op_str.split(", ")
    m = re.search(r"byte ptr \[e\w+ \+ (0x[0-9a-f]+)\]", i.op_str)
    if i.mnemonic == "movzx" and m and int(m.group(1), 16) > 0x400000:
        c["index"] = int(m.group(1), 16)
    if i.mnemonic == "cmp" and re.fullmatch(NUMBER, operands[-1]):
        c["bound"] = int(operands[-1], 0)
    if i.mnemonic == "cmp" and c.get(REGISTERS.get(operands[-1])) is not None:
        c["bound"] = c[REGISTERS[operands[-1]]]
    r = REGISTERS.get(operands[0]) if operands else None
    if i.mnemonic == "call":
        for k in ("eax", "ecx", "edx"):
            c.pop(k, None)
    elif r and i.mnemonic not in ("cmp", "test", "push"):
        value = None
        if i.mnemonic == "mov" and re.fullmatch(NUMBER, operands[1]):
            value = int(operands[1], 0)
        elif i.mnemonic == "xor" and operands[0] == operands[1]:
            value = 0
        elif i.mnemonic == "or" and operands[1] == "0xffffffff":
            value = -1
        elif i.mnemonic == "lea":
            m = re.fullmatch(r"\[(e\w+)(?: ([+-]) (\w+))?\]", operands[1])
            if m and constants.get(REGISTERS.get(m.group(1))) is not None:
                d = int(m.group(3), 0) if m.group(3) else 0
                value = constants[REGISTERS[m.group(1)]] + (-d if m.group(2) == "-" else d)
        if value is None:
            c.pop(r, None)
        else:
            c[r] = value
    return c


def flow(o):
    def decoder(code):
        cache = {}

        def at(a):
            if a not in cache:
                cache[a] = next(md.disasm(code[a - o.address:a - o.address + 16], a, 1))
            return cache[a]
        return at

    native_at, ours_at = decoder(o.native), decoder(o.ours)

    def word(code, a):
        return struct.unpack_from("<I", code, a - o.address)[0]

    def follow(at, a):
        for _ in range(20):
            i = at(a)
            if i.mnemonic == "jmp" and i.op_str.startswith("0x"):
                a = int(i.op_str, 16)
            elif (i.mnemonic == "nop" or (i.mnemonic == "mov" and i.op_str == "edi, edi") or (i.mnemonic == "lea" and re.fullmatch(r"(e..), \[\1\]", i.op_str))
                    or i.op_str.startswith("esp, [esp")):
                a += i.size
            else:
                return a
        return a

    def straight(at, a, c, n):
        out = []
        for _ in range(n):
            i = at(a)
            out.append((a, normalise(i, c), dict(c)))
            if i.mnemonic.startswith("j") or i.mnemonic == "ret":
                break
            c, a = track(i, c), a + i.size
        return out

    def resync(a, b, ca, cb):
        x, y = straight(native_at, a, ca, 12), straight(ours_at, b, cb, 12)
        for total in range(1, 14):
            for i in range(total + 1):
                j = total - i
                if i < len(x) and j < len(y) and [t for _, t, _ in x[i:i + 3]] == [t for _, t, _ in y[j:j + 3]]:
                    return x[i][0], y[j][0], x[i][2], y[j][2]
        return None

    blocks = o.blocks(o.native)
    seen, work, bad = set(), [(o.address, o.address, {}, {})], {}
    while work:
        a, b, ca, cb = work.pop()
        while True:
            a, b = follow(native_at, a), follow(ours_at, b)
            if (a, b) in seen:
                break
            seen.add((a, b))
            x, y = native_at(a), ours_at(b)
            tx, ty = normalise(x, ca), normalise(y, cb)
            if (x.mnemonic.startswith("j") and y.mnemonic.startswith("j")
                    and x.op_str.startswith("0x") and y.op_str.startswith("0x")):
                if x.mnemonic == y.mnemonic:
                    work.append((int(x.op_str, 16), int(y.op_str, 16), ca, cb))
                    a, b = a + x.size, b + y.size
                    continue
                if INVERSE.get(x.mnemonic) == y.mnemonic:
                    work.append((int(x.op_str, 16), b + y.size, ca, cb))
                    work.append((a + x.size, int(y.op_str, 16), ca, cb))
                    break
                bad.setdefault((a, b), (tx, ty))
                break
            if x.mnemonic == "jmp" and y.mnemonic == "jmp":
                tables = [re.search(r"\*4 \+ (0x[0-9a-f]+)", i.op_str) for i in (x, y)]
                if all(tables):
                    for k in range(ca.get("bound", 0) + 1):
                        ix = o.native[ca["index"] - o.address + k] if "index" in ca else k
                        iy = o.ours[cb["index"] - o.address + k] if "index" in cb else k
                        work.append((word(o.native, int(tables[0].group(1), 16) + 4 * ix),
                                     word(o.ours, int(tables[1].group(1), 16) + 4 * iy),
                                     {n: v for n, v in ca.items() if n != "index"},
                                     {n: v for n, v in cb.items() if n != "index"}))
                    break
            if not (x.mnemonic == "call" and y.mnemonic == "call") and tx != ty:
                bad.setdefault((a, b), (tx, ty))
                found = resync(a, b, ca, cb)
                if not found:
                    break
                a, b, ca, cb = found
                continue
            if x.mnemonic == "ret":
                break
            ca, cb = track(x, ca), track(y, cb)
            a, b = a + x.size, b + y.size
    print(f"instruction pairs {len(seen)}, divergences {len(bad)}")

    def case_of(a):
        return next((k for k, (lo, hi) in blocks.items() if lo <= a - o.address < hi), None)

    for line, case, a, x, y in sorted({(o.line(b - o.address), case_of(a) or 0, hex(a), x, y)
                                       for (a, b), (x, y) in bad.items()}):
        print(f"line {line} | action {case} | native {a} | {x} | {y}")


def lines(o):
    """One row per differing hunk: action, source line, native address, sizes, both sides."""
    native, ours = o.blocks(o.native), o.blocks(o.ours)
    for case in sorted(set(native) & set(ours)):
        x, y = o.instructions(o.native, *native[case]), o.instructions(o.ours, *ours[case])
        for op, i1, i2, j1, j2 in o.opcodes(x, y):
            if op == "equal":
                continue
            line = o.line(y[min(j1, len(y) - 1)][0])
            at = o.address + x[min(i1, len(x) - 1)][0]
            sides = ["; ".join(t[1].replace("dword ptr ", "").replace("ptr ", "") for t in part[:4])
                     for part in (x[i1:i2], y[j1:j2])]
            print(f"{case} L{line} {at:x} {i2 - i1}/{j2 - j1} T[{sides[0]}] O[{sides[1]}]")


def main():
    args = sys.argv[1:]
    if not args or args[0] not in OWNERS:
        sys.exit(__doc__ + "\nowners: " + ", ".join(OWNERS))
    o = Owner(args[0])
    if len(args) == 1:
        summary(o)
    elif args[1] == "--check":
        check(o)
    elif args[1] == "--flow":
        flow(o)
    elif args[1] == "--lines":
        lines(o)
    else:
        show(o, int(args[1]), int(args[2]) if len(args) > 2 else 8)


if __name__ == "__main__":
    main()

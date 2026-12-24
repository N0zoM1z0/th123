#!/usr/bin/env python3
"""Try one semantics-preserving source rewrite at a time on an unfinished owner.

usage: owner-sweep.py OWNER MODE [--list]
  exits    break <-> spelled-out copy of the statements after the inner switch,
           singles and pairs, on each differing action
  arms     swap the two arms of an if/else and negate the condition
  chains   reorder and regroup product chains inside differing actions
  assign   compound assignment <-> long form (a += b  <->  a = a + b)

Every candidate is compiled from a private copy under build/sweep/OWNER/ and kept
only if the owner's total of differing instructions drops. The tracked source is
never written; the best version is left in build/sweep/OWNER/MODE.cpp for review
with `diff`. Rewrites of float expressions and comparisons can change behaviour
or rounding (negated float comparisons, regrouped products): read what you take.
Compiles are serialised by the heavy-tool lock and run under nice; a full sweep
of a large owner takes from minutes to hours.
"""
import itertools
import os
import re
import subprocess
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
CASE = re.compile(r"^    (?:case (\d+):|default:)", re.M)


class Owner:
    def __init__(self, name, mode):
        self.name = name
        self.source = ROOT / f"src/characters/{name.capitalize()}ObjectUpdate.cpp"
        self.copy = ROOT / f"build/sweep/{name}/{mode}.cpp"
        self.copy.parent.mkdir(parents=True, exist_ok=True)
        self.env = dict(os.environ, OWNER_SRC=str(self.copy))

    def score(self, text):
        """(total differing instructions, set of differing actions)."""
        self.copy.write_text(text)
        out = subprocess.run(["nice", "-n", "10", sys.executable, str(ROOT / "scripts/owner-diff.py"), self.name],
                             cwd=ROOT, env=self.env, capture_output=True, text=True).stdout
        total = re.search(r"total (\d+)", out)
        if not total:
            return 10**9, set()
        return int(total[1]), {int(a) for a, b in re.findall(r"^(\d+): .*diff (\d+)", out, re.M) if int(b)}


def close(text, i):
    """Index just past the bracket matching the one at text[i]."""
    pair = {"(": ")", "[": "]", "{": "}"}[text[i]]
    depth = 0
    for j in range(i, len(text)):
        if text[j] == text[i]:
            depth += 1
        elif text[j] == pair:
            depth -= 1
            if depth == 0:
                return j + 1
    return len(text)


def case_at(text, position):
    last = None
    for m in CASE.finditer(text, 0, position):
        last = m
    return int(last[1]) if last and last[1] else None


def line_of(text, position):
    return text.count("\n", 0, position) + 1


# --- arms --------------------------------------------------------------------

def negate(condition):
    s = condition.strip()
    depth, relations = 0, []
    for k, ch in enumerate(s):
        depth += {"(": 1, ")": -1}.get(ch, 0)
        if depth == 0 and s[k:k + 2] in ("&&", "||"):
            return f"!({s})"
        if depth == 0 and s[k:k + 2] in ("==", "!="):
            relations.append(k)
    if len(relations) == 1:
        k = relations[0]
        return s[:k] + ("!=" if s[k:k + 2] == "==" else "==") + s[k + 2:]
    if s.startswith("!(") and close(s, 1) == len(s):
        return s[2:-1]
    if re.fullmatch(r"![\w.>\-]+(\(.*\))?", s):
        return s[1:]
    if re.fullmatch(r"[\w.\->]+(\(.*\))?", s):
        return "!" + s
    return f"!({s})"


def arm_sites(text):
    out = []
    for m in re.finditer(r"\bif \(", text):
        p = m.end() - 1
        q = close(text, p) - 1
        then = re.compile(r"\)[\s\\]*\{").match(text, q)
        if not then:
            continue
        a = then.end() - 1
        b = close(text, a) - 1
        other = re.compile(r"\}[\s\\]*else[\s\\]*\{").match(text, b)
        if not other:
            continue
        c = other.end() - 1
        out.append((p + 1, q, a, b, c, close(text, c) - 1))
    return out


def swap_arms(text, site):
    p, q, a, b, c, d = site
    return (text[:p] + negate(text[p:q]) + text[q:a] + text[c:d + 1]
            + text[b + 1:c] + text[a:b + 1] + text[d + 1:])


# --- assign ------------------------------------------------------------------

TARGET = r"(?:(?:\b\w+(?:->|\.))*\b\w+(?:\[\w+\])?)"
COMPOUND = re.compile(rf"(?<![\w.>\]])({TARGET}) ([+\-*])= ([^;=]+);")
LONG = re.compile(rf"(?<![\w.>\]])({TARGET}) = \1 ([+\-*]) ([^;+\-*/?]+);")


def assign_sites(text):
    start = text.index("::update_action_state")
    out = []
    for m in COMPOUND.finditer(text, start):
        value = m[3] if re.fullmatch(r"[\w.\->\[\]]+|[\w.]+\(.*\)", m[3]) else f"({m[3]})"
        out.append((m.start(), m.end(), f"{m[1]} = {m[1]} {m[2]} {value};"))
    for m in LONG.finditer(text, start):
        out.append((m.start(), m.end(), f"{m[1]} {m[2]}= {m[3]};"))
    return sorted(out)


# --- chains ------------------------------------------------------------------

NAME = re.compile(r"[A-Za-z_]\w*(?:(?:->|\.|::)[A-Za-z_]\w*)*")
NUMBER = re.compile(r"\d+(?:\.\d+)?f?")
STAR = re.compile(r"\s*\*(?![=/])\s*")


def factor(text, i):
    """End of the primary expression starting at i, or None."""
    if i >= len(text):
        return None
    if text[i] == "(":
        return close(text, i)
    m = NAME.match(text, i)
    if not m:
        m = NUMBER.match(text, i)
        return m.end() if m else None
    j = m.end()
    if m[0] == "static_cast":
        j = text.index(">", j) + 1
    while j < len(text):
        if text[j] in "([":
            j = close(text, j)
        elif text.startswith("->", j) or text[j] == ".":
            n = NAME.match(text, j + (2 if text[j] == "-" else 1))
            if not n:
                break
            j = n.end()
        else:
            break
    return j


def chains(text, i=0):
    while i < len(text):
        starts = text[i] == "(" or text[i].isalnum() or text[i] == "_"
        if not starts or (i and (text[i - 1].isalnum() or text[i - 1] in "_.>")):
            i += 1
            continue
        end = factor(text, i)
        if end is None:
            i += 1
            continue
        parts = [text[i:end]]
        while True:
            star = STAR.match(text, end)
            after = factor(text, star.end()) if star else None
            if after is None:
                break
            parts.append(text[star.end():after])
            end = after
        if len(parts) > 1:
            yield i, end, parts
            i = end
        else:
            i += 1


def regroupings(parts):
    flat = []
    for p in parts:
        inner = list(chains(p[1:-1])) if p.startswith("(") and close(p, 0) == len(p) else []
        whole = len(inner) == 1 and inner[0][0] == 0 and inner[0][1] == len(p) - 2
        flat += inner[0][2] if whole else [p]
    if len(flat) > 4:
        flat = parts
    seen = {" * ".join(parts)}
    for order in itertools.permutations(flat):
        candidates = [" * ".join(order)]
        for k in range(len(order) - 1) if len(order) > 2 else ():
            candidates.append(" * ".join([*order[:k], f"({order[k]} * {order[k + 1]})", *order[k + 2:]]))
        for c in candidates:
            if c not in seen:
                seen.add(c)
                yield c


# --- exits -------------------------------------------------------------------

def exit_variants(text, case):
    """(description, new text) for one or two exit flips of an action."""
    head = re.search(rf"^    case {case}:", text, re.M)
    if not head:
        return
    after = CASE.search(text, head.end())
    a, b = head.start(), after.start() if after else len(text)
    part = text[a:b]
    sw = part.find("\n        switch (sequence_index_13e) {")
    end = part.find("\n        }\n", sw + 10)
    if sw < 0 or end < 0:
        return
    tail = [l.strip() for l in part[end + 10:].split("\n") if l.strip()]
    if not tail:
        return
    inline = "{ " + " ".join(tail) + " }"
    spelled = r"\{ " + r"\s+".join(map(re.escape, " ".join(tail).split())) + r" \}"
    block = r"(?<=\n)[ ]+" + r"\n[ ]+".join(map(re.escape, tail)) + r"(?=\n        case |\n        \})"
    spots = [m for m in re.finditer(rf"\bbreak;|{spelled}|{block}", part[:end + 10]) if m.start() > sw]
    sizes = (1, 2) if len(spots) <= 14 else (1,)
    for n in sizes:
        for chosen in itertools.combinations(range(len(spots)), n):
            out = part
            for k in reversed(chosen):
                m = spots[k]
                indent = " " * (len(m[0]) - len(m[0].lstrip()))
                new = indent + inline if m[0].lstrip() == "break;" else indent + "break;"
                out = out[:m.start()] + new + out[m.end():]
            yield f"action {case} exits {chosen}", text[:a] + out + text[b:]


# --- driver ------------------------------------------------------------------

def candidates(mode, text, differing, index):
    """Rewrites of site `index`, or None past the last site."""
    if mode == "arms":
        sites = arm_sites(text)
        if index >= len(sites):
            return None
        s = sites[index]
        return [(f"line {line_of(text, s[0])} arms of {text[s[0]:s[1]]!r}", swap_arms(text, s))]
    if mode == "assign":
        sites = assign_sites(text)
        if index >= len(sites):
            return None
        a, b, new = sites[index]
        return [(f"line {line_of(text, a)} {text[a:b]!r} -> {new!r}", text[:a] + new + text[b:])]
    if mode == "chains":
        start = text.index("::update_action_state")
        sites = [s for s in chains(text, start) if case_at(text, s[0]) in differing]
        if index >= len(sites):
            return None
        a, b, parts = sites[index]
        return [(f"line {line_of(text, a)} {text[a:b]!r} -> {new!r}", text[:a] + new + text[b:])
                for new in regroupings(parts)]
    order = sorted(differing)
    if index >= len(order):
        return None
    return exit_variants(text, order[index])


def main():
    args = [a for a in sys.argv[1:] if a != "--list"]
    if len(args) != 2 or args[1] not in ("exits", "arms", "chains", "assign"):
        sys.exit(__doc__)
    owner = Owner(*args)
    mode = args[1]
    text = owner.source.read_text()
    best, differing = owner.score(text)
    if best == 10**9:
        sys.exit("the unchanged source does not compile or compare; run owner-diff.py first")
    print(f"base {best}, differing actions {sorted(differing)}", flush=True)
    index = 0
    while (todo := candidates(mode, text, differing, index)) is not None:
        for what, new in todo:
            if "--list" in sys.argv:
                print(what)
                continue
            total, bad = owner.score(new)
            if total < best:
                print(f"{what} : {best} -> {total}", flush=True)
                best, differing, text = total, bad, new
                break
        index += 1
        if index % 10 == 0:
            print(f"at site {index}, best {best}", flush=True)
    owner.copy.write_text(text)
    print(f"done {best}; best source in {owner.copy.relative_to(ROOT)}")


if __name__ == "__main__":
    main()

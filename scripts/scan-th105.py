#!/usr/bin/env python3
"""Cross-game lead scanner: match verified TH105 v1.06a exact functions against TH123 v1.10a.

This produces structural leads only (stored in .analysis/th105-leads.json).
Every candidate must still be independently compiled, relocation-reconciled,
and verified zero-difference by scripts/replay-exact-units.py.
"""
from __future__ import annotations

from pathlib import Path
import argparse
import csv
import json
import struct
import tomllib
import capstone
import pefile

ROOT = Path(__file__).resolve().parents[1]


def load_pe_text(path: Path) -> tuple[pefile.PE, bytes, int]:
    pe = pefile.PE(str(path), fast_load=True)
    sec = pe.sections[0]
    data = sec.get_data()[: sec.Misc_VirtualSize]
    base = pe.OPTIONAL_HEADER.ImageBase + sec.VirtualAddress
    return pe, data, base


def mask_relocatable_bytes(code: bytes, va: int, md: capstone.Cs) -> set[int]:
    """Identify 4-byte immediate / displacement / relative-target fields that shift across builds."""
    skip: set[int] = set()
    for insn in md.disasm(code, va):
        off = insn.address - va
        raw = insn.bytes
        size = insn.size
        # E8 / E9 rel32 call/jmp
        if size == 5 and raw[0] in (0xE8, 0xE9):
            skip.update(range(off + 1, off + 5))
            continue
        # 0F 80..8F rel32 jcc
        if size == 6 and raw[0] == 0x0F and 0x80 <= raw[1] <= 0x8F:
            skip.update(range(off + 2, off + 6))
            continue
        # Any 4-byte operand whose value falls inside TH105 image [0x00400000, 0x00720000)
        for i in range(size - 3):
            val = struct.unpack_from("<I", raw, i)[0]
            if 0x00400000 <= val < 0x00750000:
                skip.update(range(off + i, off + i + 4))
    return skip


def longest_unmasked_run(size: int, skip: set[int]) -> tuple[int, int] | None:
    best = (0, 0)
    cur = 0
    for i in range(size + 1):
        if i == size or i in skip:
            if i - cur > best[1] - best[0]:
                best = (cur, i)
            cur = i + 1
    return best if best[1] - best[0] >= 8 else None


def main() -> int:
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument(
        "--th105-root",
        type=Path,
        default=ROOT.parent.parent / "th105-reconstruction/th105",
    )
    parser.add_argument("--min-size", type=int, default=16)
    args = parser.parse_args()
    th105 = args.th105_root.resolve()

    pe105, text105, base105 = load_pe_text(th105 / "resources/th105.exe")
    pe123, text123, base123 = load_pe_text(ROOT / "resources/th123.exe")

    md = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_32)

    matches_csv = list(csv.DictReader((th105 / "config/matches.csv").open(encoding="utf-8")))
    units_toml = tomllib.loads((th105 / "config/match-units.toml").read_text(encoding="utf-8"))["units"]

    unit_source: dict[str, tuple[str, str, bool]] = {}
    for uname, udata in units_toml.items():
        if isinstance(udata, dict):
            unit_source[uname] = (
                str(udata.get("source", "")),
                str(udata.get("profile", "")),
                bool(udata.get("enable_gs", False)),
            )

    findings = []
    exact_raw_count = 0
    structural_count = 0
    examined = 0

    for row in matches_csv:
        if row.get("status") != "matching":
            continue
        size = int(row["size"])
        if size < args.min_size:
            continue
        addr105 = int(row["address"], 0)
        off105 = addr105 - base105
        if off105 < 0 or off105 + size > len(text105):
            continue
        code = text105[off105 : off105 + size]
        examined += 1

        # 1. Fast exact raw byte match first
        raw_hits = []
        pos = 0
        while (pos := text123.find(code, pos)) >= 0:
            raw_hits.append(base123 + pos)
            pos += 1
            if len(raw_hits) >= 8:
                break

        src, prof, gs = unit_source.get(row["unit"], ("", "", False))

        if raw_hits:
            exact_raw_count += 1
            findings.append(
                {
                    "match_kind": "raw-identical",
                    "name": row["name"],
                    "th105_address": row["address"],
                    "th105_unit": row["unit"],
                    "th105_source": src,
                    "th105_enable_gs": gs,
                    "size": size,
                    "th123_hits": [f"0x{h:08X}" for h in raw_hits],
                    "unique": len(raw_hits) == 1,
                }
            )
            continue

        # 2. Relocation-masked structural match
        skip = mask_relocatable_bytes(code, addr105, md)
        run = longest_unmasked_run(size, skip)
        if run is None:
            continue
        left, right = run
        needle = code[left:right]
        check_indices = [i for i in range(size) if i not in skip]
        struct_hits = []
        pos = 0
        while (pos := text123.find(needle, pos)) >= 0:
            start = pos - left
            pos += 1
            if start < 0 or start + size > len(text123):
                continue
            if all(text123[start + i] == code[i] for i in check_indices):
                struct_hits.append(base123 + start)
                if len(struct_hits) >= 16:
                    break

        if struct_hits:
            structural_count += 1
            findings.append(
                {
                    "match_kind": "reloc-masked-exact",
                    "name": row["name"],
                    "th105_address": row["address"],
                    "th105_unit": row["unit"],
                    "th105_source": src,
                    "th105_enable_gs": gs,
                    "size": size,
                    "th123_hits": [f"0x{h:08X}" for h in struct_hits],
                    "unique": len(struct_hits) == 1,
                }
            )

    findings.sort(key=lambda r: (r["unique"], r["size"]), reverse=True)
    out_path = ROOT / ".analysis/th105-leads.json"
    out_path.parent.mkdir(parents=True, exist_ok=True)
    summary = {
        "examined_th105_exact": examined,
        "raw_identical": exact_raw_count,
        "reloc_masked_exact": structural_count,
        "total_matched_functions": len(findings),
        "total_matched_bytes": sum(r["size"] for r in findings),
        "unique_matched_functions": sum(1 for r in findings if r["unique"]),
        "unique_matched_bytes": sum(r["size"] for r in findings if r["unique"]),
        "findings": findings,
    }
    out_path.write_text(json.dumps(summary, indent=2) + "\n", encoding="utf-8")

    print(
        f"Examined {examined} TH105 exact functions (>= {args.min_size} B):\n"
        f"  raw-identical:      {exact_raw_count}\n"
        f"  reloc-masked-exact: {structural_count}\n"
        f"  TOTAL matched:      {len(findings)} functions ({summary['total_matched_bytes']:,} bytes)\n"
        f"  UNIQUE hits:        {summary['unique_matched_functions']} functions ({summary['unique_matched_bytes']:,} bytes)"
    )
    print("\nTop 35 largest UNIQUE hits:")
    for r in [f for f in findings if f["unique"]][:35]:
        print(
            f"  {r['th123_hits'][0]}  {r['size']:6d} B  [{r['match_kind']:18s}]  "
            f"{r['name']}  ({r['th105_source']})"
        )
    return 0


if __name__ == "__main__":
    raise SystemExit(main())

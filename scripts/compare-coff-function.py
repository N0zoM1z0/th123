#!/usr/bin/env python3
"""Strict, fail-closed VC8 COFF function oracle for TH123 v1.10a.

Features:
- Verifies canonical resources/th123.exe identity (size + SHA-256).
- Extracts full COFF COMDAT function extent (including switch jump/index tables
  when compare_size covers the switch payload).
- For opt-in VC8 EH owners, verifies the complete code COMDAT and both
  complete associative EH sections.
- Handles >65535 relocations (IMAGE_SCN_LNK_NRELOC_OVFL).
- Deterministically replays same-section (switch table / jump table) relocations
  without masking a single byte.
- Resolves external DIR32/REL32 relocations from declared `symbols` map and/or
  explicit `relocations` entries; fails closed on any undeclared relocation.
- Verifies COFF-defined constant literals (__real@..., __xmm@..., ??_C@...)
  byte-for-byte against the resolved PE target bytes.
- Verifies trailing COMDAT alignment bytes in [compare_size : comdat_len) are
  pure VC8 alignment padding (0xCC / 0x90) if compare_size < comdat_len.
"""
from __future__ import annotations

import argparse
import hashlib
import json
from pathlib import Path
import struct
import tomllib

from msvc_symbols import source_name_hint

ROOT = Path(__file__).resolve().parents[1]
TARGET = ROOT / "resources" / "th123.exe"
TARGET_MANIFEST = ROOT / "config" / "target.toml"
UNITS_MANIFEST = ROOT / "config" / "match-units.toml"
RELOCATION_IDS = {"DIR32": 0x0006, "REL32": 0x0014}
IMAGE_SCN_LNK_NRELOC_OVFL = 0x01000000


def c_string(data: bytes) -> str:
    return data.split(b"\0", 1)[0].decode("ascii", errors="replace")


def symbol_name(raw: bytes, strings: bytes) -> str:
    if raw[:4] == b"\0\0\0\0":
        offset = struct.unpack_from("<I", raw, 4)[0]
        if not 4 <= offset < len(strings):
            raise ValueError(f"invalid COFF string-table offset {offset}")
        return c_string(strings[offset:])
    return c_string(raw)


def coff_object(
    path: Path,
) -> tuple[bytes, list[dict[str, object]], dict[int, dict[str, object]]]:
    data = path.read_bytes()
    if len(data) < 20:
        raise ValueError("truncated COFF object")
    machine, section_count, _, symbol_offset, symbol_count, optional_size, _ = (
        struct.unpack_from("<HHIIIHH", data, 0)
    )
    if machine != 0x14C or optional_size != 0:
        raise ValueError("expected a normal i386 COFF object, not LTCG or PE")
    sections = []
    for index in range(section_count):
        offset = 20 + index * 40
        if offset + 40 > len(data):
            raise ValueError("truncated COFF section table")
        fields = struct.unpack_from("<8sIIIIIIHHI", data, offset)
        reloc_offset = fields[5]
        reloc_count = fields[7]
        flags = fields[9]
        if (flags & IMAGE_SCN_LNK_NRELOC_OVFL) and reloc_count == 0xFFFF:
            actual_count = struct.unpack_from("<I", data, reloc_offset)[0]
            reloc_offset += 10
            reloc_count = actual_count - 1
        sections.append(
            {
                "name": c_string(fields[0]),
                "size": fields[3],
                "raw_offset": fields[4],
                "reloc_offset": reloc_offset,
                "reloc_count": reloc_count,
                "flags": flags,
            }
        )
    strings_offset = symbol_offset + symbol_count * 18
    if strings_offset + 4 > len(data):
        raise ValueError("truncated COFF symbol table")
    strings_size = struct.unpack_from("<I", data, strings_offset)[0]
    if strings_size < 4 or strings_offset + strings_size > len(data):
        raise ValueError("invalid COFF string table")
    strings = data[strings_offset : strings_offset + strings_size]
    symbols: dict[int, dict[str, object]] = {}
    raw_index = 0
    while raw_index < symbol_count:
        offset = symbol_offset + raw_index * 18
        raw_name, value, section, type_id, storage, aux_count = struct.unpack_from(
            "<8sIhHBB", data, offset
        )
        if section > section_count:
            raise ValueError("COFF symbol references an unknown section")
        if offset + 18 * (aux_count + 1) > strings_offset:
            raise ValueError("truncated COFF auxiliary symbol records")
        aux = data[offset + 18 : offset + 18 * (aux_count + 1)]
        symbols[raw_index] = {
            "name": symbol_name(raw_name, strings),
            "value": value,
            "section": section,
            "type": type_id,
            "storage": storage,
            "aux_count": aux_count,
            "aux": aux,
        }
        raw_index += 1 + aux_count
    return data, sections, symbols


def section_relocations(
    data: bytes, section: dict[str, object], symbols: dict[int, dict[str, object]]
) -> list[dict[str, object]]:
    relocs = []
    base = int(section["reloc_offset"])
    for index in range(int(section["reloc_count"])):
        rva, target_index, type_id = struct.unpack_from("<IIH", data, base + index * 10)
        target = symbols.get(target_index)
        if target is None:
            raise ValueError(f"relocation references an auxiliary symbol index {target_index}")
        relocs.append(
            {
                "rva": rva,
                "type_id": type_id,
                "type": next(
                    (k for k, v in RELOCATION_IDS.items() if v == type_id),
                    f"0x{type_id:04X}",
                ),
                "target": target,
            }
        )
    return relocs


def coff_defined_data_bytes(
    data: bytes, sections: list[dict[str, object]], sym: dict[str, object]
) -> bytes | None:
    sec_num = int(sym["section"])
    if sec_num <= 0:
        return None
    sec = sections[sec_num - 1]
    flags = int(sec["flags"])
    if flags & 0x80:  # IMAGE_SCN_CNT_UNINITIALIZED_DATA (BSS)
        return None
    raw_off = int(sec["raw_offset"])
    sec_sz = int(sec["size"])
    if raw_off == 0 or sec_sz == 0:
        return None
    val = int(sym["value"])
    name = str(sym["name"])
    # For single-item COMDAT constants (__real@, __xmm@, ??_C@), the whole section
    # or exact width is the literal value.
    if name.startswith("__real@"):
        hex_part = name[len("__real@") :]
        if len(hex_part) == 8:
            width = 4
        elif len(hex_part) == 16:
            width = 8
        else:
            width = sec_sz - val
        return data[raw_off + val : raw_off + val + width]
    if name.startswith("__xmm@"):
        return data[raw_off + val : raw_off + val + 16]
    if name.startswith("??_C@"):
        # NUL-terminated string literal in COMDAT .rdata
        raw = data[raw_off + val : raw_off + sec_sz]
        if len(raw) >= 2 and raw[-2:] == b"\0\0":
            # could be UTF-16LE or padded ASCII; check if ??_C@_1 (wide) vs ??_C@_0 (narrow)
            if name.startswith("??_C@_0"):
                nul = raw.find(b"\0")
                return raw[: nul + 1] if nul >= 0 else raw
        elif name.startswith("??_C@_0"):
            nul = raw.find(b"\0")
            return raw[: nul + 1] if nul >= 0 else raw
        return raw
    return None


def object_functions(path: Path, contains: str = "") -> list[dict[str, object]]:
    data, sections, symbols = coff_object(path)
    needle = contains.lower()
    defined = [
        symbol
        for symbol in symbols.values()
        if int(symbol["section"]) > 0
        and int(symbol["type"]) == 0x20
        and int(sections[int(symbol["section"]) - 1]["flags"]) & 0x20
    ]
    funcs_per_sec: dict[int, int] = {}
    for s in defined:
        sn = int(s["section"])
        funcs_per_sec[sn] = funcs_per_sec.get(sn, 0) + 1
    result = []
    for symbol in defined:
        name = str(symbol["name"])
        if needle and needle not in name.lower():
            continue
        sn = int(symbol["section"])
        sec = sections[sn - 1]
        aux_size = 0
        if int(symbol["aux_count"]) >= 1 and len(symbol["aux"]) >= 8:
            aux_size = struct.unpack_from("<I", symbol["aux"], 4)[0]
        comdat_size = (
            int(sec["size"])
            if funcs_per_sec[sn] == 1 and int(symbol["value"]) == 0 and (int(sec["flags"]) & 0x1000)
            else None
        )
        size = comdat_size if comdat_size is not None else (aux_size or None)
        result.append(
            {
                "symbol": name,
                "source_name_hint": source_name_hint(name),
                "size": size,
                "aux_size": aux_size or None,
                "comdat_size": comdat_size,
                "section": sec["name"],
                "section_number": sn,
                "section_offset": int(symbol["value"]),
                "relocation_count": int(sec["reloc_count"]),
            }
        )
    result.sort(key=lambda r: (int(r["section_number"]), int(r["section_offset"]), str(r["symbol"])))
    return result


def object_function(
    path: Path, wanted: str, *, eh_layout: str | None = None
) -> tuple[bytearray, list[dict[str, object]], int, bytes, list[dict[str, object]]]:
    """Return (code_bytes, relocations, func_sec_num, coff_data, sections)."""
    data, sections, symbols = coff_object(path)
    matches = [
        symbol
        for symbol in symbols.values()
        if symbol["name"] == wanted and int(symbol["section"]) > 0
    ]
    if len(matches) != 1:
        raise ValueError(f"expected one defined symbol {wanted!r}, found {len(matches)}")
    symbol = matches[0]
    sec_num = int(symbol["section"])
    section = sections[sec_num - 1]
    if int(symbol["type"]) != 0x20 or not (int(section["flags"]) & 0x20):
        raise ValueError("selected COFF symbol is not a code function")

    sec_funcs = [
        s for s in symbols.values() if int(s["section"]) == sec_num and int(s["type"]) == 0x20
    ]
    is_single_comdat = (
        len(sec_funcs) == 1
        and int(symbol["value"]) == 0
        and bool(int(section["flags"]) & 0x1000)
    )
    if eh_layout is not None:
        from coff_eh import owned_sections

        owned_sections(sections, symbols, symbol, eh_layout)
        size = int(section["size"])
    elif is_single_comdat:
        size = int(section["size"])
    elif int(symbol["aux_count"]) >= 1 and len(symbol["aux"]) >= 8:
        size = struct.unpack_from("<I", symbol["aux"], 4)[0]
    else:
        size = 0
    if not size:
        raise ValueError("function symbol lacks a usable definition extent")

    func_val = int(symbol["value"])
    start = int(section["raw_offset"]) + func_val
    section_end = int(section["raw_offset"]) + int(section["size"])
    if start + size > section_end or section_end > len(data):
        raise ValueError("function extends beyond its COFF section")
    code = bytearray(data[start : start + size])

    relocations = []
    eh_fields: set[int] = set()
    for raw_rel in section_relocations(data, section, symbols):
        local = int(raw_rel["rva"]) - func_val
        if not 0 <= local < size:
            if eh_layout is not None:
                raise ValueError("relocation outside the EH COMDAT")
            continue
        if local + 4 > size:
            raise ValueError("relocation leaves the COFF function extent")
        if eh_layout is not None:
            field = set(range(local, local + 4))
            if field & eh_fields:
                raise ValueError("overlapping EH relocations")
            eh_fields.update(field)
        tsym = raw_rel["target"]
        same_sec = int(tsym["section"]) == sec_num
        relocations.append(
            {
                "offset": local,
                "type_id": raw_rel["type_id"],
                "type": raw_rel["type"],
                "symbol": str(tsym["name"]),
                "same_section": same_sec,
                "target_sym_value": int(tsym["value"]) - func_val if same_sec else int(tsym["value"]),
                "target_sym": tsym,
            }
        )
    return code, relocations, sec_num, data, sections


def verified_target() -> bytes:
    with TARGET_MANIFEST.open("rb") as stream:
        expected = tomllib.load(stream)["target"]
    data = TARGET.read_bytes()
    digest = hashlib.sha256(data).hexdigest()
    if len(data) != int(expected["size"]) or digest != expected["sha256"]:
        raise ValueError(f"target identity mismatch: size={len(data)} sha256={digest}")
    return data


def target_bytes(data: bytes, address: int, size: int, allow_virtual_zero: bool = False) -> bytes:
    pe = struct.unpack_from("<I", data, 0x3C)[0]
    if data[pe : pe + 4] != b"PE\0\0":
        raise ValueError("target lacks a PE signature")
    section_count = struct.unpack_from("<H", data, pe + 6)[0]
    optional_size = struct.unpack_from("<H", data, pe + 20)[0]
    optional = pe + 24
    image_base = struct.unpack_from("<I", data, optional + 28)[0]
    rva = address - image_base
    for index in range(section_count):
        offset = optional + optional_size + index * 40
        _, virtual_size, section_rva, raw_size, raw_offset = struct.unpack_from(
            "<8sIIII", data, offset
        )
        mapped_size = max(virtual_size, raw_size)
        if section_rva <= rva and rva + size <= section_rva + mapped_size:
            relative = rva - section_rva
            if relative + size <= raw_size:
                return data[raw_offset + relative : raw_offset + relative + size]
            if allow_virtual_zero:
                raw_part = (
                    data[raw_offset + relative : raw_offset + raw_size]
                    if relative < raw_size
                    else b""
                )
                return raw_part + b"\0" * (size - len(raw_part))
            raise ValueError(f"target extent 0x{address:08X}+{size} leaves section raw data")
    raise ValueError(f"target extent 0x{address:08X}+{size} is outside PE sections")


def verify_literal_symbol(
    pe_data: bytes,
    coff_data: bytes,
    sections: list[dict[str, object]],
    sym: dict[str, object],
    target_va: int,
    addend: int,
) -> None:
    lit = coff_defined_data_bytes(coff_data, sections, sym)
    if lit is None:
        return
    name = str(sym["name"])
    # For __real@ symbols, also verify the COFF bytes match the hex digits encoded in the name.
    if name.startswith("__real@"):
        hex_part = name[len("__real@") :]
        if len(hex_part) in (8, 16):
            expected_from_name = int(hex_part, 16).to_bytes(len(hex_part) // 2, "little")
            if lit != expected_from_name:
                raise ValueError(f"COFF literal {name} bytes {lit.hex()} != {expected_from_name.hex()}")
    # The relocation's addend selects a byte within the constant, not a
    # different constant base. Verify the entire original literal and reject
    # out-of-range interior references. The caller still replays target_va +
    # addend and compares the complete resulting instruction bytes.
    if not 0 <= addend < len(lit):
        raise ValueError(f"literal relocation addend leaves {name}: 0x{addend:X}")
    pe_lit = target_bytes(pe_data, target_va, len(lit))
    if pe_lit != lit:
        raise ValueError(
            f"literal mismatch for {name} at 0x{target_va:08X}: "
            f"coff={lit.hex()} target={pe_lit.hex()}"
        )


def compare_unit(name: str) -> dict[str, object]:
    with UNITS_MANIFEST.open("rb") as stream:
        manifest = tomllib.load(stream)
    units = manifest.get("units", {})
    if not isinstance(units, dict) or name not in units or not isinstance(units[name], dict):
        raise ValueError(f"unknown match unit {name!r}")
    unit = units[name]
    if unit.get("artifact_kind", "coff") != "coff":
        raise ValueError(f"unsupported artifact_kind {unit.get('artifact_kind')!r}")

    size = int(unit["size"])
    compared_size = int(unit.get("compare_size", size))
    if compared_size < size:
        raise ValueError("compare_size is smaller than size")
    object_path = (ROOT / str(unit["object"])).resolve()
    object_path.relative_to((ROOT / "build").resolve())

    eh = unit.get("coff_eh")
    code, actual_relocs, _, coff_data, sections = object_function(
        object_path, str(unit["symbol"]), eh_layout=eh.get("layout", "inline-catch") if eh is not None else None
    )
    if eh is not None and len(code) != compared_size:
        raise ValueError("EH owner must use its full COMDAT extent")
    if len(code) < compared_size:
        raise ValueError(
            f"object function size {len(code)} is smaller than compare_size {compared_size}"
        )
    if len(code) > compared_size:
        trailing = code[compared_size:]
        if not all(b in (0xCC, 0x90) for b in trailing):
            raise ValueError(
                f"object function size {len(code)} exceeds compare_size {compared_size} "
                f"with non-padding trailing bytes: {trailing[:16].hex()}"
            )
        code = code[:compared_size]

    symbol_map: dict[str, int] = {
        str(k): int(v) for k, v in dict(unit.get("symbols", {})).items()
    }
    per_offset: dict[tuple[int, int, str], int] = {}
    for raw in unit.get("relocations", []):
        kind = str(raw["type"])
        if kind not in RELOCATION_IDS:
            raise ValueError(f"unsupported relocation type {kind!r}")
        key = (int(raw["offset"]), RELOCATION_IDS[kind], str(raw["symbol"]))
        per_offset[key] = int(raw["target"])

    address = int(unit["target_address"])
    pe_data = verified_target()
    original = target_bytes(pe_data, address, compared_size)

    replayed = []
    used_offsets: set[tuple[int, int, str]] = set()
    used_symbols: set[str] = set()

    for rel in actual_relocs:
        offset = int(rel["offset"])
        if offset >= compared_size:
            raise ValueError(f"relocation at 0x{offset:X} falls in trailing padding")
        type_id = int(rel["type_id"])
        sym_name = str(rel["symbol"])
        if type_id not in (RELOCATION_IDS["DIR32"], RELOCATION_IDS["REL32"]):
            raise ValueError(f"unsupported COFF relocation type {rel['type']} at 0x{offset:X}")

        addend = struct.unpack_from("<I", code, offset)[0]

        if rel["same_section"]:
            resolved_va = address + int(rel["target_sym_value"]) + addend
            source_kind = "same-section"
        else:
            key = (offset, type_id, sym_name)
            if key in per_offset:
                target_va = per_offset[key]
                used_offsets.add(key)
                source_kind = "explicit-offset"
            elif sym_name in symbol_map:
                target_va = symbol_map[sym_name]
                used_symbols.add(sym_name)
                source_kind = "symbol-map"
            else:
                raise ValueError(
                    f"undeclared external relocation at 0x{offset:X}: {rel['type']} {sym_name}"
                )
            verify_literal_symbol(pe_data, coff_data, sections, rel["target_sym"], target_va, addend)
            resolved_va = target_va + addend

        if type_id == RELOCATION_IDS["DIR32"]:
            patched = resolved_va & 0xFFFFFFFF
        else:
            patched = (resolved_va - (address + offset + 4)) & 0xFFFFFFFF
        struct.pack_into("<I", code, offset, patched)
        replayed.append(
            {
                "offset": f"0x{offset:X}",
                "type": rel["type"],
                "symbol": sym_name,
                "target": f"0x{resolved_va & 0xFFFFFFFF:08X}",
                "addend": f"0x{addend:08X}",
                "kind": source_kind,
            }
        )

    unused_offsets = set(per_offset) - used_offsets
    if unused_offsets:
        raise ValueError(f"unused explicit relocations in manifest: {sorted(unused_offsets)!r}")
    unused_syms = set(symbol_map) - used_symbols
    if unused_syms:
        raise ValueError(f"unused symbols in manifest: {sorted(unused_syms)!r}")

    differences = [
        {"offset": f"0x{i:X}", "object": left, "target": right}
        for i, (left, right) in enumerate(zip(code, original))
        if left != right
    ]
    coverage_diffs = sum(int(row["offset"], 0) < size for row in differences)
    associated = {}
    if eh is not None:
        from coff_eh import compare_associations

        data, eh_sections, symbols = coff_object(object_path)
        associated["coff_eh"] = compare_associations(
            data, eh_sections, symbols, unit, pe_data,
            target_bytes=target_bytes, section_relocations=section_relocations,
            verify_literal_symbol=verify_literal_symbol,
        )
    return {
        **associated,
        "unit": name,
        "artifact_kind": "coff",
        "result": "exact" if not differences else "mismatch",
        "symbol": str(unit["symbol"]),
        "target_address": f"0x{address:08X}",
        "size": size,
        "matched_bytes": size - coverage_diffs,
        "compared_size": compared_size,
        "matched_compared_bytes": compared_size - len(differences),
        "object": str(object_path.relative_to(ROOT)),
        "relocation_count": len(replayed),
        "same_section_relocations": sum(1 for r in replayed if r["kind"] == "same-section"),
        "external_relocations": sum(1 for r in replayed if r["kind"] != "same-section"),
        "first_differences": differences[:32],
    }


def compare_probe(
    path: Path, symbol: str, address: int, size: int
) -> dict[str, object]:
    code, relocations, _, coff_data, sections = object_function(path, symbol)
    pe_data = verified_target()
    original = target_bytes(pe_data, address, size)
    rel_candidates = []
    symbol_suggestions: dict[str, set[str]] = {}
    for rel in relocations:
        offset = int(rel["offset"])
        if offset >= size:
            continue
        addend = struct.unpack_from("<I", code, offset)[0]
        if rel["same_section"]:
            resolved_va = address + int(rel["target_sym_value"]) + addend
            if rel["type_id"] == RELOCATION_IDS["DIR32"]:
                patched = resolved_va & 0xFFFFFFFF
            else:
                patched = (resolved_va - (address + offset + 4)) & 0xFFFFFFFF
            struct.pack_into("<I", code, offset, patched)
            continue
        row = {
            "offset": f"0x{offset:X}",
            "type": rel["type"],
            "symbol": rel["symbol"],
            "object_addend": f"0x{addend:08X}",
        }
        if offset + 4 <= size:
            encoded = struct.unpack_from("<I", original, offset)[0]
            if rel["type_id"] == RELOCATION_IDS["DIR32"]:
                cand = (encoded - addend) & 0xFFFFFFFF
            elif rel["type_id"] == RELOCATION_IDS["REL32"]:
                disp = struct.unpack_from("<i", original, offset)[0]
                cand = (address + offset + 4 + disp - addend) & 0xFFFFFFFF
            else:
                cand = None
            if cand is not None:
                row["candidate_target"] = f"0x{cand:08X}"
                symbol_suggestions.setdefault(str(rel["symbol"]), set()).add(f"0x{cand:08X}")
        rel_candidates.append(row)

    ignored = {
        idx
        for rel in relocations
        if not rel["same_section"] and int(rel["offset"]) < size
        for idx in range(int(rel["offset"]), min(int(rel["offset"]) + 4, size))
    }
    differences = []
    for i, right in enumerate(original):
        if i in ignored:
            continue
        left = code[i] if i < len(code) else None
        if left != right:
            differences.append({"offset": f"0x{i:X}", "object": left, "target": right})
    comparable = size - len(ignored)
    return {
        "result": "structural-exact" if len(code) >= size and not differences else "mismatch",
        "symbol": symbol,
        "target_address": f"0x{address:08X}",
        "size": size,
        "object_size": len(code),
        "comparable_bytes": comparable,
        "matched_comparable_bytes": comparable - len(differences),
        "symbol_suggestions": {k: sorted(v) for k, v in sorted(symbol_suggestions.items())},
        "relocations": rel_candidates[:64],
        "first_differences": differences[:32],
        "acceptance_authority": "none",
    }


def main() -> int:
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("object", nargs="?", type=Path)
    parser.add_argument("symbol", nargs="?")
    parser.add_argument("address", nargs="?", type=lambda v: int(v, 0))
    parser.add_argument("size", nargs="?", type=lambda v: int(v, 0))
    parser.add_argument("--unit")
    parser.add_argument("--list-functions", action="store_true")
    parser.add_argument("--contains", default="")
    parser.add_argument("--json", action="store_true")
    args = parser.parse_args()
    try:
        if args.list_functions:
            functions = object_functions(args.object.resolve(), args.contains)
            report = {
                "result": "ok",
                "object": str(args.object.resolve()),
                "function_count": len(functions),
                "functions": functions,
            }
        elif args.unit:
            report = compare_unit(args.unit)
        else:
            if None in (args.object, args.symbol, args.address, args.size):
                raise ValueError("probe mode requires OBJECT SYMBOL ADDRESS SIZE")
            report = compare_probe(args.object.resolve(), args.symbol, args.address, args.size)
    except (OSError, KeyError, TypeError, ValueError, struct.error, tomllib.TOMLDecodeError) as exc:
        report = {"result": "error", "error": str(exc)}

    if args.list_functions and not args.json and report["result"] == "ok":
        for fn in report["functions"]:
            print(
                f"{fn['symbol']}  size={fn['size']}  comdat={fn['comdat_size']}  "
                f"relocs={fn['relocation_count']}  sec={fn['section']}"
            )
        print(f"defined COFF functions: {report['function_count']}")
    else:
        print(json.dumps(report, indent=2, sort_keys=True))
    return 0 if report["result"] in {"ok", "exact", "structural-exact"} else 1


if __name__ == "__main__":
    raise SystemExit(main())

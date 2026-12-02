#!/usr/bin/env python3
"""Validate public ledger consistency without private targets or toolchains."""
from __future__ import annotations

import argparse
import csv
from pathlib import Path
import tomllib

ROOT = Path(__file__).resolve().parents[1]


def validate() -> int:
    target = tomllib.loads((ROOT / "config/target.toml").read_text(encoding="utf-8"))
    manifest = tomllib.loads((ROOT / "config/match-units.toml").read_text(encoding="utf-8"))
    if manifest["target_sha256"] != target["target"]["sha256"]:
        raise ValueError("match manifest target SHA-256 differs from target.toml")
    units = manifest["units"]
    with (ROOT / "config/matches.csv").open(encoding="utf-8", newline="") as stream:
        rows = list(csv.DictReader(stream))
    names = [r["unit"] for r in rows]
    addresses = [int(r["address"], 0) for r in rows]
    if len(set(names)) != len(names) or len(set(addresses)) != len(addresses):
        raise ValueError("duplicate unit or function address in matches.csv")
    if set(names) != set(units):
        raise ValueError("matches.csv and match-units.toml unit sets differ")
    ordered = sorted(rows, key=lambda r: int(r["address"], 0))
    for left, right in zip(ordered, ordered[1:]):
        if int(left["address"], 0) + int(left["size"]) > int(right["address"], 0):
            raise ValueError(f"overlapping callable ranges: {left['unit']}, {right['unit']}")
    for row in rows:
        name = row["unit"]
        unit = units[name]
        size = int(row["size"])
        payload = int(row["payload_size"] or size)
        address = int(row["address"], 0)
        if row["status"] != "exact" or not 0 < size <= payload:
            raise ValueError(f"{name}: invalid status or extent")
        if (address, size, payload) != (
            unit["target_address"], unit["size"], unit.get("compare_size", unit["size"])
        ):
            raise ValueError(f"{name}: CSV/TOML address or extent differs")
        if not target["pe"]["text_start"] <= address < address + payload <= target["pe"]["text_end"] + 1:
            raise ValueError(f"{name}: payload is outside target .text")
        for field in ("source", "symbol"):
            if row[field] != unit[field]:
                raise ValueError(f"{name}: CSV/TOML {field} differs")
        for path_text in [unit["source"], *unit.get("inputs", [])]:
            path = ROOT / path_text
            if not path.resolve().is_relative_to(ROOT) or not path.is_file():
                raise ValueError(f"{name}: missing or external source/input {path_text}")
        object_path = Path(unit["object"])
        if object_path.is_absolute() or object_path.parts[0] != "build" or ".." in object_path.parts:
            raise ValueError(f"{name}: object must be under build/")
    print(f"Tracking metadata is consistent: {len(rows):,} exact units. Byte verification requires local replay.")
    return len(rows)


def main() -> int:
    parser = argparse.ArgumentParser(description=__doc__)
    args = parser.parse_args()
    del args
    try:
        validate()
    except (KeyError, OSError, ValueError) as error:
        parser.exit(1, f"error: {error}\n")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())

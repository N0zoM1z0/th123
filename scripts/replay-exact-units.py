#!/usr/bin/env python3
"""Cold-build ONLY the selected COFF units and verify zero byte differences."""
from __future__ import annotations

from pathlib import Path
import argparse
import hashlib
import importlib.util
import json
import subprocess
import sys
import tomllib

ROOT = Path(__file__).resolve().parents[1]


def load_module(name: str, filename: str):
    spec = importlib.util.spec_from_file_location(name, ROOT / "scripts" / filename)
    mod = importlib.util.module_from_spec(spec)
    spec.loader.exec_module(mod)
    return mod


def main() -> int:
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--unit", action="append", default=[])
    parser.add_argument("--all", action="store_true")
    args = parser.parse_args()

    manifest = tomllib.loads((ROOT / "config/match-units.toml").read_text(encoding="utf-8"))
    units = manifest.get("units", {})
    if bool(args.unit) == args.all:
        parser.error("select --unit NAME (repeatable), or --all")
    selected = list(units) if args.all else list(dict.fromkeys(args.unit))
    unknown = set(selected) - set(units)
    if unknown:
        parser.error(f"unknown unit(s): {sorted(unknown)}")

    sys.path.insert(0, str(ROOT / "scripts"))
    coff = load_module("coff", "compare-coff-function.py")
    coff.verified_target()
    target = tomllib.loads((ROOT / "config/target.toml").read_text(encoding="utf-8"))["target"]
    if manifest["target_sha256"] != target["sha256"]:
        raise ValueError("match-units.toml target_sha256 mismatch")

    out = ROOT / ".analysis/exact"
    out.mkdir(parents=True, exist_ok=True)
    built: set[tuple[str, str, tuple[str, ...]]] = set()
    results = []

    for name in selected:
        unit = units[name]
        profile = tuple(unit.get("profile", ["/O2", "/GS-", "/GR", "/EHsc", "/MT"]))
        recipe = (str(unit["source"]), str(unit["object"]), profile)
        if recipe not in built:
            obj = ROOT / str(unit["object"])
            obj.parent.mkdir(parents=True, exist_ok=True)
            obj.unlink(missing_ok=True)
            log_path = out / f"{obj.stem}.compile.log"
            with log_path.open("w", encoding="utf-8") as log:
                done = subprocess.run(
                    [str(ROOT / "scripts/compile-unit.sh"), unit["source"], unit["object"], *profile],
                    cwd=ROOT,
                    stdout=log,
                    stderr=subprocess.STDOUT,
                    timeout=180,
                )
            if done.returncode != 0:
                print(log_path.read_text(encoding="utf-8", errors="replace"), file=sys.stderr)
                raise SystemExit(f"compile failed for unit {name}; see {log_path}")
            built.add(recipe)

        result = coff.compare_unit(name)
        provenance_files = [
            str(unit["source"]),
            *[str(p) for p in unit.get("inputs", [])],
            str(unit["object"]),
            "scripts/compile-unit.sh",
            "scripts/run-headless-wine.sh",
            "scripts/compare-coff-function.py",
            "config/target.toml",
            "config/tools.lock.toml",
            "config/match-units.toml",
        ]
        result["sha256"] = {
            f: hashlib.sha256((ROOT / f).read_bytes()).hexdigest() for f in provenance_files
        }
        (out / f"{name}.json").write_text(json.dumps(result, indent=2) + "\n", encoding="utf-8")
        results.append(result)
        print(
            f"{name}: {result['result']} {result['matched_compared_bytes']}/{result['compared_size']} "
            f"bytes ({result['relocation_count']} relocs: {result['same_section_relocations']} internal, "
            f"{result['external_relocations']} external)",
            flush=True,
        )
    return 0 if all(r["result"] == "exact" for r in results) else 1


if __name__ == "__main__":
    raise SystemExit(main())

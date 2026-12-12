#!/usr/bin/env python3
"""Cold-build ONLY selected COFF or linked-PE units and require zero differences."""
from __future__ import annotations

from pathlib import Path
import argparse
import hashlib
import importlib.util
import json
import os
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
    built: set[tuple[str, str, tuple[str, ...], bool]] = set()
    results = []
    linked = None

    for name in selected:
        unit = units[name]
        kind = unit.get("artifact_kind", "coff")
        if kind not in ("coff", "linked-pe"):
            raise ValueError(f"unsupported artifact kind: {kind}")
        if kind == "linked-pe" and linked is None:
            linked = load_module("linked", "linked_pe.py")
        handler = linked.backend(name) if kind == "linked-pe" else None
        profile = tuple(unit.get("profile", ["/O2", "/GS-", "/GR", "/EHsc", "/MT"]))
        # An opted-in linked backend validates and builds the entire image,
        # independent of which source file owns the selected root.
        build_source = (unit["linked_contract"] if getattr(handler, "BUILD_ONCE_PER_IMAGE", False)
                        else str(unit["source"]))
        boost_headers = unit.get("boost_regex_headers", False)
        if type(boost_headers) is not bool or (boost_headers and kind != "coff"):
            raise ValueError("Boost headers require explicit COFF unit opt-in")
        boost_inputs = []
        compile_env = None
        if boost_headers:
            boost = load_module("boost_regex_headers", "boost_regex_headers.py")
            boost_inputs = [boost.LOCK, "scripts/boost_regex_headers.py",
                            *[str(p.relative_to(ROOT)) for p in boost.verified_sources()]]
            compile_env = dict(os.environ, TH123_EXTRA_INCLUDE_DIRS=str(ROOT / boost.FOLDER))
        recipe = (build_source, str(unit["object"]), profile, boost_headers)
        if recipe not in built:
            if kind == "linked-pe":
                handler.build(name)
            else:
                obj = ROOT / str(unit["object"])
                obj.parent.mkdir(parents=True, exist_ok=True)
                obj.unlink(missing_ok=True)
                log_path = out / f"{obj.stem}.compile.log"
                with log_path.open("w", encoding="utf-8") as log:
                    done = subprocess.run(
                        [str(ROOT / "scripts/compile-unit.sh"), unit["source"], unit["object"], *profile],
                        cwd=ROOT,
                        env=compile_env,
                        stdout=log,
                        stderr=subprocess.STDOUT,
                        timeout=180,
                    )
                if done.returncode != 0:
                    print(log_path.read_text(encoding="utf-8", errors="replace"), file=sys.stderr)
                    raise SystemExit(f"compile failed for unit {name}; see {log_path}")
            built.add(recipe)

        result = handler.compare_unit(name) if kind == "linked-pe" else coff.compare_unit(name)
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
            "scripts/replay-exact-units.py",
        ]
        provenance_files += boost_inputs
        if "coff_eh" in unit:
            provenance_files.append("scripts/coff_eh.py")
        if kind == "linked-pe":
            provenance_files += ["scripts/linked_pe.py", str(Path(unit["object"]).with_suffix(".map")),
                                 str(Path(unit["object"]).with_suffix(".link.json"))]
            if unit.get("linked_contract") == "file-loading-v1":
                provenance_files += ["scripts/file_loading_pe.py"]
            if unit.get("linked_contract") == "string-iterators-v1":
                provenance_files += ["scripts/string_iterators_pe.py"]
            if unit.get("linked_contract") == "texture-query-v1":
                provenance_files += ["scripts/texture_query_pe.py"]
            if unit.get("linked_contract") == "texture-file-v1":
                provenance_files += ["scripts/texture_file_pe.py", "scripts/file_loading_pe.py"]
            if unit.get("linked_contract") == "design-render-v1":
                provenance_files += ["scripts/design_render_pe.py"]
            if unit.get("linked_contract") == "design-loader-v1":
                provenance_files += ["scripts/design_loader_pe.py", "scripts/number_render_pe.py",
                                     "scripts/texture_manager_lifetime_pe.py", "scripts/texture_file_pe.py",
                                     "scripts/file_loading_pe.py"]
            if unit.get("linked_contract") == "script-command-v1":
                provenance_files += ["scripts/script_command_pe.py"]
            if unit.get("linked_contract") == "texture-manager-lifetime-v1":
                provenance_files += ["scripts/texture_manager_lifetime_pe.py", "scripts/file_loading_pe.py"]
            if unit.get("linked_contract") == "font-owner-v1":
                provenance_files += ["scripts/font_owner_pe.py"]
            if unit.get("linked_contract") == "font-markup-v1":
                provenance_files += ["scripts/font_markup_pe.py", "scripts/file_loading_pe.py", "scripts/select_vector_pe.py"]
            if unit.get("linked_contract") == "number-render-v1":
                provenance_files += ["scripts/number_render_pe.py", "scripts/file_loading_pe.py",
                                     "scripts/texture_manager_lifetime_pe.py"]
            if unit.get("linked_contract") == "hud-update-v1":
                provenance_files += ["scripts/hud_update_pe.py"]
            if unit.get("linked_contract") == "select-vector-v1":
                provenance_files += ["scripts/select_vector_pe.py", "scripts/file_loading_pe.py"]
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

#!/usr/bin/env python3
"""Target-pinned local headless Ghidra; isolated TH123 project, cache, and lock."""
from __future__ import annotations

from pathlib import Path
import argparse
import fcntl
import importlib.util
import os
import subprocess
import tomllib

ROOT = Path(__file__).resolve().parents[1]


def main() -> int:
    spec = importlib.util.spec_from_file_location("verify_target", ROOT / "scripts/verify-target.py")
    verify_mod = importlib.util.module_from_spec(spec)
    spec.loader.exec_module(verify_mod)

    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("mode", choices=["import", "check", "decompile", "query"])
    parser.add_argument("arguments", nargs="*")
    args = parser.parse_args()

    target = verify_mod.verify()
    pe = tomllib.loads((ROOT / "config/target.toml").read_text(encoding="utf-8"))["pe"]
    state = ROOT / ".analysis/ghidra"
    state.mkdir(parents=True, exist_ok=True)
    project = ROOT / "ghidra-project"
    project.mkdir(exist_ok=True)

    env = os.environ.copy()
    env["JAVA_HOME"] = str((ROOT / ".tools/jdk").resolve())
    env["JAVA_TOOL_OPTIONS"] = f"-Duser.home={state} -Djava.io.tmpdir={state}"
    env.pop("DISPLAY", None)
    env.pop("WAYLAND_DISPLAY", None)

    cmd = [
        str(ROOT / ".tools/ghidra/support/analyzeHeadless"),
        str(project),
        "TH123",
        "-max-cpu",
        "1",
        "-scriptPath",
        str(ROOT / "scripts/ghidra"),
        "-log",
        str(state / "headless.log"),
        "-preScript",
        "VerifyTarget.java",
        str(target["sha256"]),
        hex(int(pe["text_start"])),
        str(int(pe["text_virtual_size"])),
        str(pe["text_sha256"]),
    ]

    if args.mode == "import":
        if (project / "TH123.gpr").exists():
            raise SystemExit("TH123 Ghidra project already exists; use check/query/decompile")
        inventory = (
            state / "inventory"
            if any((ROOT / "config" / f).exists() for f in ("functions.csv", "origins.csv"))
            else ROOT / "config"
        )
        inventory.mkdir(parents=True, exist_ok=True)
        cmd += [
            "-import",
            str((ROOT / "resources/th123.exe").resolve()),
            "-analysisTimeoutPerFile",
            "1200",
            "-postScript",
            "ExportInventory.java",
            str(inventory / "functions.csv"),
            str(inventory / "origins.csv"),
            hex(int(pe["text_start"])),
            hex(int(pe["text_end"])),
            str(target["sha256"]),
        ]
    elif args.mode == "check":
        cmd += ["-process", "th123.exe", "-noanalysis", "-readOnly"]
    else:
        script = "DecompileFunctions.java" if args.mode == "decompile" else "QueryProgram.java"
        cmd += ["-process", "th123.exe", "-noanalysis", "-readOnly", "-postScript", script, *args.arguments]

    with (state / "project.lock").open("w", encoding="utf-8") as lock:
        fcntl.flock(lock, fcntl.LOCK_EX)
        result = subprocess.run(
            cmd, env=env, cwd=ROOT, stdout=subprocess.PIPE, stderr=subprocess.STDOUT, text=True
        )
    print(result.stdout, end="")
    marker = "TH123_TARGET_VERIFIED:" + str(target["sha256"])
    finished = {
        "import": "Exported ",
        "check": marker,
        "decompile": "TH123_DECOMPILE_COMPLETE",
        "query": "TH123_QUERY_COMPLETE_V1:",
    }[args.mode]
    ok = (
        result.returncode == 0
        and marker in result.stdout
        and finished in result.stdout
        and "Error running script" not in result.stdout
    )
    return 0 if ok else 1


if __name__ == "__main__":
    raise SystemExit(main())

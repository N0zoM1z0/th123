#!/usr/bin/env python3
"""Link immutable read-only shared tools into .tools/ without sharing mutable state."""
from __future__ import annotations

from pathlib import Path
import argparse
import subprocess
import sys

ROOT = Path(__file__).resolve().parents[1]


def link_tool(dst: Path, src: Path) -> None:
    resolved = src.resolve(strict=True)
    if dst.is_symlink() or dst.exists():
        if dst.resolve() != resolved:
            raise ValueError(f"existing tool points elsewhere: {dst} -> {dst.resolve()}")
    else:
        dst.symlink_to(resolved, target_is_directory=True)


def main() -> int:
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument(
        "--th105-root",
        type=Path,
        default=ROOT.parent.parent / "th105-reconstruction/th105",
    )
    parser.add_argument(
        "--factory-tools",
        type=Path,
        default=ROOT.parent.parent / "touhou-reconstruction-factory/.factory/shared-tools",
    )
    args = parser.parse_args()
    tools = ROOT / ".tools"
    tools.mkdir(exist_ok=True)
    link_tool(tools / "msvc80-sp1", args.th105_root / ".tools/msvc80-sp1")
    rtm = args.th105_root / ".tools/msvc80-rtm"
    if rtm.exists():
        link_tool(tools / "msvc80-rtm", rtm)
    link_tool(tools / "ghidra", args.factory_tools / "ghidra_12.1.3_PUBLIC")
    link_tool(tools / "jdk", args.factory_tools / "jdk-21.0.12.1+1")
    link_tool(tools / "winbind", args.factory_tools / "wine-auth/root")
    subprocess.run([sys.executable, str(ROOT / "scripts/verify-toolchain.py")], check=True)
    return 0


if __name__ == "__main__":
    raise SystemExit(main())

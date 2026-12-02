#!/usr/bin/env python3
"""Verify pinned VC8 SP1, Ghidra, JDK, and NTLM helper hashes."""
from __future__ import annotations

from pathlib import Path
import hashlib
import tomllib

ROOT = Path(__file__).resolve().parents[1]


def check(path: Path, expected: str) -> None:
    if not path.is_file():
        raise FileNotFoundError(f"missing pinned tool component: {path}")
    actual = hashlib.sha256(path.read_bytes()).hexdigest()
    if actual != expected:
        raise ValueError(f"tool hash mismatch: {path} actual={actual} expected={expected}")


def main() -> int:
    lock = tomllib.loads((ROOT / "config/tools.lock.toml").read_text(encoding="utf-8"))
    for component in lock["msvc8_sp1"]["components"].values():
        check(ROOT / ".tools/msvc80-sp1" / component["path"], component["sha256"])
    for component in lock["msvc8_sp1"].get("linked_inputs", {}).values():
        check(ROOT / ".tools/msvc80-sp1" / component["path"], component["sha256"])
    for rel, expected in [
        ("ghidra/Ghidra/application.properties", lock["ghidra"]["application_properties_sha256"]),
        ("ghidra/support/analyzeHeadless", lock["ghidra"]["analyze_headless_sha256"]),
        ("jdk/bin/java", lock["temurin_jdk"]["java_sha256"]),
        ("jdk/lib/modules", lock["temurin_jdk"]["modules_sha256"]),
        ("winbind/usr/bin/ntlm_auth", lock["ntlm_auth"]["binary_sha256"]),
    ]:
        check(ROOT / ".tools" / rel, expected)
    print("Pinned VC8 SP1 toolchain, Ghidra 12.1.3, JDK 21, and NTLM helper OK")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())

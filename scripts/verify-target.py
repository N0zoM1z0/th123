#!/usr/bin/env python3
"""Verify the private TH123 executable against its pinned identity."""
from __future__ import annotations

from pathlib import Path
import hashlib
import struct
import sys
import tomllib

ROOT = Path(__file__).resolve().parents[1]


def verify(path: str | Path | None = None) -> dict[str, object]:
    manifest = tomllib.loads((ROOT / "config/target.toml").read_text(encoding="utf-8"))
    target = manifest["target"]
    pe = manifest["pe"]
    target_path = Path(path) if path else ROOT / "resources" / str(target["filename"])
    data = target_path.read_bytes()
    digest = hashlib.sha256(data).hexdigest()
    if len(data) != int(target["size"]) or digest != str(target["sha256"]):
        raise ValueError(
            f"TH123 target identity mismatch: {target_path} size={len(data)} sha256={digest}"
        )
    e_lfanew = struct.unpack_from("<I", data, 0x3C)[0]
    if data[e_lfanew : e_lfanew + 4] != b"PE\0\0":
        raise ValueError("TH123 target lacks PE signature")
    troff = int(pe["text_raw_offset"])
    tvsz = int(pe["text_virtual_size"])
    text_digest = hashlib.sha256(data[troff : troff + tvsz]).hexdigest()
    if text_digest != str(pe["text_sha256"]):
        raise ValueError(f"TH123 .text sha256 mismatch: {text_digest}")
    return target


if __name__ == "__main__":
    info = verify(sys.argv[1] if len(sys.argv) > 1 else None)
    print(f"{info['sha256']} TH123 {info['version']} target OK")

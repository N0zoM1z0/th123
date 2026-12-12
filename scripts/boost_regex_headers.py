#!/usr/bin/env python3
"""Verify the unchanged, pinned Boost 1.40 header closure for selected COFF units.

The compatible upstream source is not a claim that the shipped executable
used this exclusive Boost release. Builds never fetch or modify the package.
"""
from pathlib import Path
import argparse
import hashlib
import json

ROOT = Path(__file__).resolve().parents[1]
LOCK = "config/boost-regex-source-lock.json"
FOLDER = ".tools/upstream/boost-1.40.0-vc8"
LOCK_SHA256 = "847c4101e4d3e4b91a1130f2ffc8d49e1c904457bd5910e5045f05d4d29b881a"


def entries(root: Path = ROOT):
    raw = (root / LOCK).read_bytes()
    if hashlib.sha256(raw).hexdigest() != LOCK_SHA256:
        raise ValueError("Boost source lock mismatch")
    return json.loads(raw)["files"]


def verify_bytes(data, entry):
    blob = b"blob " + str(len(data)).encode() + b"\0" + data
    if (len(data) != entry["size"] or
            hashlib.sha256(data).hexdigest() != entry["sha256"] or
            hashlib.sha1(blob).hexdigest() != entry["git_blob_sha1"]):
        raise ValueError("Original Boost source bytes differ: " + entry["path"])


def verified_sources(root: Path = ROOT):
    records = entries(root)
    folder = (root / FOLDER).resolve()
    folder.relative_to(root.resolve())
    paths = []
    for entry in records:
        p = (folder / entry["path"]).resolve()
        p.relative_to(folder)
        verify_bytes(p.read_bytes(), entry)
        paths.append(p)
    actual = {p.relative_to(folder).as_posix() for p in folder.rglob("*") if p.is_file()}
    if actual != {entry["path"] for entry in records}:
        raise ValueError("Boost header package contains unpinned extra files")
    return paths


def import_cache(cache: Path, root: Path = ROOT):
    records = entries(root)
    for entry in records:
        source = (cache / entry["path"]).read_bytes()
        verify_bytes(source, entry)
        target = root / FOLDER / entry["path"]
        if target.exists():
            verify_bytes(target.read_bytes(), entry)
        else:
            target.parent.mkdir(parents=True, exist_ok=True)
            target.write_bytes(source)


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--source-cache", type=Path,
                        help="import original files from an already available compatible source package")
    args = parser.parse_args()
    if args.source_cache:
        import_cache(args.source_cache)
    print(f"Verified {len(verified_sources())} unchanged Boost source files")

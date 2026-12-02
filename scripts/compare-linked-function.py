#!/usr/bin/env python3
"""Verify a complete linked-PE unit, including all calls and literal relocations."""
import argparse
import json
from linked_pe import backend

parser = argparse.ArgumentParser(description=__doc__)
parser.add_argument("--unit", required=True)
args = parser.parse_args()
result = backend(args.unit).compare_unit(args.unit)
print(json.dumps(result, indent=2))
raise SystemExit(0 if result["result"] == "exact" else 1)

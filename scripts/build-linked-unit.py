#!/usr/bin/env python3
"""Cold-build one linked-PE group with the isolated pinned VC8 compiler/linker."""
import argparse
from linked_pe import backend, coff

parser = argparse.ArgumentParser(description=__doc__)
parser.add_argument("--unit", required=True)
args = parser.parse_args()
coff().verified_target()
backend(args.unit).build(args.unit)
print("Linked group built; run the comparator or selected cold replay for acceptance.")

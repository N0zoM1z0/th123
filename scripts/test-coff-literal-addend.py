#!/usr/bin/env python3
"""Whole-literal verification with nonzero relocations, including rejections."""
import importlib.util
from pathlib import Path
from unittest.mock import patch
import unittest

spec = importlib.util.spec_from_file_location(
    "coff", Path(__file__).with_name("compare-coff-function.py"))
coff = importlib.util.module_from_spec(spec)
spec.loader.exec_module(coff)


class LiteralAddendTest(unittest.TestCase):
    # A three-byte narrow string COMDAT at raw offset 4. Interior relocation
    # addresses its terminating NUL, as VC8 does in the address-list loader.
    symbol = {"name": "??_C@_02PCIJFNDE@?$AN?6?$AA@", "section": 1, "value": 0}
    sections = [{"flags": 0x40, "raw_offset": 4, "size": 3}]
    data = b"\0\0\0\0\r\n\0"
    base = 0x871010

    def verify(self, target=b"\r\n\0", addend=0, data=None):
        def read(_pe, va, size):
            self.assertEqual((va, size), (self.base, 3))
            return target
        with patch.object(coff, "target_bytes", side_effect=read):
            coff.verify_literal_symbol(
                b"", self.data if data is None else data, self.sections,
                self.symbol, self.base, addend)

    def test_whole_literal_at_zero_and_interior_addends(self):
        for offset in range(3):
            self.verify(addend=offset)

    def test_reject_changed_prefix_even_when_only_suffix_referenced(self):
        with self.assertRaisesRegex(ValueError, "literal mismatch"):
            self.verify(target=b"X\n\0", addend=2)

    def test_reject_changed_interior_byte(self):
        with self.assertRaisesRegex(ValueError, "literal mismatch"):
            self.verify(target=b"\rX\0", addend=2)

    def test_reject_changed_coff_literal(self):
        with self.assertRaisesRegex(ValueError, "literal mismatch"):
            self.verify(addend=2, data=b"\0\0\0\0X\n\0")

    def test_reject_out_of_extent_addends(self):
        for offset in (-1, 3, 0xffffffff):
            with self.assertRaisesRegex(ValueError, "addend leaves"):
                self.verify(addend=offset)


if __name__ == "__main__":
    unittest.main()

#!/usr/bin/env python3
"""Negative oracle tests mutate copies of actual linked output, never game data."""
from copy import deepcopy
import json
from pathlib import Path
import struct
import unittest
import sys

root = Path(__file__).resolve().parents[1]
if not (root / "build/assets/ReplayCodec.dll").is_file() or not (root / "resources/th123.exe").is_file():
    print("SKIP linked-PE negative tests: cold-build the codec units with the private target first.")
    sys.exit(0)

import pefile
import linked_pe as linked


@unittest.skipUnless((linked.ROOT / "build/assets/ReplayCodec.dll").is_file() and
                     (linked.ROOT / "resources/th123.exe").is_file(), "requires a local linked codec cold build and target")
class LinkedOracleTests(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.name = "encode-score-payload"
        cls.unit = linked.units()[cls.name]
        cls.path = linked.local(cls.unit["object"])
        cls.image = cls.path.read_bytes()
        cls.map_text = cls.path.with_suffix(".map").read_text()
        cls.target = linked.coff().verified_target()
        cls.symbols = linked.map_symbols(cls.map_text)
        cls.pe = pefile.PE(data=cls.image)
        cls.start = cls.symbols[cls.unit["symbol"]]["address"]
        cls.base = cls.pe.OPTIONAL_HEADER.ImageBase
        cls.instructions = linked.closed_body(linked.pe_bytes(cls.pe, cls.start, cls.unit["size"]), cls.start)

    def compare(self, unit=None, image=None, map_text=None):
        return linked.compare_artifact(unit or self.unit, self.image if image is None else image,
                                       self.map_text if map_text is None else map_text, self.target)

    def patch(self, address, data):
        image = bytearray(self.image)
        offset = self.pe.get_offset_from_rva(address - self.base)
        image[offset:offset + len(data)] = data
        return bytes(image)

    def test_whole_two_roots_and_four_relocations(self):
        for name in ("encode-score-payload", "decode-score-payload"):
            result = self.compare(linked.units()[name])
            self.assertEqual(result["result"], "exact")
            self.assertEqual(result["relocation_count"], 4)
            self.assertEqual(len(result["verified_literals"]), 1)

    def test_instruction_difference_is_not_masked(self):
        # Flip a register selector while retaining the first instruction's size.
        image = self.patch(self.start, bytes([self.image[self.pe.get_offset_from_rva(self.start - self.base)] ^ 1]))
        self.assertEqual(self.compare(image=image)["result"], "different")

    def test_wrong_native_callee_binding(self):
        unit = deepcopy(self.unit)
        unit["symbols"]["_deflate"] += 1
        self.assertEqual(self.compare(unit)["result"], "different")

    def test_unbound_linked_callee(self):
        call = next(i for i in self.instructions if i.mnemonic == "call")
        wrong = self.symbols["_inflate"]["address"]
        image = self.patch(call.address + 1, struct.pack("<I", (wrong - call.address - 5) & 0xffffffff))
        with self.assertRaisesRegex(ValueError, "callee"):
            self.compare(image=image)

    def test_missing_callee_contract(self):
        unit = deepcopy(self.unit)
        del unit["symbols"]["_deflateEnd"]
        with self.assertRaisesRegex(ValueError, "callee"):
            self.compare(unit)

    def test_changed_literal_bytes(self):
        literal = self.symbols[next(iter(self.unit["literals"]))]["address"]
        with self.assertRaisesRegex(ValueError, "literal differs"):
            self.compare(image=self.patch(literal, b"9"))

    def test_literal_cannot_be_shortened_or_extended(self):
        for delta in (-1, 1):
            unit = deepcopy(self.unit)
            next(iter(unit["literals"].values()))["size"] += delta
            with self.assertRaises(ValueError):
                self.compare(unit)

    def test_missing_literal_contract(self):
        unit = deepcopy(self.unit)
        unit["literals"] = {}
        with self.assertRaisesRegex(ValueError, "literal contract"):
            self.compare(unit)

    def test_literal_must_be_readonly(self):
        literal = self.symbols[next(iter(self.unit["literals"]))]["address"]
        section = self.pe.get_section_by_rva(literal - self.base)
        offset = section.get_file_offset() + 36
        image = bytearray(self.image)
        struct.pack_into("<I", image, offset, section.Characteristics | 0x80000000)
        with self.assertRaisesRegex(ValueError, "writable"):
            self.compare(image=bytes(image))

    def test_missing_pe_relocation(self):
        entry = next(e for b in self.pe.DIRECTORY_ENTRY_BASERELOC for e in b.entries
                     if self.start <= self.base + e.rva < self.start + self.unit["size"] and e.type == 3)
        image = bytearray(self.image)
        offset = entry.struct.get_file_offset()
        word = struct.unpack_from("<H", image, offset)[0]
        struct.pack_into("<H", image, offset, word & 0xfff)
        with self.assertRaisesRegex(ValueError, "relocation proof"):
            self.compare(image=bytes(image))

    def test_extent_cannot_shrink_or_expand(self):
        for delta in (-1, 1):
            unit = deepcopy(self.unit)
            unit["size"] += delta
            unit["compare_size"] += delta
            with self.assertRaisesRegex(ValueError, "whole linked owner"):
                self.compare(unit)

    def test_branch_escape_is_rejected(self):
        jump = next(i for i in self.instructions if i.mnemonic == "je" and i.size == 2)
        with self.assertRaisesRegex(ValueError, "CFG escapes"):
            self.compare(image=self.patch(jump.address + 1, bytes([127])))

    def test_duplicate_map_symbol_is_rejected(self):
        row = next(line for line in self.map_text.splitlines() if self.unit["symbol"] in line)
        with self.assertRaisesRegex(ValueError, "ambiguous MAP"):
            self.compare(map_text=self.map_text + "\n" + row)

    def test_incomplete_provenance_is_rejected(self):
        metadata = json.loads(self.path.with_suffix(".link.json").read_text())
        del metadata["sha256"][self.unit["object"]]
        with self.assertRaisesRegex(ValueError, "incomplete linked"):
            linked.verify_receipt(self.name, self.unit, metadata)

    def test_stale_source_is_rejected(self):
        metadata = json.loads(self.path.with_suffix(".link.json").read_text())
        metadata["sha256"][self.unit["source"]] = "0" * 64
        with self.assertRaisesRegex(ValueError, "stale linked input"):
            linked.verify_receipt(self.name, self.unit, metadata)

    def test_provider_header_cannot_drop_from_inputs(self):
        unit = deepcopy(self.unit)
        unit["inputs"].remove("third_party/zlib-1.2.3/zlib.h")
        with self.assertRaisesRegex(ValueError, "absent from unit inputs"):
            linked.providers(unit)


if __name__ == "__main__":
    unittest.main()

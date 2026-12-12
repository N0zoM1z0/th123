#!/usr/bin/env python3
"""Negative tests for the complete font-owner LTCG graph."""
import struct
import unittest

import pefile
import font_owner_pe as proof


class FontOwnerProof(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        image, map_path, _ = proof.artifacts()
        cls.image = image.read_bytes()
        cls.map_text = map_path.read_text()
        cls.symbols = proof.common.map_symbols(cls.map_text)
        cls.pe = pefile.PE(data=cls.image)
        cls.target = proof.common.coff().verified_target()

    def address(self, symbol):
        return self.symbols[symbol]["address"]

    def patch(self, address, data):
        off = self.pe.get_offset_from_rva(address - self.pe.OPTIONAL_HEADER.ImageBase)
        return self.image[:off] + data + self.image[off+len(data):]

    def check(self, name="text-font-owner-configure", image=None, map_text=None):
        return proof.compare_artifact(name, image if image is not None else self.image,
                                      map_text if map_text is not None else self.map_text, self.target)

    def test_complete_graph(self):
        for name, (_, _, size, calls) in proof.SPEC.items():
            result = self.check(name)
            self.assertEqual((result["result"], result["compared_size"], result["relocation_count"]),
                             ("exact", size, len(calls)))

    def test_reject_wrong_call(self):
        site = self.address(proof.CONFIGURE) + 0x8A
        bad = self.patch(site + 1, struct.pack("<i", self.address(proof.NEW) - site - 5))
        with self.assertRaises(ValueError):
            self.check(image=bad)

    def test_reject_private_body_mutation(self):
        bad = self.patch(self.address(proof.TIDY) + 70, b"\xcc")
        with self.assertRaises(ValueError):
            self.check(image=bad)

    def test_reject_literal_mutation(self):
        bad = self.patch(self.address(proof.LITERAL), b"B")
        with self.assertRaises(ValueError):
            self.check(image=bad)

    def test_reject_wrong_map_owner(self):
        bad = self.map_text.replace(proof.artifacts()[2].name, "unrelated.obj")
        with self.assertRaises(ValueError):
            self.check(map_text=bad)

    def test_reject_body_mutation(self):
        bad = self.patch(self.address(proof.CTOR) + 1, b"\x90")
        with self.assertRaises(ValueError):
            self.check(image=bad)


if __name__ == "__main__":
    unittest.main()

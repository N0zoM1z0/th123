#!/usr/bin/env python3
"""Mutation tests for the linked script cursor and const deque access."""
import struct
import unittest

import pefile
import script_command_pe as proof


class ScriptCursorProof(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        image, map_path, *_ = proof.artifacts()
        cls.image = image.read_bytes()
        cls.map = map_path.read_text()
        cls.symbols = proof.common.map_symbols(cls.map)
        cls.pe = pefile.PE(data=cls.image)
        cls.target = proof.common.coff().verified_target()

    def address(self, symbol):
        return self.symbols[symbol]['address']

    def patch(self, va, data):
        off = self.pe.get_offset_from_rva(va - self.pe.OPTIONAL_HEADER.ImageBase)
        return self.image[:off] + data + self.image[off+len(data):]

    def check(self, unit, image=None, map_text=None):
        return proof.compare_artifact(unit, image or self.image, map_text or self.map, self.target)

    def test_complete_owners(self):
        for unit, (_, _, _, length, calls) in proof.SPEC.items():
            result = self.check(unit)
            self.assertEqual((result['result'], result['compared_size'], result['relocation_count']),
                             ('exact', length, len(calls)))

    def test_reject_wrong_private_call_target(self):
        site = self.address(proof.NEXT) + 0x3A
        bad = self.patch(site, struct.pack('<i', self.address(proof.INVALID) - site - 4))
        with self.assertRaises(ValueError):
            self.check('script-next-command', image=bad)

    def test_reject_changed_private_body(self):
        bad = self.patch(self.address(proof.DEREF)+72, b'\xcc')
        with self.assertRaises(ValueError):
            self.check('script-next-command', image=bad)

    def test_reject_changed_private_owner(self):
        bad = self.map.replace(proof.artifacts()[-1].name, 'wrong.obj')
        with self.assertRaises(ValueError):
            self.check('script-command-deque-dereference', map_text=bad)


if __name__ == '__main__':
    unittest.main()

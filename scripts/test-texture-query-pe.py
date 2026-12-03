#!/usr/bin/env python3
"""Destructive tests on copies of the cold texture-query artifact."""
from pathlib import Path
import struct
import sys
import unittest

import texture_query_pe as t

if not (t.common.local(t.IMAGE).is_file() and t.common.local("resources/th123.exe").is_file()):
    print("SKIP texture-query tests: requires the private target and a local linked cold build.")
    sys.exit(0)


class TextureQueryTests(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        path = t.common.local(t.IMAGE)
        cls.data = path.read_bytes()
        cls.text = path.with_suffix(".map").read_text()
        cls.target = t.common.coff().verified_target()
        cls.pe = t.pefile.PE(data=cls.data)
        cls.base = cls.pe.OPTIONAL_HEADER.ImageBase
        cls.symbols = t.common.map_symbols(cls.text)
        cls.start = cls.symbols[t.SYMBOL]["address"]

    def altered(self, address, content):
        index = self.pe.get_offset_from_rva(address - self.base)
        return self.data[:index] + content + self.data[index + len(content):]

    def word(self, address, value):
        return self.altered(address, struct.pack("<I", value & 0xFFFFFFFF))

    def compare(self, data=None, text=None):
        return t.compared_image(self.data if data is None else data, self.text if text is None else text, self.target)

    def test_complete_owner_and_five_relocations(self):
        result = t.compare_unit(t.UNIT)
        self.assertEqual((result['result'], result['size'], result['matched_compared_bytes']), ('exact', 148, 148))
        self.assertEqual([s['offset'] for s in result['relocations']], [0x2F, 0x35, 0x3D, 0x82, 0x88])

    def test_ordinary_byte_is_not_masked(self):
        self.assertEqual(self.compare(self.altered(self.start + 0x1C, b'\x02'))['result'], 'different')

    def test_wrong_lock_or_import(self):
        with self.assertRaisesRegex(ValueError, 'wrong texture query operand'):
            self.compare(self.word(self.start + 0x2F, self.symbols[t.GLOBAL]['address']))
        with self.assertRaisesRegex(ValueError, 'wrong texture query operand'):
            self.compare(self.word(self.start + 0x35, t.iat(self.pe)[b'LeaveCriticalSection']))

    def test_lookup_redirect_rejected(self):
        rel = self.symbols[t.BIND]['address'] - self.start - 0x41
        with self.assertRaisesRegex(ValueError, 'wrong actual texture lookup'):
            self.compare(self.word(self.start + 0x3D, rel))

    def test_missing_highlow_rejected(self):
        address = self.start + 0x82
        entry = next(e for b in self.pe.DIRECTORY_ENTRY_BASERELOC for e in b.entries
                     if self.base + e.rva == address and e.type == 3)
        offset = entry.struct.get_file_offset()
        encoded = struct.unpack_from('<H', self.data, offset)[0]
        modified = self.data[:offset] + struct.pack('<H', encoded & 0xFFF) + self.data[offset + 2:]
        with self.assertRaisesRegex(ValueError, 'HIGHLOW coverage'):
            self.compare(modified)

    def test_wrong_owner_or_extent(self):
        for field, value in (('compare_size', 147), ('source', 'src/engine/D3DBackendShutdown.cpp')):
            unit = dict(t.common.units()[t.UNIT], **{field: value})
            with self.subTest(field=field), self.assertRaisesRegex(ValueError, 'unreviewed'):
                t.validate(t.UNIT, unit)
        with self.assertRaisesRegex(ValueError, 'CIL owner differs'):
            self.compare(text=self.text.replace('TextureSizeQuery.ltcg.obj', 'TextureSizeQuery.shutdown.obj'))
        with self.assertRaisesRegex(ValueError, 'extent differs'):
            self.compare(self.altered(self.start + 147, b'\xcc'))

    def test_reset_owner_and_backend_member_proof(self):
        result = t.compare_unit(t.RESET_UNIT)
        self.assertEqual((result['result'], result['size'], result['relocation_count']), ('exact', 281, 27))
        start = self.symbols[t.RESET]['address']
        backend = self.symbols[t.GLOBAL]['address']
        actual = self.word(start + 9, backend + 0x20)  # device, not Direct3D interface
        with self.assertRaisesRegex(ValueError, 'wrong texture query operand'):
            t.compared_image(actual, self.text, self.target, t.RESET_UNIT)
        actual = self.word(start + 126, self.symbols[t.LOOKUP]['address'] - start - 130)
        with self.assertRaisesRegex(ValueError, 'wrong reset validation provider'):
            t.compared_image(actual, self.text, self.target, t.RESET_UNIT)
        actual = self.altered(start + 0x28, b'\x69')  # non-relocated D3DERR_DEVICELOST code
        result = t.compared_image(actual, self.text, self.target, t.RESET_UNIT)
        self.assertEqual(result['result'], 'different')

    def test_recycle_owner_and_six_relocations(self):
        result = t.compare_unit(t.RECYCLE_UNIT)
        self.assertEqual((result['result'], result['size'], result['relocation_count']), ('exact', 167, 6))
        self.assertEqual([s['offset'] for s in result['relocations']], [0x18, 0x34, 0x57, 0x7C, 0x87, 0x9A])
        a = self.symbols[t.RECYCLE]['address']
        bad_call = self.word(a + 0x7C, self.symbols[t.LIST_GROW]['address'] - a - 0x80)
        with self.assertRaisesRegex(ValueError, 'wrong resource recycle provider'):
            t.compared_image(bad_call, self.text, self.target, t.RECYCLE_UNIT)

    def test_recycle_caller_uses_eax(self):
        a = self.symbols[t.RELEASE]['address']
        code = t.common.pe_bytes(self.pe, a, 119)
        i = code.index(b'\x55\x8b\xc3\xe8')
        with self.assertRaisesRegex(ValueError, 'EAX receiver'):
            t.compared_image(self.altered(a + i + 2, b'\xcb'), self.text, self.target, t.RECYCLE_UNIT)

    def test_cell_back_owner_and_caller(self):
        result = t.compare_unit(t.BACK_UNIT)
        self.assertEqual((result['result'], result['size'], result['relocation_count']), ('exact', 91, 3))
        a = self.symbols[t.ACQUIRE]['address']
        dst = self.symbols[t.CELL_BACK]['address']
        end = min(s['address'] for s in self.symbols.values() if s['function'] and s['address'] > a)
        code = t.common.pe_bytes(self.pe, a, end - a).rstrip(b'\xcc')
        ins = t.common.closed_body(code, a)
        j = next(j for j, i in enumerate(ins) if i.bytes[0] == 0xe8 and i.operands[0].imm == dst)
        previous = ins[j - 1].address
        redirected = self.word(previous + 1, self.symbols[t.RECYCLE]['address'] - previous - 5)
        with self.assertRaisesRegex(ValueError, 'after insertion'):
            t.compared_image(redirected, self.text, self.target, t.BACK_UNIT)

    def test_literal_mutation_rejected(self):
        address = self.symbols['??_C@_0P@GHFPNOJB@bad?5allocation?$AA@']['address']
        with self.assertRaisesRegex(ValueError, 'linked texture query literal differs'):
            self.compare(self.altered(address, b'X'))


if __name__ == '__main__':
    unittest.main()

#!/usr/bin/env python3
"""Mutation checks on copies of the cold font markup witness."""
import struct
import unittest

import pefile

import font_markup_pe as markup


class FontMarkupTests(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        image, map_path, _ = markup.artifacts()
        if not image.is_file() or not map_path.is_file():
            raise unittest.SkipTest('requires the cold font markup build')
        cls.image = image.read_bytes()
        cls.pe = pefile.PE(data=cls.image)
        cls.map_text = map_path.read_text()
        cls.syms = markup.common.map_symbols(cls.map_text)
        cls.target = markup.common.coff().verified_target()

    def compare(self, image):
        return markup.compare_artifact(image, self.map_text, self.target)

    def patch(self, addr, data):
        off = self.pe.get_offset_from_rva(addr - self.pe.OPTIONAL_HEADER.ImageBase)
        return self.image[:off] + data + self.image[off + len(data):]

    def va(self, symbol):
        return self.syms[symbol]['address']

    def test_complete_list_growth(self):
        r = self.compare(self.image)
        self.assertEqual((r['result'], r['matched_compared_bytes'], r['relocation_count']), ('exact', 154, 8))
        self.assertEqual(r['associated_eh']['size'], 79)
        self.assertEqual(r['exception_metadata'], {'bytes': 213, 'relocations': 16})

    def test_growth_increment_not_masked(self):
        addr = self.va(markup.GROW) + 0x86
        self.assertEqual(self.compare(self.patch(addr, b'\x02'))['result'], 'different')

    def test_actual_markup_caller(self):
        a = self.va(markup.PUSH)
        end = min(s['address'] for s in self.syms.values() if s['function'] and s['address'] > a)
        code = markup.common.pe_bytes(self.pe, a, end - a).rstrip(b'\xcc')
        calls = [i for i in markup.common.closed_body(code, a) if i.mnemonic == 'call' and
                 i.operands[0].type == markup.capstone.x86.X86_OP_IMM and i.operands[0].imm == self.va(markup.GROW)]
        self.assertEqual(len(calls), 1)
        off = calls[0].address + 1
        with self.assertRaisesRegex(ValueError, 'font color insertion call boundary differs'):
            self.compare(self.patch(off, struct.pack('<i', self.va(markup.BUY) - off - 4)))

    def test_shared_exception_metadata(self):
        a = self.va('__TI3?AVlength_error@std@@')
        with self.assertRaisesRegex(ValueError, 'select exception metadata differs'):
            self.compare(self.patch(a, b'\x01'))

    def test_linked_list_length_literal(self):
        with self.assertRaisesRegex(ValueError, 'font markup literal differs'):
            self.compare(self.patch(self.va(markup.LITERAL), b'L'))


if __name__ == '__main__':
    unittest.main()

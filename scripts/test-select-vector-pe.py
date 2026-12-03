#!/usr/bin/env python3
"""Refusal tests on copies of the checked scalar vector witness."""
import struct
import unittest

import pefile
import select_vector_pe as select


class SelectVectorTests(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        image, mp, *_ = select.artifacts()
        if not image.is_file() or not mp.is_file():
            raise unittest.SkipTest("requires the cold select-vector build")
        cls.image = image.read_bytes()
        cls.pe = pefile.PE(data=cls.image)
        cls.base = cls.pe.OPTIONAL_HEADER.ImageBase
        cls.map_text = mp.read_text()
        cls.syms = select.common.map_symbols(cls.map_text)
        cls.target = select.common.coff().verified_target()

    def patch(self, addr, data):
        offset = self.pe.get_offset_from_rva(addr - self.base)
        image = bytearray(self.image)
        image[offset:offset + len(data)] = data
        return bytes(image)

    def compare(self, name, image):
        return select.compare_artifact(name, image, self.map_text, self.target)

    def test_complete_select_vector_family(self):
        for name, (_, size, _, relocations, _) in select.SPEC.items():
            with self.subTest(name=name):
                r = self.compare(name, self.image)
                self.assertEqual((r['result'], r['matched_compared_bytes'], r['relocation_count']),
                                 ('exact', size, relocations))

    def test_wrong_direct_callee(self):
        name = 'select-scalar-vector-insert-one'
        r = self.compare(name, self.image)
        site = next(x['offset'] for x in r['relocations'] if x['symbol'] == select.FILL)
        addr = r['linked_address'] + site
        dest = self.syms[select.PUSH]['address']
        with self.assertRaisesRegex(ValueError, 'unbound/ambiguous linked callee'):
            self.compare(name, self.patch(addr, struct.pack('<i', dest - addr - 4)))

    def test_fill_return_is_compared(self):
        start = self.syms[select.FILL]['address']
        code = select.common.pe_bytes(self.pe, start, 475)
        ret = next(i.address for i in select.common.closed_body(code, start) if i.mnemonic == 'ret')
        mutated = self.patch(ret + 1, b'\x0c')
        self.assertEqual(self.compare('select-scalar-vector-insert-fill', mutated)['result'], 'different')
        with self.assertRaisesRegex(ValueError, 'select vector dependency differs'):
            self.compare('select-scalar-vector-push-back', mutated)

    def test_length_error_terminal_trap(self):
        start = self.syms[select.XLEN]['address']
        self.assertEqual(self.compare(select.XLEN_UNIT, self.image)['associated_eh']['size'], 79)
        with self.assertRaisesRegex(ValueError, 'length-error extent'):
            self.compare(select.XLEN_UNIT, self.patch(start + 123, b'\x90'))

    def test_length_error_throwinfo(self):
        addr = self.syms['__TI3?AVlength_error@std@@']['address']
        with self.assertRaisesRegex(ValueError, 'length-error metadata differs'):
            self.compare(select.XLEN_UNIT, self.patch(addr, b'\x01'))

    def test_linked_literal(self):
        addr = self.syms[next(iter(select.LITERALS))]['address']
        with self.assertRaisesRegex(ValueError, 'linked literal differs'):
            self.compare('select-scalar-vector-push-back', self.patch(addr, b'B'))


if __name__ == '__main__':
    unittest.main()

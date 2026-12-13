#!/usr/bin/env python3
"""Refusal tests on copies of the linked number render/MathStartup witness."""
import struct
import unittest

import pefile

import number_render_pe as number


class NumberRenderTests(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        image, map_path, *_ = number.artifacts()
        if not image.is_file() or not map_path.is_file():
            raise unittest.SkipTest('requires the cold number render build')
        cls.image = image.read_bytes()
        cls.pe = pefile.PE(data=cls.image)
        cls.map_text = map_path.read_text()
        cls.syms = number.common.map_symbols(cls.map_text)
        cls.target = number.common.coff().verified_target()

    def va(self, symbol):
        return self.syms[symbol]['address']

    def patch(self, addr, data):
        off = self.pe.get_offset_from_rva(addr - self.pe.OPTIONAL_HEADER.ImageBase)
        return self.image[:off] + data + self.image[off + len(data):]

    def compare(self, name, image):
        return number.compare_artifact(name, image, self.map_text, self.target)

    def test_complete_graph(self):
        for name, (_, _, size, relocations) in number.SPEC.items():
            with self.subTest(name=name):
                r = self.compare(name, self.image)
                self.assertEqual((r['result'], r['matched_compared_bytes'], r['relocation_count']),
                                 ('exact', size, relocations))

    def test_number_call_target(self):
        name = 'design-number-render'
        site = self.va(number.RENDER) + 0x31
        mutant = self.patch(site, struct.pack('<i', self.va(number.FLOAT) - site - 4))
        self.assertEqual(self.compare(name, mutant)['result'], 'different')
        with self.assertRaisesRegex(ValueError, 'number renderer dependency differs'):
            self.compare('number-render-bound-value', mutant)

    def test_tile_cannot_swap_orientation_providers(self):
        result = self.compare('tile-render', self.image)
        field = next(r['offset'] for r in result['relocations'] if r['symbol'] == number.COSINE)
        site = result['linked_address'] + field
        mutant = self.patch(site, struct.pack('<i', self.va(number.SINE) - site - 4))
        self.assertEqual(self.compare('tile-render', mutant)['result'], 'different')
        with self.assertRaisesRegex(ValueError, 'number renderer dependency differs: tile-render'):
            self.compare('design-number-render', mutant)

    def test_linked_angle_body_is_verified(self):
        # Replace the signed divide's divisor with another immediate of the same size.
        mutant = self.patch(self.va(number.SINE) + 0x53, struct.pack('<I', 3601))
        with self.assertRaisesRegex(ValueError, 'linked float angle provider differs'):
            self.compare('tile-render', mutant)

    def test_binder_verifies_current_device_reload(self):
        name = 'texture-manager-bind'
        result = self.compare(name, self.image)
        backend = number.texture.BACKEND
        slots = [r for r in result['relocations'] if r['symbol'] == backend]
        self.assertEqual(len(slots), 3)
        addr = result['linked_address'] + slots[-1]['offset']
        mutant = self.patch(addr, struct.pack('<I', self.va(backend) + 0x24))
        self.assertEqual(self.compare(name, mutant)['result'], 'different')

    def test_math_pi_literal(self):
        approximate = struct.pack('<d', 3.141592653589793)
        with self.assertRaisesRegex(ValueError, 'number render linked literal differs'):
            self.compare('orientation-math-startup-ctor', self.patch(self.va('__real@400921fb54411744'), approximate))

    def test_crt_initializer_registration(self):
        with self.assertRaisesRegex(ValueError, 'not registered in the CRT initializer range'):
            self.compare('orientation-math-static-init', self.patch(self.va('___xc_a') + 12, b'\0' * 4))

    def test_cardinal_table_cell(self):
        addr = self.va(number.MATH_CTOR) + 0x6a
        mutant = self.patch(addr, struct.pack('<I', self.va(number.TABLE) + 901 * 4))
        self.assertEqual(self.compare('orientation-math-startup-ctor', mutant)['result'], 'different')

    def test_math_initializer_tail(self):
        addr = self.va(number.MATH_INIT) + 1
        mutant = self.patch(addr, struct.pack('<i', self.va(number.FLOAT) - addr - 4))
        with self.assertRaisesRegex(ValueError, 'wrong math initializer tail'):
            self.compare('orientation-math-static-init', mutant)


if __name__ == '__main__':
    unittest.main()

#!/usr/bin/env python3
"""Negative controls on in-memory copies of the cold design witness."""
import struct
import unittest

import design_render_pe as design


class DesignRenderTests(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        image, map_path, *_ = design.artifacts()
        if not image.is_file() or not map_path.is_file():
            raise unittest.SkipTest("requires the cold design-render build")
        cls.image = image.read_bytes()
        cls.map_text = map_path.read_text()
        cls.target = design.common.coff().verified_target()
        cls.graph = design.Graph(cls.image, cls.map_text, cls.target)

    def mutate(self, address, patch):
        off = self.graph.pe.get_offset_from_rva(address - self.graph.base)
        data = bytearray(self.image)
        data[off:off + len(patch)] = patch
        return bytes(data)

    def compare(self, name, image):
        return design.compare_artifact(name, image, self.map_text, self.target)

    def test_whole_family(self):
        for name, (_, _, size, _, count, _) in design.SPEC.items():
            with self.subTest(name=name):
                receipt = self.compare(name, self.image)
                self.assertEqual((receipt['result'], receipt['matched_compared_bytes'], receipt['relocation_count']),
                                 ('exact', size, count))

    def test_indirect_call_encoding_is_compared(self):
        name = 'design-base-set-color'
        addr = self.graph.syms[design.SPEC[name][0]]['address'] + 0x39
        self.assertEqual(self.compare(name, self.mutate(addr, b'\xd0'))['result'], 'different')

    def test_wrong_direct_callee(self):
        addr = self.graph.syms[design.FIND]['address'] + 0x23
        dest = self.graph.exports[design.SPEC['design-base-render'][0]]
        with self.assertRaisesRegex(ValueError, 'unqualified design callee'):
            self.compare('design-base-find-object', self.mutate(addr, struct.pack('<i', dest - addr - 4)))

    def test_independently_exact_tree_required_by_caller(self):
        addr = self.graph.syms[design.TREE]['address'] + 8
        # Change a stack-frame byte, preserving the callable extent and RET.
        with self.assertRaisesRegex(ValueError, 'design lookup provider differs'):
            self.compare('design-base-find-object', self.mutate(addr, b'\x10'))

    def test_nonpadding_byte_after_return(self):
        name = 'design-base-render'
        symbol, _, size, _, _, _ = design.SPEC[name]
        with self.assertRaisesRegex(ValueError, 'design gap'):
            self.compare(name, self.mutate(self.graph.syms[symbol]['address'] + size, b'\x90'))

    def test_checked_iterator_tail_target(self):
        addr = self.graph.syms[design.DEC]['address'] + 0x20
        wrong = self.graph.syms[design.NEW]['address']
        with self.assertRaisesRegex(ValueError, 'invalid tail target'):
            self.compare('design-base-tree-iterator-decrement', self.mutate(addr, struct.pack('<i', wrong - addr - 4)))

    def test_generated_literal_checked(self):
        address = self.graph.syms[next(iter(design.LITERALS))]['address']
        with self.assertRaisesRegex(ValueError, 'design literal differs'):
            self.compare('design-base-render', self.mutate(address, b'B'))


if __name__ == '__main__':
    unittest.main()

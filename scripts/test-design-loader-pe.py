#!/usr/bin/env python3
"""Mutation tests for the rectangle, gauge, and texture assignment owners."""
import struct
import unittest

import design_loader_pe as d


class DesignRectangleProof(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        path = d.common.local(str(d.IMAGE))
        cls.image = path.read_bytes()
        cls.map_text = path.with_suffix('.map').read_text()
        cls.target = d.common.coff().verified_target()
        cls.graph = d.Graph(cls.image, cls.map_text, cls.target)
        cls.syms = cls.graph.syms

    def va(self, name):
        return self.syms[name]['address']

    def replace(self, addr, data):
        off = self.graph.pe.get_offset_from_rva(addr - self.graph.base)
        return self.image[:off] + data + self.image[off+len(data):]

    def reject(self, image=None, map_text=None, name=d.UNIT):
        with self.assertRaises(ValueError):
            d.compare_artifact(self.image if image is None else image,
                               self.map_text if map_text is None else map_text, self.target, name)

    def test_exact_constructor_and_eh(self):
        result = d.compare_artifact(self.image, self.map_text, self.target)
        self.assertEqual((result['result'], result['compared_size'], result['eh_code_bytes'],
                          result['eh_data_bytes'], result['eh_relocations']), ('exact', 163, 45, 88, 9))

    def test_reject_changed_constructor(self):
        self.reject(self.replace(self.va(d.CTOR) + 162, b'\x01'))

    def test_reject_wrong_sdk_target(self):
        off = self.va(d.CTOR) + 0x50
        self.reject(self.replace(off, struct.pack('<i', self.va(d.FILL) - off - 4)))

    def test_reject_missing_catch_trap(self):
        self.reject(self.replace(self.va(d.CATCH) + 17, b'\xc3'))

    def test_reject_wrong_handler_data(self):
        self.reject(self.replace(self.va(d.HANDLER) + 18, b'\0\0\0\0'))

    def test_reject_changed_unwind_state(self):
        info = d.u32(self.graph.read(self.va(d.HANDLER) + 18, 4))
        table = d.u32(self.graph.read(info + 8, 4, False))
        self.reject(self.replace(table, b'\xfe'))

    def test_reject_wrong_instantiation_owner(self):
        self.reject(map_text=self.map_text.replace(d.owner(d.RECT_SOURCE), d.owner(d.SOURCE)))

    def test_reject_missing_real_caller(self):
        result = self.graph.rectangle()
        self.reject(self.replace(int(result['linked_caller'], 16), b'\x90'*5))

    def test_exact_private_gage(self):
        r = d.compare_artifact(self.image, self.map_text, self.target, d.GAGE_UNIT)
        self.assertEqual((r['result'], r['compared_size'], r['relocation_count'], r['literal_count']),
                         ('exact', 360, 9, 2))

    def test_reject_wrong_gage_stack_home(self):
        self.reject(self.replace(self.va(d.GAGE) + 0xD6, b'\x08'), name=d.GAGE_UNIT)

    def test_reject_wrong_gage_size_query(self):
        slot = self.va(d.GAGE) + 0x3A
        self.reject(self.replace(slot, struct.pack('<i', self.va(d.LOADER) - slot - 4)), name=d.GAGE_UNIT)

    def test_reject_wrong_gage_literal_bytes(self):
        self.reject(self.replace(self.va('__real@4f800000'), struct.pack('<f', 1.0)), name=d.GAGE_UNIT)

    def test_reject_missing_gage_caller(self):
        r = self.graph.gage()
        self.reject(self.replace(int(r['linked_caller'], 16), b'\x90'*5), name=d.GAGE_UNIT)

    def test_exact_texture_count_assignment(self):
        r = d.compare_artifact(self.image, self.map_text, self.target, d.ASSIGN_UNIT)
        self.assertEqual((r['result'], r['compared_size'], r['relocation_count']), ('exact', 105, 5))

    def test_reject_texture_assign_wrong_sdk_fill(self):
        field = self.va(d.ASSIGN) + 0x5C
        self.reject(self.replace(field, struct.pack('<i', self.va(d.ERASE_HANDLES) - field - 4)),
                    name=d.ASSIGN_UNIT)

    def test_reject_texture_assign_missing_real_caller(self):
        r = self.graph.assign_texture_handles()
        self.reject(self.replace(int(r['linked_caller'], 16), b'\x90'*5), name=d.ASSIGN_UNIT)


if __name__ == '__main__':
    unittest.main()

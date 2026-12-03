#!/usr/bin/env python3
"""Test the opt-in EH oracle after replaying the units listed in docs/ORACLES.md."""
from copy import deepcopy
import struct
import tomllib
import unittest

from coff_eh import compare_associations, owned_sections
from linked_pe import coff


class CoffEhTest(unittest.TestCase):
    name = 'checked-short-deque-insert-bidirectional'

    @classmethod
    def setUpClass(cls):
        cls.c = coff()
        cls.manifest = tomllib.loads(cls.c.UNITS_MANIFEST.read_text())['units']
        cls.unit = cls.manifest[cls.name]
        cls.target = cls.c.verified_target()
        cls.obj = cls.c.ROOT / cls.unit['object']
        cls.data, cls.sections, cls.symbols = cls.c.coff_object(cls.obj)
        cls.root, = [s for s in cls.symbols.values() if s['name'] == cls.unit['symbol']]
        cls.primary, cls.handler, cls.xdata = owned_sections(cls.sections, cls.symbols, cls.root)

    def associations(self, data=None, unit=None):
        return compare_associations(
            data if data is not None else self.data, self.sections, self.symbols,
            unit if unit is not None else self.unit, self.target,
            target_bytes=self.c.target_bytes, section_relocations=self.c.section_relocations,
            verify_literal_symbol=self.c.verify_literal_symbol,
        )

    def test_full_owner(self):
        result = self.c.compare_unit(self.name)
        self.assertEqual('exact', result['result'])
        self.assertEqual(1818, result['matched_compared_bytes'])
        self.assertEqual(55, result['relocation_count'])
        self.assertEqual(self.associations(), result['coff_eh'])
        self.assertEqual([3, 6], [s['relocations'] for s in result['coff_eh']['sections']])
        self.assertEqual(2, result['coff_eh']['literal_count'])
        with self.assertRaisesRegex(ValueError, 'usable definition extent'):
            self.c.object_function(self.obj, self.unit['symbol'])

    def test_reject_unrelated_inline_function(self):
        symbols = deepcopy(self.symbols)
        root, = [s for s in symbols.values() if s['name'] == self.root['name']]
        catch = next(s for s in symbols.values() if s['section'] == self.primary
                     and s['name'].startswith('__catch$'))
        catch['name'] = '?some_unrelated_function@@YAXXZ'
        with self.assertRaisesRegex(ValueError, 'one root and inline catch'):
            owned_sections(self.sections, symbols, root)

    def test_reject_disconnected_association(self):
        symbols = deepcopy(self.symbols)
        root, = [s for s in symbols.values() if s['name'] == self.root['name']]
        xdata = next(s for s in symbols.values() if s['section'] == self.xdata and s['aux_count'])
        aux = bytearray(xdata['aux'])
        struct.pack_into('<H', aux, 12, self.handler)
        xdata['aux'] = bytes(aux)
        with self.assertRaisesRegex(ValueError, 'exactly one associated EH handler and xdata'):
            owned_sections(self.sections, symbols, root)

    def test_reject_truncated_xdata(self):
        unit = deepcopy(self.unit)
        unit['coff_eh']['xdata_size'] -= 1
        with self.assertRaisesRegex(ValueError, 'incomplete EH extent'):
            self.associations(unit=unit)

    def test_reject_wrong_frame_handler(self):
        unit = deepcopy(self.unit)
        unit['coff_eh']['symbols']['___CxxFrameHandler3'] += 1
        with self.assertRaisesRegex(ValueError, 'EH byte mismatch'):
            self.associations(unit=unit)

    def test_reject_wrong_xdata_relocation_addend(self):
        data = bytearray(self.data)
        sec = self.sections[self.xdata - 1]
        first = self.c.section_relocations(self.data, sec, self.symbols)[0]
        data[sec['raw_offset'] + first['rva']] ^= 1
        with self.assertRaisesRegex(ValueError, 'EH byte mismatch'):
            self.associations(data=data)

    def test_unwind_owner(self):
        result = self.c.compare_unit('checked-short-deque-length-error')
        self.assertEqual('exact', result['result'])
        self.assertEqual(118, result['matched_compared_bytes'])
        self.assertEqual(8, result['relocation_count'])
        self.assertEqual([35, 44], [s['size'] for s in result['coff_eh']['sections']])
        self.assertEqual([4, 2], [s['relocations'] for s in result['coff_eh']['sections']])

    def test_reject_unwind_funclet_mislabeled_as_handler(self):
        unit = deepcopy(self.manifest['checked-short-deque-length-error'])
        unit['coff_eh']['handler_address'] -= 8
        with self.assertRaisesRegex(ValueError, 'binding disagrees'):
            self.associations(unit=unit)

    def test_mixed_catch_and_unwind(self):
        unit_id = 'replay-slots-insert-count'
        unit = self.manifest[unit_id]
        obj = self.c.ROOT / unit['object']
        result = self.c.compare_unit(unit_id)
        self.assertEqual('exact', result['result'])
        self.assertEqual(786, result['matched_compared_bytes'])
        self.assertEqual(26, result['relocation_count'])
        self.assertEqual([45, 148], [s['size'] for s in result['coff_eh']['sections']])
        self.assertEqual([5, 7], [s['relocations'] for s in result['coff_eh']['sections']])
        with self.assertRaisesRegex(ValueError, 'contains unexpected funclets'):
            self.c.object_function(obj, unit['symbol'], eh_layout='inline-catch')
        with self.assertRaisesRegex(ValueError, 'contains unexpected code symbols'):
            self.c.object_function(obj, unit['symbol'], eh_layout='unwind')

    def test_reject_literal_drop_and_mutation(self):
        unit = deepcopy(self.unit)
        literal_name, _ = unit['coff_eh']['literals'].popitem()
        with self.assertRaisesRegex(ValueError, 'literal inventory'):
            self.associations(unit=unit)
        sym = next(s for s in self.symbols.values() if s['name'] == literal_name and s['section'] > 0)
        data = bytearray(self.data)
        data[self.sections[sym['section'] - 1]['raw_offset'] + sym['value']] ^= 1
        with self.assertRaisesRegex(ValueError, 'literal mismatch'):
            self.associations(data=data)


if __name__ == '__main__':
    unittest.main()

#!/usr/bin/env python3
"""Refusal tests use copies of real SDK output; no game bytes are modified."""
from copy import deepcopy
from pathlib import Path
import json
import struct
import sys
import tempfile
import unittest
from unittest.mock import patch

ROOT = Path(__file__).resolve().parents[1]
if not (ROOT / 'build/assets/String28Iterators.dll').is_file() or not (ROOT / 'resources/th123.exe').is_file():
    print('SKIP string iterator tests: requires the private target and a local cold build.')
    sys.exit(0)

import string_iterators_pe as s


class StringIteratorTests(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.path = s.common.local(s.IMAGE)
        cls.image = cls.path.read_bytes()
        cls.map_text = cls.path.with_suffix('.map').read_text()
        cls.target = s.common.coff().verified_target()
        cls.units = s.common.units()
        cls.unit = cls.units['string28-end']
        cls.pe = s.pefile.PE(data=cls.image)
        cls.syms = s.common.map_symbols(cls.map_text)
        cls.base = cls.pe.OPTIONAL_HEADER.ImageBase
        cls.start = cls.syms[s.END]['address']
        cls.ins = s.common.closed_body(s.common.pe_bytes(cls.pe, cls.start, 90), cls.start)

    def compare(self, unit=None, image=None, map_text=None):
        return s.compare_artifact(unit or self.unit, self.image if image is None else image,
                                  self.map_text if map_text is None else map_text, self.target)

    def mutate(self, va, raw):
        image = bytearray(self.image)
        offset = self.pe.get_offset_from_rva(va - self.base)
        image[offset:offset + len(raw)] = raw
        return bytes(image)

    def test_complete_roots_and_real_coff_provider(self):
        total = relocs = 0
        for n in s.SPEC:
            result = self.compare(self.units[n])
            self.assertEqual(result['result'], 'exact')
            self.assertEqual(result['matched_compared_bytes'], result['compared_size'])
            self.assertEqual(result['exact_erase_provider_bytes'], 131)
            self.assertEqual(result['exact_insert_provider_bytes'], 430)
            self.assertEqual(len(result['verified_literals']), 1)
            total += result['size']; relocs += result['relocation_count']
        self.assertEqual((total, relocs), (591, 11))
        self.assertEqual(s.common.coff().compare_unit('string28-erase-offset')['result'], 'exact')

    def test_instruction_difference_not_masked(self):
        self.assertEqual(self.compare(image=self.mutate(self.start, b'\x55'))['result'], 'different')

    def test_owner_and_recipe_cannot_change(self):
        for field, value in [('size', 89), ('compare_size', 89), ('target_address', 0x40fe11),
                             ('source', s.ERASE_SOURCE), ('object', 'build/wrong.dll'),
                             ('profile', ['/O2']), ('linked_contract', 'unknown')]:
            unit = deepcopy(self.unit); unit[field] = value
            with self.subTest(field=field), self.assertRaises(ValueError):
                self.compare(unit)

    def test_missing_inputs_and_wrong_bindings_rejected(self):
        for field, value in [('inputs', [s.LOCK]), ('symbols', {s.INVALID: 0x81ff71}),
                             ('symbols', {}), ('literals', {}),
                             ('relocations', [{'offset': 1, 'type': 'REL32', 'target': 0x81ff70}])]:
            unit = deepcopy(self.unit); unit[field] = value
            with self.subTest(field=field), self.assertRaises(ValueError):
                self.compare(unit)

    def test_unbound_callee_rejected(self):
        call = next(i for i in self.ins if i.mnemonic == 'call')
        image = self.mutate(call.address + 1, struct.pack('<I', (self.base + 0x123 - call.address - 5) & 0xffffffff))
        with self.assertRaisesRegex(ValueError, 'callee'):
            self.compare(image=image)

    def test_branch_escape_rejected(self):
        branch = next(i for i in self.ins if i.mnemonic == 'je')
        with self.assertRaisesRegex(ValueError, 'CFG escapes'):
            self.compare(image=self.mutate(branch.address + 1, b'\x7f'))

    def test_indirect_jump_rejected(self):
        with self.assertRaisesRegex(ValueError, 'indirect'):
            self.compare(image=self.mutate(self.start, b'\xff\xe0'))

    def test_unexpected_highlow_rejected(self):
        block = next(b for b in self.pe.DIRECTORY_ENTRY_BASERELOC
                     if b.struct.VirtualAddress == (self.start - self.base) & ~0xfff)
        entry = next(e for e in block.entries if e.type)
        image = bytearray(self.image)
        struct.pack_into('<H', image, entry.struct.get_file_offset(), 0x3000 | ((self.start - self.base) & 0xfff))
        with self.assertRaisesRegex(ValueError, 'PE relocation'):
            self.compare(image=bytes(image))

    def test_map_ambiguity_and_owner_rejected(self):
        row = next(l for l in self.map_text.splitlines() if s.END in l)
        with self.assertRaisesRegex(ValueError, 'ambiguous MAP'):
            self.compare(map_text=self.map_text + '\n' + row)
        with self.assertRaisesRegex(ValueError, 'authored CIL'):
            self.compare(map_text=self.map_text.replace('String28Iterators.ltcg.obj', 'wrong.obj'))

    def test_export_entry_must_match_map(self):
        export = next(e for e in self.pe.DIRECTORY_ENTRY_EXPORT.symbols if e.name.decode() == s.END)
        table = self.pe.get_offset_from_rva(self.pe.DIRECTORY_ENTRY_EXPORT.struct.AddressOfFunctions)
        image = bytearray(self.image)
        index = export.ordinal - self.pe.DIRECTORY_ENTRY_EXPORT.struct.Base
        struct.pack_into('<I', image, table + index * 4, self.syms[s.ERASE_RANGE]['address'] - self.base)
        with self.assertRaisesRegex(ValueError, 'export/MAP'):
            self.compare(image=bytes(image))

    def test_complete_literal_bytes_and_readonly_placement(self):
        name = next(iter(self.unit['literals']))
        va = self.syms[name]['address']
        with self.assertRaisesRegex(ValueError, 'literal differs'):
            self.compare(image=self.mutate(va, b'X'))
        section = self.pe.get_section_by_rva(va - self.base)
        image = bytearray(self.image)
        struct.pack_into('<I', image, section.get_file_offset() + 36, section.Characteristics | 0x80000000)
        with self.assertRaisesRegex(ValueError, 'writable'):
            self.compare(image=bytes(image))

    def test_normal_provider_instruction_and_binding_checked(self):
        obj = self.path.with_suffix('.erase.obj')
        data, secs, syms = s.common.coff().coff_object(obj)
        symbol = next(v for v in syms.values() if v['name'] == s.ERASE_OFFSET)
        data = bytearray(data)
        data[secs[symbol['section'] - 1]['raw_offset'] + symbol['value']] ^= 1
        with tempfile.TemporaryDirectory(prefix='th123-string-iterator-') as folder:
            copy = Path(folder) / 'erase.obj'; copy.write_bytes(data)
            with self.assertRaises(ValueError):
                s.verify_provider(copy, self.target)
        with patch.dict(s.ERASE_BINDINGS, {'_memmove_s': 0x81fcc2}), self.assertRaisesRegex(ValueError, 'provider differs'):
            self.compare()

    def test_actual_linked_provider_instructions_checked(self):
        for symbol in s.PROVIDERS:
            address = self.syms[symbol]['address']
            raw = s.common.pe_bytes(self.pe, address, 1)
            with self.subTest(symbol=symbol), self.assertRaisesRegex(ValueError, 'actual linked SDK provider'):
                self.compare(image=self.mutate(address, bytes([raw[0] ^ 1])))

    def test_each_insert_provider_definition_checked(self):
        obj = self.path.with_suffix('.insert.obj')
        original, secs, syms = s.common.coff().coff_object(obj)
        for name in (s.INSERT_OFFSET, s.ITERATOR_ADVANCE, s.CHAR_ASSIGN):
            symbol = next(v for v in syms.values() if v['name'] == name and v['section'] > 0)
            data = bytearray(original)
            data[secs[symbol['section'] - 1]['raw_offset'] + symbol['value']] ^= 1
            with tempfile.TemporaryDirectory(prefix='th123-string-insert-') as folder:
                copy = Path(folder) / 'insert.obj'; copy.write_bytes(data)
                with self.subTest(symbol=name), self.assertRaises(ValueError):
                    s.verify_provider(copy, self.target, name)

    def test_receipt_missing_extra_stale_tool_and_parser_rejected(self):
        # Current digests isolate receipt validation from build timestamp differences.
        receipt = {'schema': 'th123-string-iterators-pe-v1', 'units': sorted(s.SPEC),
                   'sha256': {str(p.relative_to(s.ROOT)): s.common.sha(p) for p in s.artifact_paths()},
                   'tools': s.pinned_tools(),
                   'parsers': {'capstone': s.capstone.__version__, 'pefile': s.pefile.__version__}}
        s.verify_receipt('string28-end', receipt)
        for kind in ('missing', 'extra', 'stale', 'tools', 'parsers'):
            bad = deepcopy(receipt)
            if kind == 'missing': del bad['sha256'][s.ERASE_SOURCE]
            elif kind == 'extra': bad['sha256']['unused'] = '0' * 64
            elif kind == 'stale': bad['sha256'][s.SOURCE] = '0' * 64
            else: bad[kind] = {}
            with self.subTest(kind=kind), self.assertRaises(ValueError):
                s.verify_receipt('string28-end', bad)


if __name__ == '__main__':
    unittest.main()

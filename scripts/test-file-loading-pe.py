#!/usr/bin/env python3
"""Mutation tests on copies of a real local CIL graph; never alter game data."""
from copy import deepcopy
from pathlib import Path
import struct
import sys
import unittest
from unittest.mock import patch

ROOT = Path(__file__).resolve().parents[1]
if not (ROOT / 'build/assets/FileLoadingContext.dll').is_file() or not (ROOT / 'resources/th123.exe').is_file():
    print('SKIP file-loading tests: requires the private target and a local linked cold build.')
    sys.exit(0)

import file_loading_pe as f


class FileLoadingOracleTests(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.path = f.common.local(f.IMAGE)
        cls.image = cls.path.read_bytes()
        cls.map_text = cls.path.with_suffix('.map').read_text()
        cls.target = f.common.coff().verified_target()
        cls.units = f.common.units()
        cls.unit = cls.units['filebuffer-load-plain']
        cls.graph = f.Graph(cls.image, cls.map_text, cls.target)
        cls.pe = cls.graph.pe
        cls.base = cls.pe.OPTIONAL_HEADER.ImageBase
        cls.syms = cls.graph.syms
        cls.start = cls.syms[f.PLAIN]['address']
        cls.ins = f.common.closed_body(cls.graph.read(cls.start, 234), cls.start)
        cls.handler = cls.syms['__ehhandler$' + f.PLAIN]['address']
        cls.info = struct.unpack('<I', cls.graph.read(cls.handler + 18, 4))[0]
        cls.action = struct.unpack('<I', cls.graph.read(cls.info - 4, 4))[0]

    def compare(self, unit=None, image=None, map_text=None):
        return f.compare_artifact(unit or self.unit, self.image if image is None else image,
                                  self.map_text if map_text is None else map_text, self.target)

    def mutate(self, address, data):
        image = bytearray(self.image)
        offset = self.pe.get_offset_from_rva(address - self.base)
        image[offset:offset + len(data)] = data
        return bytes(image)

    def word(self, address, value):
        return self.mutate(address, struct.pack('<I', value))

    def remove_reloc(self, address):
        entry = next(e for b in self.pe.DIRECTORY_ENTRY_BASERELOC for e in b.entries
                     if e.type == 3 and self.base + e.rva == address)
        image = bytearray(self.image)
        offset = entry.struct.get_file_offset()
        word = struct.unpack_from('<H', image, offset)[0]
        struct.pack_into('<H', image, offset, word & 0xfff)
        return bytes(image)

    def rejected(self, image, message=None):
        with self.assertRaisesRegex(ValueError, message or '.'):
            self.compare(image=image)

    def test_all_declared_roots_and_eh(self):
        total = relocs = 0
        for name in f.SPEC:
            r = self.compare(self.units[name])
            self.assertEqual(r['result'], 'exact')
            self.assertEqual(r['matched_compared_bytes'], r['compared_size'])
            self.assertEqual(len(r['verified_literals']), 6)
            self.assertTrue(r['caller_and_handler_exact'])
            self.assertTrue(r['associated_eh'][f.PLAIN]['handler_exact'])
            self.assertTrue(r['associated_eh'][f.LOAD]['handler_exact'])
            total += r['size']; relocs += r['relocation_count']
        self.assertEqual((total, relocs), (2811, 99))

    def test_script_load_binds_private_providers_and_unwind(self):
        unit = self.units['filebuffer-load-script-text']
        r = self.compare(unit)
        self.assertEqual(r['associated_eh'][f.SCRIPT_LOAD]['size'], 79)
        self.assertNotIn(f.SCRIPT_TEXT, self.graph.exports)
        script = self.syms[f.SCRIPT_LOAD]['address']
        site = script + 0x44
        replacement = self.syms[f.CSV]['address'] - site - 4
        with self.assertRaisesRegex(ValueError, 'script caller or private provider differs'):
            self.compare(unit, image=self.word(site, replacement & 0xffffffff))
        handler = self.syms['__ehhandler$' + f.SCRIPT_LOAD]['address']
        with self.assertRaisesRegex(ValueError, 'handler pointer coverage'):
            self.compare(unit, image=self.remove_reloc(handler + 18))

    def test_script_lower_bound_requires_actual_find_caller(self):
        unit = self.units['script-factory-map-lower-bound']
        find, _, ins, _ = self.graph.body(f.SCRIPT_FIND, 120)
        bound = self.syms[f.SCRIPT_BOUND]['address']
        site = next(i.address + 1 for i in ins if i.bytes[0] == 0xE8 and i.operands[0].imm == bound)
        with self.assertRaisesRegex(ValueError, 'wrong factory-map caller'):
            self.compare(unit, image=self.word(site, (find - site - 4) & 0xffffffff))
        char_compare = self.syms[f.CHAR_COMPARE]['address']
        with self.assertRaisesRegex(ValueError, 'factory-map comparator differs'):
            self.compare(unit, image=self.mutate(char_compare + 6, b'\x05'))

    def test_script_delimiter_bytes(self):
        unit = self.units['script-load-file']
        literal = self.syms[f.SCRIPT_DELIMITER]['address']
        with self.assertRaisesRegex(ValueError, 'literal differs'):
            self.compare(unit, image=self.mutate(literal, b'!'))

    def test_palette_raw_private_caller_and_unwind(self):
        unit = self.units['palette-load-raw']
        r = self.compare(unit)
        self.assertTrue(r['associated_eh'][f.PALETTE_RAW]['table_and_cleanup_exact'])
        self.assertNotIn(f.PALETTE_RAW, self.graph.exports)
        self.assertIn(f.PALETTE_BMP, self.graph.exports)
        _, _, ins, _ = self.graph.body(f.PALETTE_DISPATCH, 163, True)
        raw_call = next(i for i in ins if i.bytes[0] == 0xE8 and
                        i.operands[0].imm == self.syms[f.PALETTE_RAW]['address'])
        bad_delta = (self.syms[f.PALETTE_BMP]['address'] - raw_call.address - 5) & 0xffffffff
        with self.assertRaisesRegex(ValueError, 'palette dispatch differs'):
            self.compare(unit, image=self.word(raw_call.address + 1, bad_delta))
        handler = self.syms['__ehhandler$' + f.PALETTE_RAW]['address']
        with self.assertRaisesRegex(ValueError, 'handler pointer coverage'):
            self.compare(unit, image=self.remove_reloc(handler + 18))

    def test_exception_graph_and_handler(self):
        unit = self.units['string-row-length-error']
        result = self.compare(unit)
        self.assertEqual(result['verified_exception_metadata'], {'bytes': 425, 'relocations': 39})
        for key in f.EXCEPTION_UNITS:
            symbol = f.SPEC[key][0]
            handler = self.syms['__ehhandler$' + symbol]['address']
            self.assertTrue(result['associated_eh'][symbol]['table_and_cleanup_exact'])
            self.assertEqual(result['associated_eh'][symbol]['size'], 79)
            with self.subTest(key=key), self.assertRaisesRegex(ValueError, 'handler differs'):
                self.compare(unit, image=self.mutate(handler + 6, b'\x08'))

    def test_throw_owner_terminal_trap_and_callee_are_checked(self):
        unit = self.units['string-row-length-error']
        start = self.syms[f.ROW_XLEN]['address']
        size = unit['size']
        with self.assertRaisesRegex(ValueError, 'extent|terminal trap'):
            self.compare(unit, image=self.mutate(start + size - 1, b'\x90'))
        with self.assertRaisesRegex(ValueError, 'CxxThrowException'):
            self.compare(unit, image=self.word(start + size - 5, 0))
        with self.assertRaisesRegex(ValueError, 'relocation|pointer'):
            self.compare(unit, image=self.remove_reloc(start + 101))

    def test_exception_metadata_rejects_wrong_catch_record_and_vtable_slot(self):
        unit = self.units['logic-error-copy-ctor']
        array = self.syms['__CTA3?AVlength_error@std@@']['address']
        vtable = self.syms['??_7length_error@std@@6B@']['address']
        with self.assertRaisesRegex(ValueError, 'exception metadata differs'):
            self.compare(unit, image=self.word(array, 2))
        with self.assertRaisesRegex(ValueError, 'metadata target'):
            self.compare(unit, image=self.word(vtable, self.syms[f.LOGIC_COPY]['address']))
        with self.assertRaisesRegex(ValueError, 'metadata relocation coverage'):
            self.compare(unit, image=self.remove_reloc(array + 4))

    def test_list_size_owner_binds_its_own_cil_and_literal(self):
        unit = self.units['resource-handle-list-incsize']
        literal = '??_C@_0BB@MOGOBHAF@list?$DMT?$DO?5too?5long?$AA@'
        result = self.compare(unit)
        self.assertEqual(result['verified_literals'][literal], {'address': 0x870FC8, 'size': 17})
        with self.assertRaisesRegex(ValueError, 'literal differs'):
            self.compare(unit, image=self.mutate(self.syms[literal]['address'], b'X'))
        with self.assertRaisesRegex(ValueError, 'authored CIL'):
            self.compare(unit, map_text=self.map_text.replace('FileLoadingContext.list-growth.ltcg.obj',
                                                              'FileLoadingContext.ltcg.obj'))

    def test_private_entries_remain_private(self):
        for name, (_, _, _, exported) in f.SPEC.items():
            self.assertEqual(self.units[name]['symbol'] in self.graph.exports, exported)

    def test_wrong_instruction_is_not_masked(self):
        instruction = next(i for i in self.ins if i.mnemonic == 'mov' and i.size == 2)
        image = self.mutate(instruction.address + 1, bytes([instruction.bytes[1] ^ 1]))
        self.assertEqual(self.compare(image=image)['result'], 'different')

    def test_wrong_bound_callee_is_different(self):
        call = next(i for i in self.ins if i.bytes[0] == 0xe8 and
                    i.operands[0].imm == self.syms[f.OPEN]['address'])
        destination = self.syms['??_V@YAXPAX@Z']['address']
        image = self.word(call.address + 1, (destination - call.address - 5) & 0xffffffff)
        self.assertEqual(self.compare(image=image)['result'], 'different')

    def test_unknown_callee_rejected(self):
        call = next(i for i in self.ins if i.bytes[0] == 0xe8)
        self.rejected(self.word(call.address + 1, (self.base + 0x123 - call.address - 5) & 0xffffffff), 'code provider')

    def test_recipe_owner_and_extent_cannot_change(self):
        for field, value in [('source', 'src/assets/FileBufferLoading.cpp'), ('object', 'build/x.dll'),
                             ('size', 233), ('compare_size', 233), ('target_address', 0x419971),
                             ('profile', ['/O2']), ('linked_contract', 'unknown'),
                             ('symbols', {'_strcpy_s': 0x820C27})]:
            unit = deepcopy(self.unit); unit[field] = value
            with self.subTest(field=field), self.assertRaises(ValueError):
                self.compare(unit)

    def test_missing_source_dependency_rejected(self):
        unit = deepcopy(self.unit); unit['inputs'].remove('src/assets/CsvFileLoading.cpp')
        with self.assertRaisesRegex(ValueError, 'inputs'):
            self.compare(unit)

    def test_missing_code_highlow_rejected(self):
        address = next(a for a in self.graph.highlow if self.start <= a < self.start + 234)
        self.rejected(self.remove_reloc(address), 'relocation|pointer')

    def test_partial_relocation_rejected(self):
        entry = next(e for b in self.pe.DIRECTORY_ENTRY_BASERELOC for e in b.entries
                     if e.type == 3 and self.start <= self.base + e.rva < self.start + 234)
        image = bytearray(self.image); off = entry.struct.get_file_offset()
        value = struct.unpack_from('<H', image, off)[0]
        struct.pack_into('<H', image, off, value - 1)
        self.rejected(bytes(image), 'relocation|pointer')

    def test_unqualified_image_pointer_rejected(self):
        address = next(a for a in self.graph.highlow if self.start <= a < self.start + 234)
        self.rejected(self.word(address, self.base + 0x123), 'unqualified')

    def test_branch_escape_rejected(self):
        branch = next(i for i in self.ins if i.group(f.capstone.CS_GRP_JUMP) and i.size == 2)
        self.rejected(self.mutate(branch.address + 1, b'\x80'), 'CFG escapes')

    def test_indirect_jump_rejected(self):
        self.rejected(self.mutate(self.start, b'\xff\xe0'), 'indirect|close|unaccounted')

    def test_ambiguous_map_rejected(self):
        line = next(s for s in self.map_text.splitlines() if f.PLAIN in s and '__' not in s)
        with self.assertRaisesRegex(ValueError, 'ambiguous MAP'):
            self.compare(map_text=self.map_text + '\n' + line)

    def test_wrong_cil_owner_rejected(self):
        with self.assertRaisesRegex(ValueError, 'authored CIL'):
            self.compare(map_text=self.map_text.replace('FileLoadingContext.ltcg.obj', 'wrong.obj'))

    def test_changed_mutable_initializer_rejected(self):
        for n in ('___security_cookie', f.PALETTE_MODE,
                  '?g_package_archive_store@th123@@3UPackageArchiveStore@1@A'):
            a = self.syms[n]['address']
            # BSS may have no raw bytes. Override only the zero-fill reader, not the target.
            original = f.common.coff
            module = original()
            read = module.target_bytes
            def altered(data, va, size, **kw):
                result = read(data, va, size, **kw)
                return bytes([result[0] ^ 1]) + result[1:] if data == self.image and va == a else result
            with self.subTest(symbol=n), patch.object(module, 'target_bytes', side_effect=altered), \
                    patch.object(f.common, 'coff', return_value=module), self.assertRaisesRegex(ValueError, 'initial bytes'):
                self.compare()

    def test_mutable_role_section_rejected(self):
        a = self.syms[f.PALETTE_MODE]['address']
        section = self.pe.get_section_by_rva(a - self.base)
        image = bytearray(self.image)
        struct.pack_into('<I', image, section.get_file_offset() + 36, section.Characteristics & ~0x80000000)
        self.rejected(bytes(image), 'writable data')

    def test_vtable_slots_and_relocations_rejected(self):
        a = self.syms['??_7CFileReader@@6B@']['address']
        self.rejected(self.word(a, self.syms[f.PLAIN]['address']), 'virtual provider')
        self.rejected(self.remove_reloc(a), 'vtable relocation')

    def test_virtual_provider_entire_code_checked(self):
        a = self.syms['?last_read_size@CFileReader@@UBEKXZ']['address']
        self.rejected(self.mutate(a + 2, b'\x04'), 'virtual provider')

    def test_crc_whole_table_and_relocation_checked(self):
        a = self.syms['_get_crc_table']['address']
        table = struct.unpack('<I', self.graph.read(a + 1, 4))[0]
        self.rejected(self.mutate(table + 8191, b'\xff'), 'CRC tables')
        self.rejected(self.remove_reloc(a + 1), 'CRC getter relocation')

    def test_eh_handler_and_frame_instructions_checked(self):
        self.rejected(self.mutate(self.handler + 7, b'\x10'), 'GS handler|cookie')
        self.rejected(self.mutate(self.handler, b'\x90'), 'handler shape')

    def test_complete_eh_data_checked(self):
        for a in (self.info, self.info + 4, self.info + 12, self.info + 32, self.info - 8):
            with self.subTest(address=hex(a)):
                self.rejected(self.word(a, 2), 'EH|unwind|cleanup|FuncInfo')
        self.rejected(self.remove_reloc(self.info + 8), 'EH data pointers')
        self.rejected(self.remove_reloc(self.handler + 18), 'handler pointer')

    def test_cleanup_whole_funclet_checked(self):
        current = self.graph.read(self.action + 2, 1)[0]
        self.rejected(self.mutate(self.action + 2, bytes([current ^ 1])), 'funclet')
        destination = self.syms[f.BUFFER_DTOR]['address']
        self.rejected(self.word(self.action + 4, (destination - self.action - 8) & 0xffffffff), 'cleanup provider')

    def test_complete_exact_caller_and_handler_checked(self):
        a = self.syms[f.LOAD]['address']
        self.rejected(self.mutate(a, b'\x56'), 'load caller')
        h = self.syms['__ehhandler$' + f.LOAD]['address']
        self.rejected(self.mutate(h + 7, b'\x10'), 'GS handler')

    def test_all_defined_literal_bytes_and_extents_checked(self):
        contract = f.lock()['literals']
        name = next(n for n in contract if n in self.syms)
        self.rejected(self.mutate(self.syms[name]['address'], b'X'), 'literal differs')
        graph = f.Graph(self.image, self.map_text, self.target)
        for change in ('extent', 'missing', 'extra'):
            bad = deepcopy(contract)
            if change == 'extent': bad[name]['size'] -= 1
            elif change == 'missing': del bad[name]
            else: bad['unused'] = {'address': 0x870f98, 'size': 1}
            with self.subTest(change=change), self.assertRaisesRegex(ValueError, 'literal'):
                f.verify_literals(graph, bad)

    def test_provenance_missing_extra_and_stale_rejected(self):
        # Test the receipt checker with current digests, independently of cold-build timing.
        receipt = {'schema': 'th123-file-loading-pe-v1', 'units': sorted(f.SPEC),
                   'sha256': {str(p.relative_to(f.ROOT)): f.common.sha(p) for p in f.artifact_paths()},
                   'tools': f.pinned_tools(),
                   'parsers': {'capstone': f.capstone.__version__, 'pefile': f.pefile.__version__}}
        f.verify_receipt('filebuffer-load-plain', receipt)
        for change in ('missing', 'extra', 'stale', 'tools', 'parser'):
            bad = deepcopy(receipt)
            if change == 'missing': del bad['sha256'][f.SOURCE]
            elif change == 'extra': bad['sha256']['unused'] = '0' * 64
            elif change == 'stale': bad['sha256'][f.SOURCE] = '0' * 64
            elif change == 'tools': bad['tools'] = {}
            else: bad['parsers'] = {}
            with self.subTest(change=change), self.assertRaises(ValueError):
                f.verify_receipt('filebuffer-load-plain', bad)


if __name__ == '__main__':
    unittest.main()

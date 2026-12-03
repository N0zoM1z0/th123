#!/usr/bin/env python3
"""Reject mutations of the complete DDS owner and its private linked graph."""
import struct
import sys
import unittest

import texture_file_pe as d

IMAGE = d.ROOT / d.IMAGE
if not IMAGE.is_file() or not (d.ROOT / 'resources/th123.exe').is_file():
    print('SKIP texture-file tests: requires target and a local linked cold build.')
    sys.exit(0)


class TextureFileTests(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.image = IMAGE.read_bytes()
        cls.map_text = IMAGE.with_suffix('.map').read_text()
        cls.target = d.common.coff().verified_target()
        cls.graph = d.DdsGraph(cls.image, cls.map_text, cls.target)
        cls.base = cls.graph.pe.OPTIONAL_HEADER.ImageBase
        cls.start = cls.graph.syms[d.DDS]['address']

    def compare(self, image=None):
        return d.compare_artifact(self.image if image is None else image, self.map_text, self.target,
                                  IMAGE.with_suffix('.literals.obj'))

    def mutate(self, address, bytes_):
        image = bytearray(self.image)
        offset = self.graph.pe.get_offset_from_rva(address-self.base)
        image[offset:offset+len(bytes_)] = bytes_
        return bytes(image)

    def test_complete_owner(self):
        result = self.compare()
        self.assertEqual((result['result'], result['size'], result['relocation_count']), ('exact',696,6))
        self.assertEqual(result['associated_eh']['bytes'],88)
        self.assertEqual(result['associated_eh']['relocations'],6)

    def test_cold_tail_not_shortened_or_masked(self):
        with self.assertRaisesRegex(ValueError, 'cleanup tail'):
            self.compare(self.mutate(self.start+d.SIZE-1,b'\0'))
        instruction = self.graph.read(self.start+0x2B1, 1)
        self.assertEqual(instruction,b'\xb8')  # Only mutate the failure HRESULT, not the CFG.
        result = self.compare(self.mutate(self.start+0x2B2,b'\x6D'))
        self.assertEqual(result['result'],'different')

    def test_import_thunk_is_actually_the_named_dll_edge(self):
        with self.assertRaisesRegex(ValueError,'D3DX native import thunk'):
            self.compare(self.mutate(self.graph.thunk+2,struct.pack('<I',self.base)))

    def test_real_bitmap_caller_targets_dds(self):
        a=self.graph.syms[d.CALLER]['address']
        prefix=self.graph.read(a,160)
        edge=next(i for i in self.graph.decoder.disasm(prefix,a) if i.bytes[0]==0xE8 and i.operands[0].imm==self.start)
        bad=(self.graph.syms[d.CREATE]['address']-edge.address-5)&0xffffffff
        with self.assertRaisesRegex(ValueError,'wrong DDS caller edge'):
            self.compare(self.mutate(edge.address+1,struct.pack('<I',bad)))

    def test_unwind_and_funcinfo_are_checked(self):
        h=self.graph.syms['__ehhandler$'+d.DDS]['address']
        info=struct.unpack('<I',self.graph.read(h+24,4))[0]
        with self.assertRaisesRegex(ValueError,'FuncInfo/unwind differs'):
            self.compare(self.mutate(info+32,b'\x00'))
        with self.assertRaisesRegex(ValueError,'unwind code differs'):
            self.compare(self.mutate(h+6,b'\x48'))


if __name__ == '__main__':
    unittest.main()

#!/usr/bin/env python3
"""Refusal tests on copies of the cold VC8 texture lifetime witness."""
import struct
import unittest

import pefile
import texture_manager_lifetime_pe as lifetime


class TextureLifetimeTests(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        image, map_path, *_ = lifetime.artifacts()
        if not image.is_file() or not map_path.is_file():
            raise unittest.SkipTest('requires the cold texture manager lifetime build')
        cls.image = image.read_bytes()
        cls.pe = pefile.PE(data=cls.image)
        cls.base = cls.pe.OPTIONAL_HEADER.ImageBase
        cls.map_text = map_path.read_text()
        cls.syms = lifetime.common.map_symbols(cls.map_text)
        cls.target = lifetime.common.coff().verified_target()

    def va(self, name):
        return self.syms[name]['address']

    def patch(self, addr, data):
        offset = self.pe.get_offset_from_rva(addr - self.base)
        image = bytearray(self.image)
        image[offset:offset + len(data)] = data
        return bytes(image)

    def compare(self, name, image):
        return lifetime.compare_artifact(name, image, self.map_text, self.target)

    def test_whole_graph(self):
        for (name, (_, _, size)), relocations in zip(lifetime.SPEC.items(), (25, 7, 2, 11, 2, 1, 2, 1, 3, 13), strict=True):
            with self.subTest(name=name):
                result = self.compare(name, self.image)
                self.assertEqual((result['result'], result['matched_compared_bytes'], result['relocation_count']),
                                 ('exact', size, relocations))
                if name == 'texture-handle-manager-ctor':
                    self.assertEqual(result['associated_eh'], {'size': 120, 'relocation_count': 10})

    def test_crt_initializer_registration(self):
        addr = self.va('___xc_a') + 8
        with self.assertRaisesRegex(ValueError, 'not registered in CRT'):
            self.compare('texture-manager-static-init', self.patch(addr, struct.pack('<I', self.va(lifetime.EXIT))))

    def test_unwind_wrong_receiver(self):
        addr = self.va('__unwindfunclet$' + lifetime.CTOR + '$2') + 1
        with self.assertRaisesRegex(ValueError, 'texture constructor cleanup differs'):
            self.compare('texture-handle-manager-ctor', self.patch(addr, b'\x75'))

    def test_vtable_wrong_destructor(self):
        slot = self.va('??_7' + lifetime.HANDLE + '6B@')
        with self.assertRaisesRegex(ValueError, 'wrong lifetime metadata target'):
            self.compare('texture-handle-manager-dtor', self.patch(slot, struct.pack('<I', self.va(lifetime.DTOR))))

    def test_deque_dtor_tail_provider(self):
        addr = self.va(lifetime.DEQUE_DTOR) + 1
        target = self.va(lifetime.LIST_TIDY)
        with self.assertRaisesRegex(ValueError, 'wrong lifetime external tail'):
            self.compare('texture-resource-deque-dtor', self.patch(addr, struct.pack('<i', target - addr - 4)))

    def test_cleanup_range_error_tail(self):
        addr = self.va(lifetime.CLEANUP) + 0xe6
        target = self.va(lifetime.LOOKUP)
        with self.assertRaisesRegex(ValueError, 'wrong design cleanup range-error tail'):
            self.compare('design-base-virtual-cleanup', self.patch(addr, struct.pack('<i', target - addr - 4)))

    def test_release_uses_backend_device_slot(self):
        name = 'texture-manager-release'
        result = self.compare(name, self.image)
        site = next(r for r in result['relocations'] if r['symbol'] == lifetime.BACKEND)
        addr = result['linked_address'] + site['offset']
        wrong = self.va(lifetime.BACKEND) + 0x24
        self.assertEqual(self.compare(name, self.patch(addr, struct.pack('<I', wrong)))['result'], 'different')

    def test_cache_init_compares_all_cells(self):
        name = 'texture-manager-static-init'
        result = self.compare(name, self.image)
        site = next(r for r in result['relocations'] if r['target'] == 0x89FF88)
        addr = result['linked_address'] + site['offset']
        wrong = self.va(lifetime.STORAGE) + 0x7c
        self.assertEqual(self.compare(name, self.patch(addr, struct.pack('<I', wrong)))['result'], 'different')


if __name__ == '__main__':
    unittest.main()

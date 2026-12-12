#!/usr/bin/env python3
"""Fail-closed checks for the selected original Boost source package."""
from pathlib import Path
import shutil
import tempfile
import unittest

import boost_regex_headers as boost


class BoostHeaderClosureTest(unittest.TestCase):
    def setUp(self):
        self.temp = tempfile.TemporaryDirectory()
        self.addCleanup(self.temp.cleanup)
        self.root = Path(self.temp.name)
        lock = self.root / boost.LOCK
        lock.parent.mkdir(parents=True)
        shutil.copyfile(boost.ROOT / boost.LOCK, lock)
        self.folder = self.root / boost.FOLDER
        boost.import_cache(boost.ROOT / boost.FOLDER, self.root)

    def test_verified_source_closure(self):
        self.assertEqual(len(boost.verified_sources(self.root)), 184)

    def test_reject_modified_lock(self):
        lock = self.root / boost.LOCK
        lock.write_bytes(lock.read_bytes() + b"\n")
        with self.assertRaisesRegex(ValueError, "lock mismatch"):
            boost.verified_sources(self.root)

    def test_reject_changed_header(self):
        header = self.folder / "boost/regex.hpp"
        header.write_bytes(header.read_bytes() + b"\n")
        with self.assertRaisesRegex(ValueError, "source bytes differ"):
            boost.verified_sources(self.root)
        with self.assertRaisesRegex(ValueError, "source bytes differ"):
            boost.import_cache(boost.ROOT / boost.FOLDER, self.root)

    def test_reject_unpinned_extra_file(self):
        (self.folder / "extra.hpp").write_text("// extra")
        with self.assertRaisesRegex(ValueError, "unpinned extra files"):
            boost.verified_sources(self.root)

    def test_reject_missing_header(self):
        (self.folder / "boost/regex.hpp").unlink()
        with self.assertRaises(FileNotFoundError):
            boost.verified_sources(self.root)


if __name__ == "__main__":
    unittest.main()

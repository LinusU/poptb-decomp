import csv
from hashlib import sha256
import struct
import unittest

from tools.target_image import CONFIG, BASE, account, imports, sections


class TargetImageTests(unittest.TestCase):
    def test_imports(self):
        with (CONFIG / 'imports.csv').open() as stream:
            rows = list(csv.DictReader(stream))
        table, directory_size, iat = imports(rows, 0x90c000)
        self.assertEqual(directory_size, 300)
        self.assertEqual(iat, (0x90c580, 0x440))
        self.assertEqual(table[0x140:0x580], table[0x580:0x9c0])
        self.assertEqual(len(table), 0x1ed4)
        self.assertEqual(sha256(table.ljust(8192, b'\0')).hexdigest(),
                         '207985a16a00c32cb217b64eff4e0336e01d989317678c316cfd671bb74f2583')
        name = struct.unpack_from('<I', table, 0x58c)[0] - 0x90c000
        self.assertEqual(table[name+2:].split(b'\0')[0], b'RegQueryValueExA')

    def test_layout(self):
        layout = sections()
        self.assertEqual(layout['CSEG#1'].va, BASE + 0x186000)
        self.assertEqual(layout['CSEG#2'].va, BASE + 0x90e000)
        self.assertEqual(layout['.idata'].raw_offset, 0x1ee400)
        self.assertEqual(layout['.data'].backed_size, 0x58600)

    def test_unplaced_zeroes_remain_missing(self):
        data = bytes(12)
        report = account(data, [(1, 4, 'source'), (6, 9, 'runtime')], data)
        self.assertEqual(report['missing_file_intervals'], [(0, 1), (4, 6), (9, 12)])
        self.assertEqual(report['missing_bytes'], 6)
        self.assertEqual(report['contributions'], {'source': 3, 'runtime': 3})

    def test_reject_overlap_and_difference(self):
        with self.assertRaisesRegex(ValueError, 'overlapping'):
            account(bytes(6), [(0, 4, 'source'), (3, 5, 'runtime')])
        with self.assertRaisesRegex(ValueError, 'mismatch'):
            account(b'abc', [(0, 2, 'source')], b'axc')

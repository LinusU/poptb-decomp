import csv
import json
from pathlib import Path
import struct
import tempfile
import unittest

from tools.audit_functions import relocation_sites
from tools.compare_image_ranges import Image
from tools.link_reconstruction import BASE, CONFIG, comparison_image, relocate


class ReconstructionTests(unittest.TestCase):
    def test_layout_covers_tasks_and_sources(self):
        with (CONFIG / 'layout.csv').open() as stream:
            rows = list(csv.DictReader(stream))
        tasks = json.loads((CONFIG / 'tasks.json').read_text())
        expected = {t['function_rva'] for t in tasks if t.get('status') == 'byteexact'}
        self.assertEqual([r['rva'] for r in rows], sorted(expected))
        root = CONFIG.parents[1]
        paths = {p.name for p in (root / 'src').glob('*/*.c*')}
        for row in rows:
            self.assertIn(row['source'], paths)
            self.assertTrue(row['coff'])
            self.assertTrue((root / 'research' / row['report']).is_file())
            self.assertGreater(int(row['size']), 0)
        options = json.loads((CONFIG / 'compile.json').read_text())
        self.assertFalse(set(options) - paths)

    def test_external_addresses_are_unique_and_anchored(self):
        with (CONFIG / 'externals.csv').open() as stream:
            rows = list(csv.DictReader(stream))
        self.assertEqual(len(rows), len({r['symbol'] for r in rows}))
        for row in rows:
            self.assertLess(int(row['va'], 16), 1 << 32)
            if row['operand_rva'] != 'model':
                self.assertGreaterEqual(int(row['operand_rva'], 16), 4096)

    def test_operand_evidence_when_reference_is_available(self):
        path = CONFIG.parents[1] / 'original/D3DPopTB.exe'
        if not path.exists():
            self.skipTest('local GOG executable unavailable')
        image = Image(path, json.loads((CONFIG / 'target.json').read_text())['sha256'])
        sites = set(relocation_sites(image.data, image.base, image.sections))
        with (CONFIG / 'externals.csv').open() as stream:
            for row in csv.DictReader(stream):
                if row['operand_rva'] == 'model':
                    continue
                rva = int(row['operand_rva'], 16)
                data = image.range_at(rva - 1, 5)
                if image.base + rva in sites:
                    target, = struct.unpack_from('<I', data, 1)
                else:
                    self.assertIn(data[0], (0xe8, 0xe9), row)
                    relative, = struct.unpack_from('<i', data, 1)
                    target = image.base + rva + 4 + relative
                self.assertEqual(target, int(row['va'], 16), row)

    def test_direct_and_relative_relocations(self):
        source = b'\x08\0\0\0\0\0\0\0'
        fixups = [(0, 'data', 6), (4, 'callee', 0x14)]
        targets = {'data': BASE + 0x2000, 'callee': BASE + 0x1000}
        code = relocate(source, fixups, 0x1000, targets)
        self.assertEqual(code, bytes.fromhex('08204000 f8ffffff'))
        with self.assertRaises(KeyError):
            relocate(source, fixups, 0x1000, {})
        with self.assertRaises(ValueError):
            relocate(source, [(0, 'data', 7)], 0x1000, targets)

    def test_comparison_image_places_text_at_page_one(self):
        with tempfile.TemporaryDirectory() as directory:
            path = Path(directory) / 'test.exe'
            path.write_bytes(comparison_image(b'abc' + bytes(4093)))
            image = Image(path)
            self.assertEqual(image.base, BASE)
            self.assertEqual(image.range_at(0x1000, 3), b'abc')
            with self.assertRaises(ValueError):
                image.range_at(0x2000, 1)

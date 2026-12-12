import csv
from pathlib import Path
import tempfile
import unittest

from tools.compare_image_ranges import Image
from tools.link_reconstruction import BASE, CONFIG, relocate, runtime_inputs
from tools.project import load_json
from tools.runtime_library import members


class RuntimeTests(unittest.TestCase):
    def test_runtime_layout_has_no_source_or_library_overlap(self):
        with (CONFIG / 'layout.csv').open() as stream:
            sources = list(csv.DictReader(stream))
        with (CONFIG / 'runtime.csv').open() as stream:
            runtime = list(csv.DictReader(stream))
        occupied = set()
        for row in sources:
            start = int(row['rva'], 16)
            occupied.update(range(start, start + int(row['size'])))
        seen = set()
        for row in runtime:
            key = row['member'], row['section']
            self.assertNotIn(key, seen)
            seen.add(key)
            start = int(row['rva'], 16)
            size = int(row['size'])
            self.assertGreater(size, 0)
            span = range(start, start + size)
            self.assertTrue(occupied.isdisjoint(span), row)
            occupied.update(span)
        entry = load_json(CONFIG / 'target.json')['entry_rva']
        self.assertIn((entry, '_WinMainCRTStartup'),
                      {(r['rva'], r['symbol']) for r in runtime})

    def test_other_archive_is_rejected(self):
        with tempfile.TemporaryDirectory() as folder:
            path = Path(folder) / 'LIBCMT.LIB'
            path.write_bytes(b'!<arch>\n')
            with self.assertRaisesRegex(ValueError, 'digest'):
                list(members(path))

    def test_full_runtime_sections_when_inputs_are_available(self):
        root = CONFIG.parents[1]
        library = root / 'local/msvc-src/lib/LIBCMT.LIB'
        original = root / 'original/D3DPopTB.exe'
        if not library.exists() or not original.exists():
            self.skipTest('requires local MSVC and GOG inputs')
        image = Image(original, load_json(CONFIG / 'target.json')['sha256'])
        with (CONFIG / 'layout.csv').open() as stream:
            winmain, = (r for r in csv.DictReader(stream) if r['coff'] == '_WinMain@16')
        definitions = {'_WinMain@16': BASE + int(winmain['rva'], 16)}
        for row, code, fixups, targets in runtime_inputs(library, definitions):
            rva = int(row['rva'], 16)
            self.assertEqual(len(code), int(row['size']), row)
            self.assertEqual(relocate(code, fixups, rva, targets),
                             image.range_at(rva, len(code)), row)

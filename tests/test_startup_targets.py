import unittest

from tools.project import CONFIG, load_json
from tools.compare_image_ranges import Image
from tools.startup_targets import (BODY_END, ENTRY, SWITCHES, assemble_tables,
                                   checked_entries, direct_calls, place, read_plan,
                                   split_tables, table_size)


class StartupTargets(unittest.TestCase):
    def test_instruction_boundaries_and_negative_delta(self):
        # The first E8 is part of a MOV immediate. Only the second is a call.
        body = bytes.fromhex('b8 e8 00 00 00 e8 f6 ff ff ff')
        self.assertEqual(list(direct_calls(body, 4096)), [(4101, 4096)])
        with self.assertRaises(ValueError):
            list(direct_calls(body[:-1]))

    def test_nested_blocks_must_match(self):
        data = bytearray(b'__ab__')
        occupied = [(2, 4)]
        with self.assertRaisesRegex(ValueError, 'conflicting'):
            place(data, 1, b'xacx', occupied)
        self.assertEqual(data, b'__ab__')
        place(data, 1, b'xabx', occupied)
        self.assertEqual(data, b'_xabx_')

    def test_bad_switch_target_and_selector(self):
        table = dict(labels=['0x1000'] * 7, indices=[0] * 11)
        with self.assertRaisesRegex(ValueError, 'destination'):
            assemble_tables(ENTRY, [table], {4097})
        table['indices'][0] = 7
        with self.assertRaisesRegex(ValueError, 'destination'):
            assemble_tables(ENTRY, [table], {4096})

    def test_complete_plan_and_evidence(self):
        report = load_json(CONFIG.parents[1] / 'research/startup-audit.json')
        wanted = {ENTRY} | {int(call['target'], 16) for call in report['direct_calls']}
        self.assertEqual(len(report['direct_calls']), 77)
        self.assertEqual(len(wanted), 72)
        self.assertTrue(SWITCHES.keys() <= read_plan().keys())
        rows = [dict(reference_rva=r['reference_rva'], reference_size=r['reference_bytes'],
                     candidate_rva=r['candidate_rva'], candidate_size=r['candidate_bytes'],
                     origin=r['origin']) for r in report['ranges']]
        self.assertEqual(set(checked_entries(rows, wanted)), wanted)
        with self.assertRaisesRegex(ValueError, 'missing'):
            checked_entries(rows[:-1], wanted)
        for field, value in [('candidate_rva', '0x1'), ('reference_size', 1),
                             ('candidate_size', 1), ('origin', 'unknown')]:
            with self.subTest(field=field), self.assertRaises(ValueError):
                checked_entries([dict(rows[0], **{field: value})] + rows[1:], wanted)

    def test_pinned_calls_and_tables_when_available(self):
        path = CONFIG.parents[1] / 'original/D3DPopTB.exe'
        if not path.exists():
            self.skipTest('requires local GOG input')
        image = Image(path, load_json(CONFIG / 'target.json')['sha256'])
        report = load_json(CONFIG.parents[1] / 'research/startup-audit.json')
        calls = list(direct_calls(image.range_at(ENTRY, BODY_END - ENTRY)))
        self.assertEqual([dict(site=hex(a), target=hex(b)) for a, b in calls],
                         report['direct_calls'])
        for start, end in read_plan().items():
            if start not in SWITCHES:
                continue
            tables = split_tables(image, start, end)
            result = assemble_tables(start, tables, range(start, end))
            self.assertEqual(result, image.range_at(end, table_size(start)))

from pathlib import Path
import struct
from tempfile import TemporaryDirectory
import unittest

from tools.project import CONFIG, load_json, read_pe_identity, validate_tables, validate_tasks


class RegistryTests(unittest.TestCase):
    def setUp(self):
        self.target = load_json(CONFIG / "target.json")
        self.evidence = {"E": "Tests"}
        self.first_task = {
            "id": "TEST-001",
            "state": "ready",
            "owner": "",
            "scope": ["First scope"],
            "acceptance": "First result",
            "depends_on": [],
        }

    def test_incomplete_dependency_cannot_be_ready(self):
        downstream = dict(self.first_task, id="TEST-002", depends_on=["TEST-001"])
        with self.assertRaisesRegex(ValueError, "incomplete dependency"):
            validate_tasks([self.first_task, downstream])

    def test_claim_requires_owner(self):
        claimed = dict(self.first_task, state="claimed")
        with self.assertRaisesRegex(ValueError, "no owner"):
            validate_tasks([claimed])

    def test_overlap_is_rejected(self):
        split = {
            "section": ".text",
            "start_rva": "0x00001000",
            "end_rva": "0x00001100",
            "source_file": "src/example.cpp",
            "evidence": "E",
        }
        overlap = dict(split, start_rva="0x000010ff", end_rva="0x00001200")
        with self.assertRaisesRegex(ValueError, "overlapping split"):
            validate_tables(self.target, self.evidence, [], [split, overlap])

    def test_pe32_identity(self):
        with TemporaryDirectory() as directory:
            image = Path(directory) / "probe.exe"
            header = bytearray(0x80 + 84)
            header[:2] = b"MZ"
            struct.pack_into("<I", header, 60, 0x80)
            header[0x80:0x84] = b"PE\0\0"
            struct.pack_into("<HHI", header, 0x84, 0x14C, 1, 123)
            struct.pack_into("<H", header, 0x94, 224)
            struct.pack_into("<HBB", header, 0x98, 0x10B, 4, 20)
            struct.pack_into("<I", header, 0xA8, 0x1000)
            struct.pack_into("<I", header, 0xB4, 0x400000)
            struct.pack_into("<I", header, 0xD0, 0x3000)
            image.write_bytes(header)
            identity = read_pe_identity(image)
            self.assertEqual(identity["image_base"], 0x400000)
            self.assertEqual(identity["entry_rva"], 0x1000)
            self.assertEqual(identity["linker_version"], [4, 20])
            self.assertEqual(identity["timestamp"], 123)


if __name__ == "__main__":
    unittest.main()

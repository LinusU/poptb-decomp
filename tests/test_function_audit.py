import struct
import unittest

from tools.audit_functions import read_sections, read_seeds, relocation_sites


class FunctionAuditTests(unittest.TestCase):
    def test_seed_row(self):
        seeds = read_seeds("00401000\tentry\t7\t2\n")
        self.assertEqual(seeds[0x00401000].label, "entry")
        self.assertEqual(seeds[0x00401000].body_count, 7)
        self.assertEqual(seeds[0x00401000].reference_count, 2)

    def test_duplicate_seed(self):
        rows = "00401000\tentry\t7\t2\n00401000\tother\t9\t1\n"
        with self.assertRaisesRegex(ValueError, "duplicate VA"):
            read_seeds(rows)

    def test_excludes_raw_padding_and_virtual_zero_fill(self):
        base, data = self.image()
        first, second = read_sections(data, base)
        self.assertEqual((first.name, second.name), ("CSEG#1", "CSEG#2"))
        self.assertFalse(first.contains_backed(base + 0x1100))
        self.assertTrue(second.contains_backed(base + 0x223F))
        self.assertFalse(second.contains_backed(base + 0x2240))

    def test_relocation_sites(self):
        base, data = self.image()
        self.assertEqual(list(relocation_sites(data, base, read_sections(data, base))),
                         [base + 0x1004])

    def test_invalid_relocation_block_size(self):
        base, data = self.image()
        struct.pack_into("<I", data, 0x504, 24)
        with self.assertRaisesRegex(ValueError, "invalid relocation block size"):
            list(relocation_sites(data, base, read_sections(data, base)))

    @staticmethod
    def image():
        data = bytearray(0x740)
        pe_offset, base = 0x80, 0x400000
        optional = pe_offset + 24
        section_headers = optional + 224
        struct.pack_into("<I", data, 0x3C, pe_offset)
        struct.pack_into("<H", data, pe_offset + 6, 2)
        struct.pack_into("<H", data, pe_offset + 20, 224)
        struct.pack_into("<II", data, optional + 96 + 5 * 8, 0x2000, 12)
        fmt = "<8sIIIIIIHHI"
        struct.pack_into(fmt, data, section_headers, b"CSEG", 0x100, 0x1000,
                         0x200, 0x300, 0, 0, 0, 0, 0x20000000)
        struct.pack_into(fmt, data, section_headers + 40, b"CSEG", 0x280, 0x2000,
                         0x240, 0x500, 0, 0, 0, 0, 0x20000000)
        struct.pack_into("<IIHH", data, 0x500, 0x1000, 12, 0x3004, 0)
        return base, data


if __name__ == "__main__":
    unittest.main()

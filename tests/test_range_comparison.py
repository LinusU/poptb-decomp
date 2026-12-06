from contextlib import redirect_stdout
import io
import json
from pathlib import Path
import tempfile
import unittest
from unittest.mock import patch

from tools.compare_image_ranges import comparison, compare_ranges, main


class SampleImage:
    def __init__(self, ranges):
        self.ranges = ranges
        self.digest = "test-digest"

    def range_at(self, rva, size):
        data = self.ranges[rva]
        if len(data) != size:
            raise ValueError("test range size differs")
        return data


class RangeComparisonTests(unittest.TestCase):
    def test_explicit_moved_range_is_exact(self):
        ref = SampleImage({0x1000: b"abcd"})
        cand = SampleImage({0x2000: b"abcd"})
        result, = compare_ranges([{
            "symbol": "probe", "reference_rva": "0x1000", "reference_size": 4,
            "candidate_rva": "0x2000", "candidate_size": 4,
        }], ref, cand)
        self.assertEqual(result["status"], "exact")
        self.assertEqual(result["matched_bytes"], 4)

    def test_differences_include_both_rvas(self):
        ref = SampleImage({0x1000: b"abcdef"})
        cand = SampleImage({0x2000: b"aXYd"})
        result, = compare_ranges([{
            "symbol": "probe", "reference_rva": "0x1000", "reference_size": 6,
            "candidate_rva": "0x2000", "candidate_size": 4,
        }], ref, cand)
        self.assertEqual(result["status"], "different")
        self.assertEqual(result["unmatched"], [
            {"kind": "different", "reference_rva": "0x1001", "candidate_rva": "0x2001", "size": 2},
            {"kind": "reference_only", "reference_rva": "0x1004", "candidate_rva": None, "size": 2},
        ])

    def test_additional_candidate_bytes(self):
        self.assertEqual(comparison(b"abc", b"abcde"), (3, [("candidate_only", 3, 5)]))

    def test_missing_candidate_preserves_all_unmatched_reference_bytes(self):
        ref = SampleImage({0x1000: b"abcd"})
        result, = compare_ranges([{
            "symbol": "probe", "reference_rva": "0x1000", "reference_size": 4,
        }], ref)
        self.assertEqual(result["status"], "not_compared")
        self.assertEqual(result["unmatched_reference_bytes"], 4)
        self.assertEqual(result["unmatched"][0]["reference_rva"], "0x1000")

    def test_strict_cli_rejects_incomplete_comparisons(self):
        reference = SampleImage({0x1000: b"abcd"})
        mapping = {
            "symbol": "probe", "reference_rva": "0x1000", "reference_size": 4,
            "candidate_rva": "0x2000", "candidate_size": 4,
        }
        missing = {key: value for key, value in mapping.items() if not key.startswith("candidate_")}
        with tempfile.TemporaryDirectory() as directory:
            ranges = Path(directory) / "ranges.json"
            argv = [
                "compare_image_ranges", "reference.exe", "--candidate", "candidate.exe",
                "--ranges", str(ranges), "--require-exact",
            ]
            for entries, candidate, status, code in (
                ([mapping], b"abcd", "exact", 0),
                ([mapping], b"abcX", "different", 2),
                ([missing], b"abcd", "not_compared", 2),
                ([], b"abcd", None, 2),
            ):
                with self.subTest(status=status):
                    ranges.write_text(json.dumps(entries), encoding="utf-8")
                    output = io.StringIO()
                    images = [reference, SampleImage({0x2000: candidate})]
                    with patch("sys.argv", argv), patch(
                        "tools.compare_image_ranges.Image", side_effect=images
                    ), redirect_stdout(output):
                        self.assertEqual(main(), code)
                    report = json.loads(output.getvalue())
                    self.assertEqual([row["status"] for row in report["ranges"]], [status] if status else [])

    def test_rejects_partial_candidate_mapping(self):
        ref = SampleImage({0x1000: b"abcd"})
        with self.assertRaisesRegex(ValueError, "must be supplied together"):
            compare_ranges([{
                "symbol": "probe", "reference_rva": "0x1000", "reference_size": 4,
                "candidate_rva": "0x2000",
            }], ref)


if __name__ == "__main__":
    unittest.main()

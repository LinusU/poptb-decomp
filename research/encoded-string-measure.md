# Encoded string measure

Status: **raw byte-exact**, 35/35 bytes. The name is descriptive; no historical text ownership is claimed.

The cdecl function scans a zero-terminated word string. It adds `2` for word `0x31` and `6` for every other nonzero word, returning the total. Four direct calls support the entry, beginning at `0x000a0477`.

The reconstruction is [`encoded_string_measure.c`](../src/reconstructed/encoded_string_measure.c), ordinary C with no assembly. The strict unmasked comparison in [the report](encoded-string-measure-byteexact-report.json) has zero unmatched bytes. Historical names, character meaning, translation-unit membership, and final link order remain unverified.

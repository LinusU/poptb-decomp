# Word pair high-bit match

Status: **raw byte-exact**, 41/41 bytes at `0x000d3dd0`. The name is descriptive; no historical ownership is claimed.

`MatchWordPairHighBits` compares the `0xfe00` high-bit fields of two word pairs. It returns byte one only when both xor-masked words have no differing high bits; otherwise it returns zero. A direct-call scan found one caller at RVA `0x000d3664`.

The reconstruction is [`word_pair_match.cpp`](../src/reconstructed/word_pair_match.cpp), ordinary C++ with no assembly. Casting each masked result to `short` before comparison preserves MSVC 4.2's full word-sized `test` encodings; omitting that cast lets the compiler narrow them to high-byte tests. The strict unmasked comparison in [the report](word-pair-match-byteexact-report.json) has zero unmatched bytes, with the mapping in [the range manifest](word-pair-match-ranges.json). Historical naming, record ownership, translation-unit membership, and final link order remain unverified.

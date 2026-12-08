# Word string operations

Status: **raw byte-exact**, 44/44 bytes across one function. `FindWordInString` is a descriptive name; no historical symbol is claimed.

The function scans a zero-terminated 16-bit string for a word value and returns the matching pointer or zero. The reference uses the nonzero-or-match loop structure and a word-sized subtract/compare/`sbb` sequence to form the result without an explicit branch. The reconstruction in `src/reconstructed/word_string_operations.c` is ordinary C with no assembly. The pinned MSVC 4.2 `/O2 /MT` candidate is exact in [the report](word-string-operations-byteexact-report.json). Historical naming, translation-unit boundaries, and final link order remain unverified.

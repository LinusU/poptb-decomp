# Word string comparison

Status: **raw byte-exact**, 69/69 bytes across one function. `CompareWordStrings` is a descriptive name; no historical symbol is claimed.

The function compares two zero-terminated 16-bit strings. It subtracts the zero-extended current words, continues while the difference is zero and the right-hand word is nonzero, and normalizes the final difference to `-1`, `0`, or `1`. The reconstruction in `src/reconstructed/word_string_compare.c` is ordinary C with no assembly.

The pinned MSVC 4.2 `/O2 /MT` probe was linked without CRT, with the function at candidate RVA `0x1000`. The strict unmasked comparison in [the report](word-string-compare-byteexact-report.json) matched all 69 reference bytes. Historical naming, translation-unit boundaries, and final link order remain unverified.

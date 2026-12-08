# Type-five accessors

Status: **raw byte-exact**, 81/81 bytes across four functions. Names are descriptive; no historical symbol is claimed.

The family reads and writes the packed byte at object offset `+0xb2` neighboring the already reconstructed type-five predicate. It contains a low-six-bit nonzero predicate, a selector returning either the signed byte at `+0x2f` or the packed high bits, a high-bit getter, and a setter shifting the `+0x2f` byte into the high bits. `src/reconstructed/type_five_accessors.c` uses ordinary C byte operations with no assembly. The pinned MSVC 4.2 `/O2 /MT` candidate is exact in [the report](type-five-accessors-byteexact-report.json). Exact object type, historical names, translation-unit boundaries, and final link order remain unverified.

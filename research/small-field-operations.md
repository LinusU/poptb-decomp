# Small field operations

Status: **raw byte-exact**, 148/148 bytes across nine functions. Names are descriptive; no historical symbol is claimed.

The family comprises three object flag setters at field `+0x68`, two word-field reset routines, two constructor-like object initializers, an eight-field reset, and a byte setter at `+0xab`. `src/reconstructed/small_field_operations.c` uses ordinary C++ field assignments in the observed store order, with no assembly. The pinned MSVC 4.2 `/TP /O2 /MT` candidate is exact in [the report](small-field-operations-byteexact-report.json). Exact field semantics, names, translation unit, and final link order remain unverified.

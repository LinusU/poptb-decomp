# Pair operations

Status: **raw byte-exact**, 101/101 bytes across six functions. Names are descriptive; no historical symbol is claimed.

The family contains two multi-field setters, width/height subtraction accessors, a forward pair copy, and a thiscall copy of an eight-byte pair into object field `+0x08`. `src/reconstructed/pair_operations.c` uses ordinary C++ field and small-structure copies, with no assembly. The pinned MSVC 4.2 `/TP /O2 /MT` candidate is exact in [the report](pair-operations-byteexact-report.json). Exact field semantics, names, translation unit, and final link order remain unverified.

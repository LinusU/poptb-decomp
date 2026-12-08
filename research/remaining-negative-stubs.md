# Remaining negative-result object stubs

Status: **raw byte-exact**, 24/24 bytes across three methods. Names are descriptive; no historical symbol is claimed.

Each method returns `-1`; observed arities are two, three, and one dword arguments respectively, inferred from callee stack cleanup. `src/reconstructed/remaining_negative_stubs.c` uses real C++ member functions and no assembly. The pinned MSVC 4.2 `/TP /O2 /MT` candidate is exact in [the report](remaining-negative-stubs-byteexact-report.json). Exact interface semantics, names, translation unit, and final link order remain unverified.

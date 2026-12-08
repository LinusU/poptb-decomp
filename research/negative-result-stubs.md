# Negative-result object stubs

Status: **raw byte-exact**, 104/104 bytes across 13 methods. Names are descriptive; no historical symbol is claimed.

Each method returns `-1`. Their observed thiscall-shaped arities are inferred from callee stack cleanup and range from one to four dword arguments. `src/reconstructed/negative_result_stubs.c` uses real C++ member functions and no assembly. The pinned MSVC 4.2 `/TP /O2 /MT` candidate is exact in [the report](negative-result-stubs-byteexact-report.json). Exact interface semantics, names, translation unit, and final link order remain unverified.

# Constant-result object stubs

Status: **raw byte-exact**, 32/32 bytes across four methods. Names are descriptive; no historical symbol is claimed.

The methods at `0x00156b50`, `0x00156b70`, `0x00156b80`, and `0x00156fc0` each return `-1`. Their observed thiscall-shaped arities are inferred from callee stack cleanup: two arguments, one argument, two arguments, and two arguments respectively. `src/reconstructed/constant_result_stubs.c` uses real C++ member functions and no assembly. The pinned MSVC 4.2 `/TP /O2 /MT` candidate is exact in [the report](constant-result-stubs-byteexact-report.json). Exact interface semantics, names, translation unit, and final link order remain unverified.

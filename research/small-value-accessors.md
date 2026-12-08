# Small value accessors

Status: **raw byte-exact**, 26/26 bytes across three functions. Names are descriptive; no historical symbol is claimed.

- `GetObjectField5c`: 8 bytes at `[0x001470f0,0x001470f8)`, a cdecl object dword getter.
- `GetWord17e`: 10 bytes at `[0x0014dcb0,0x0014dcba)`, a thiscall object word getter zero-extended to dword.
- `GetArgumentHighBits`: 10 bytes at `[0x00170c90,0x00170c9a)`, a stdcall-shaped extraction of bits 26–31.

`src/reconstructed/small_value_accessors.c` uses readable C/C++ and no assembly. The pinned MSVC 4.2 `/TP /O2 /MT` candidate is exact in [the report](small-value-accessors-byteexact-report.json). Exact names, field semantics, translation unit, and final link order remain unverified.

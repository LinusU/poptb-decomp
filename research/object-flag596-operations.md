# Object flag `+0x596` operations

Status: **raw byte-exact**, 203/203 bytes across thirteen functions. Names are descriptive; no historical symbol is claimed.

The family contains twelve set/clear operations for bits `0x40000`, `0x20000`, `0x2000`, `0x4000`, `0x8000`, and `0x400` in the dword at object offset `+0x596`, plus a predicate returning whether bit `0x400` is clear. `src/reconstructed/object_flag596_operations.c` uses ordinary C field operations through a macro, with no assembly. The pinned MSVC 4.2 `/O2 /MT` candidate is exact in [the report](object-flag596-operations-byteexact-report.json). Exact object type, historical names, translation-unit boundaries, and final link order remain unverified.

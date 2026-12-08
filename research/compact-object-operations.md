# Compact object operations

Status: **raw byte-exact**, 109/109 bytes across seven functions. Names are descriptive; no historical symbol is claimed.

The family contains two byte/dword flag setters, a thiscall field reset, word and indexed-byte getters, and a conditional word getter selecting between fields `+0x5a2` and `+0x36a` according to byte `+0x5b4`. `src/reconstructed/compact_object_operations.c` uses ordinary C++ field access, with no assembly. The pinned MSVC 4.2 `/TP /O2 /MT` candidate is exact in [the report](compact-object-operations-byteexact-report.json). Exact field semantics, names, translation unit, and final link order remain unverified.

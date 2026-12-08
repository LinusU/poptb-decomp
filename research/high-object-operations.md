# High object operations

Status: **raw byte-exact**, 87/87 bytes across five functions. Names are descriptive; no historical symbol is claimed.

The family contains three constructor-like object initializers, a thiscall flag/field writer, and a guarded high-field getter. `src/reconstructed/high_object_operations.c` models them as small C++ objects compiled with `/TP`; no assembly is used. The pinned MSVC 4.2 `/O2 /MT` candidate is exact in [the report](high-object-operations-byteexact-report.json). Exact object ownership, historical names, complete layouts, translation-unit boundaries, and final link order remain unverified.

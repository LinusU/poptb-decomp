# Guarded object operations

Status: **raw byte-exact**, 89/89 bytes across three functions. Names are descriptive; no historical symbol is claimed.

The family contains an unguarded first-dword copy with two flag updates at object field `+0x0c`, a two-pointer-guarded masked load of object field `+0x08`, and a two-pointer-guarded byte write at `+0x2c` with flag bit `0x800`. `src/reconstructed/guarded_object_operations.c` uses ordinary C object-field access with no assembly. The pinned MSVC 4.2 `/O2 /MT` candidate is exact in [the report](guarded-object-operations-byteexact-report.json). Exact object ownership, historical names, translation-unit boundaries, and final link order remain unverified.

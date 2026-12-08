# Indexed object accessors

Status: **raw byte-exact**, 85/85 bytes across three functions. Names are descriptive; no historical symbol is claimed.

`TakeNextItem` and `TakePreviousItem` advance or retreat an unsigned object index, store it, and return the indexed dword or `-1` at the boundary. Their source branch shape matters: putting the successful path inside a positive `if` reproduces the reference's fallthrough layout. `InitializeDwordGrid` writes a repeating `0x4000,0,0` pattern to nine dword slots in the compiler-observed order. `src/reconstructed/indexed_object_accessors.c` uses readable C++ member functions plus one ordinary C-style function, with no assembly. The pinned MSVC 4.2 `/TP /O2 /MT` candidate is exact in [the report](indexed-object-accessors-byteexact-report.json). Exact field semantics, names, translation unit, and final link order remain unverified.

# Tiny value methods

Status: **raw byte-exact**, 23/23 bytes across three functions. Names are descriptive; no historical symbol is claimed.

The family contains a cdecl identity function and two thiscall first-dword initializers that return `this`. The stored constants are exact instruction evidence and are probably vtable or object-type pointers, but that identity is not claimed. `src/reconstructed/tiny_value_methods.c` is ordinary C++ compiled with MSVC `/TP`; it uses no assembly. The pinned MSVC 4.2 `/O2 /MT` candidate is exact in [the report](tiny-value-methods-byteexact-report.json). Object ownership, constant meaning, historical names, translation-unit boundaries, and final link order remain unverified.

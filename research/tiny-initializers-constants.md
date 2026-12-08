# Tiny initializers and constant methods

Status: **raw byte-exact**, 60/60 bytes across nine functions. Names are descriptive; no historical symbol is claimed.

Six thiscall methods write a zero or nonzero dword into the first object field. The nonzero constants are exact instruction evidence and are probably vtable or object-type pointers, but that identity is not claimed. Three cdecl methods return immediate constants. `src/reconstructed/tiny_initializers_constants.c` is ordinary C++ compiled with MSVC `/TP`; it uses no assembly. The pinned MSVC 4.2 `/O2 /MT` candidate is exact in [the report](tiny-initializers-constants-byteexact-report.json). Object ownership, constant meaning, historical names, translation-unit boundaries, and final link order remain unverified.

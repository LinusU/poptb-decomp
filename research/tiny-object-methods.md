# Tiny object methods

Status: **raw byte-exact**, 22/22 bytes across four methods. Names are descriptive; no historical symbol is claimed.

The family contains a thiscall method returning object address `+0x08`, a thiscall memory increment of field `+0x24`, and two constructor-like vtable-pointer initializers. The exact integer constants `0x58f0f8` and `0x58f690` are instruction evidence for those two initializers. `src/reconstructed/tiny_object_methods.c` is ordinary C++ compiled with MSVC `/TP`; it uses no assembly. The pinned MSVC 4.2 `/O2 /MT` candidate is exact in [the report](tiny-object-methods-byteexact-report.json). Object ownership, historical names, vtable identity, translation-unit boundaries, and final link order remain unverified.

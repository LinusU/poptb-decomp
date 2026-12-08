# Small object operations

Status: **raw byte-exact**, 76/76 bytes across three functions. `ThreeFieldObject`, `WordPackingObject`, and their method names are descriptive; no historical symbols or complete object identities are claimed.

`ThreeFieldObject::InitializeCopy` copies the first dword pointed to by its first argument, stores the second argument in the next field, clears the third field, and returns the object. `WordPackingObject::DuplicateWord` places a 16-bit argument in both halves of a dword result through a small union. `WordPackingObject::ResetFields` clears the observed word/dword fields at `+0x0c`, `+0x10`, `+0x1c`, `+0x08`, and `+0x18`, then returns the object.

The reconstructions in `src/reconstructed/three_field_object.c` and `src/reconstructed/word_packing_object.c` are ordinary C++ compiled with MSVC `/TP`; they contain no assembly. The pinned MSVC 4.2 `/O2 /MT` probe was linked without CRT, with the methods at candidate RVAs `0x1000`, `0x1020`, and `0x1040`. The strict unmasked comparison in [the report](small-object-operations-byteexact-report.json) matched all 76 reference bytes. Complete object layouts, historical naming, translation-unit boundaries, and final link order remain unverified.

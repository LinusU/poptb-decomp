# Object field pair setter (`0x0002d140`)

Status: **raw byte-exact**, 17/17 bytes. Names are descriptive; no historical symbol is claimed.

The pinned function occupies `[0x0002d140,0x0002d151)`. It receives an object pointer in `ecx`, stores the first dword stack argument at `+0x20`, stores the second at `+0x24`, and returns with `ret 8`. This is the expected shape of an MSVC thiscall member function.

`src/reconstructed/object_field_pair_setter.c` models the object as a packed C++ class compiled with `/TP`. No assembly or machine-code stubs are used.

The pinned MSVC 4.2 `/TP /O2 /MT` candidate places the method at RVA `0x00001000`. The strict raw comparison in [the report](object-field-pair-setter-byteexact-report.json) is exact. Source SHA-256 `620a798bfcec94f5d36cdbc807cbd78f500ca38a65cb4032b9ed86324fc2b1a1`; candidate SHA-256 `bd2d4a9fe6977b54a17eefa818c2f8d3f5d1187b96b8e3a2af388b3b23966852`. Exact type identity, complete layout, names, source spelling, translation unit, and final link order remain unverified.

# Object field 4c reset (`0x0002d380`)

Status: **raw byte-exact**, 8/8 bytes. Names are descriptive; no historical symbol is claimed.

The pinned function occupies `[0x0002d380,0x0002d388)`. It receives an object pointer in `ecx`, stores zero in the dword at `+0x4c`, and returns with a plain `ret`. This is a no-argument MSVC thiscall member-function shape. Exact field semantics remain unverified.

`src/reconstructed/object_field4c_reset.c` models the observed field in a packed C++ class compiled with `/TP`. No assembly or machine-code stubs are used.

The pinned MSVC 4.2 `/TP /O2 /MT` candidate places the method at RVA `0x00001000`. The strict raw comparison in [the report](object-field4c-reset-byteexact-report.json) is exact. Source SHA-256 `75ff9003a12f12b89683e19d6aa96f0572a11628324eb0b6025d9f21141b207a`; candidate SHA-256 `4eafefe173e9dbe85bfc20aabfc28a8889ad801dc241a50854588623484d74f5`. Exact type identity, complete layout, names, source spelling, translation unit, and final link order remain unverified.

# Object field copy method (`0x0002d040`)

Status: **raw byte-exact**, 21/21 bytes. Names are descriptive; no historical symbol is claimed.

The pinned function occupies `[0x0002d040,0x0002d055)`. It receives an object pointer in `ecx` and two output-pointer arguments on the stack. It copies the object dword at `+0x18` through the first output pointer and the object dword at `+0x1c` through the second, then returns with `ret 8`. This is the expected shape of an MSVC thiscall member function.

`src/reconstructed/object_field_copy.c` models the object as a packed C++ class compiled with `/TP`. No assembly or machine-code stubs are used.

The pinned MSVC 4.2 `/TP /O2 /MT` candidate places the method at RVA `0x00001000`. The strict raw comparison in [the report](object-field-copy-byteexact-report.json) is exact. Source SHA-256 `8b3c6199beb670ec5888d3095b6e1d66a684d013e37bceee3a9e174cb0e6db09`; candidate SHA-256 `0409f58f6d0e00c44491edb52607aa318276ddc6061d6c5da66af8081b8b0bfb`. Exact type identity, field semantics, complete layout, names, source spelling, translation unit, and final link order remain unverified.

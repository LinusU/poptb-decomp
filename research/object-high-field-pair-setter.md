# High object field pair setter (`0x0002d160`)

Status: **raw byte-exact**, 23/23 bytes. Names are descriptive; no historical symbol is claimed.

The pinned function occupies `[0x0002d160,0x0002d177)`. It receives an object pointer in `ecx`, stores the first dword stack argument at `+0xf8`, stores the second at `+0xfc`, and returns with `ret 8`. This is the expected shape of an MSVC thiscall member function.

`src/reconstructed/object_high_field_pair_setter.c` models the object as a packed C++ class compiled with `/TP`. No assembly or machine-code stubs are used.

The pinned MSVC 4.2 `/TP /O2 /MT` candidate places the method at RVA `0x00001000`. The strict raw comparison in [the report](object-high-field-pair-setter-byteexact-report.json) is exact. Source SHA-256 `a84d33831554bbf123e28879dc35fc29103b55d8c910d34779c51586a5ef0019`; candidate SHA-256 `4ec4a247eaa6936516b313121e169c3f706e1ae44810ec662d309b5bb66eca7b`. Exact type identity, complete layout, names, source spelling, translation unit, and final link order remain unverified.

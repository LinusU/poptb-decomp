# Object field 38 setter (`0x0002d130`)

Status: **raw byte-exact**, 10/10 bytes. Names are descriptive; no historical symbol is claimed.

The pinned function occupies `[0x0002d130,0x0002d13a)`. It receives an object pointer in `ecx`, stores the single dword stack argument at object offset `+0x38`, and returns with `ret 4`. This is the expected shape of an MSVC thiscall member function.

`src/reconstructed/object_field38_setter.c` models the object as a packed C++ class compiled with `/TP`. The body is `field_38 = value;`. No assembly or machine-code stubs are used.

The pinned MSVC 4.2 `/TP /O2 /MT` candidate places the method at RVA `0x00001000`. The strict raw comparison in [the report](object-field38-setter-byteexact-report.json) is exact. Source SHA-256 `4a00e9424646b35198fbcab146f73627af32acaa232be61cf08a52187c45d526`; candidate SHA-256 `ef8c0b52b0dda92aad762c4829f56395d6d98b6766aa6d99b0b66434adbb9639`. Exact type identity, complete layout, names, source spelling, translation unit, and final link order remain unverified.

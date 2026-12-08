# Virtual slot eight constant result (`0x00178680`)

Status: **raw byte-exact**, 8/8 bytes. Names are descriptive; no historical symbol is claimed.

The pinned function occupies `[0x00178680,0x00178688)`. It is a thiscall virtual method with three dword stack arguments, ignores them, returns `-1`, and removes 12 bytes with `ret 0xc`. It is vtable entry 8 in the table at RVA `0x00194c68`; no direct callers were found.

`src/reconstructed/list_virtual_constant8.c` models the object as a C++ class compiled with `/TP`; eight earlier virtual declarations establish the slot index. The body is `return -1;`. No assembly or machine-code stubs are used.

The pinned MSVC 4.2 `/TP /O2 /MT` candidate places the method at RVA `0x00001000`. The strict raw comparison in [the report](list-virtual-constant8-byteexact-report.json) is exact. Source SHA-256 `75ec4ba6730540c355dbe88314a643d2b797c8d041cf5dfa0a2dc32d1a89771a`; candidate SHA-256 `f11f633f972f53b7fe2eb0d83a86161c170d2ad44db7bc430ab0be37d8f7b063`. Exact semantics, complete layout, names, source spelling, translation unit, and final link order remain unverified.

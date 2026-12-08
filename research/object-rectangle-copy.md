# Object rectangle copy (`0x0016e0f0`)

Status: **raw byte-exact**, 41/41 bytes. Names are descriptive; no historical symbol is claimed.

The pinned function occupies `[0x0016e0f0,0x0016e119)`. Under the observed thiscall ABI it accepts a pointer to four dwords, copies them into object fields `+0x10` through `+0x1c`, sets flag bit `0x1000` at object `+0x2c`, and returns with `ret 4`. Exact rectangle and flag semantics remain unverified.

`src/reconstructed/object_rectangle_copy.c` implements the method as a real C++ member function. It uses a local destination pointer and a local copy of the final dword; this readable form reproduces the reference's `esi` destination pointer, final-value load, flag update, and store ordering. No assembly or machine-code stubs are used.

The pinned MSVC 4.2 `/TP /O2 /MT` candidate places the function at RVA `0x00001000`. The strict raw comparison in [the report](object-rectangle-copy-byteexact-report.json) is exact. Source SHA-256 `73640e925fb21872e719e650e78f12760a126bfb8572664f486f9abcf10f3461`; candidate SHA-256 `e3e3a6d1ecc5ad072abe7b6be86e4addbe8c4533812b9bed8303dd6dbbca86f5`. Exact names, source spelling, translation unit, and final link order remain unverified.

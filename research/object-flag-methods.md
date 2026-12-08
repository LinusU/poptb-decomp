# Adjacent object flag methods (`0x0016f220`–`0x0016f282`)

Status: **raw byte-exact**, 53/53 bytes across seven adjacent methods. Names are descriptive; no historical symbols are claimed.

The pinned methods are 16-byte-aligned members of one small method family:

- `[0x0016f220,0x0016f224)` returns the dword at `+0x04`.
- `[0x0016f230,0x0016f23a)` inclusive-ors its dword argument into the flags at `+0x08` and returns with `ret 4`.
- `[0x0016f240,0x0016f24c)` clears the flags selected by its dword argument at `+0x08` and returns with `ret 4`.
- `[0x0016f250,0x0016f258)` returns `-1` and removes two dword arguments.
- `[0x0016f260,0x0016f268)` returns `-1` and removes one dword argument.
- `[0x0016f270,0x0016f278)` returns `-1` and removes two dword arguments.
- `[0x0016f280,0x0016f283)` returns zero.

All receive the object pointer in `ecx`, the expected MSVC thiscall shape. The negative-result methods may be interface stubs or unsupported operations, but that role is not independently proven. Exact object type and field semantics remain unverified.

`src/reconstructed/object_flag_methods.c` models the observed fields in one packed C++ class compiled with `/TP`. The source order preserves the original method order. No assembly or machine-code stubs are used.

The pinned MSVC 4.2 `/TP /O2 /MT` candidate places the seven methods at RVAs `0x00001000` through `0x00001060`, spaced by 16 bytes just like the original family. The strict raw comparison in [the report](object-flag-methods-byteexact-report.json) is exact for every stated range. Source SHA-256 `bd151fbd366490011416926a9eb18db53cf0d108b03fad97e2da18f55c74492a`; candidate SHA-256 `f4121985118ecb1c19ff471069b2fc28340b8bc314d6d654cab5a03bddbc03be`. Exact type identity, complete layout, names, source spelling, translation unit, and final link order remain unverified.

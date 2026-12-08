# Adjacent object region accessors (`0x00177610`–`0x00177679`)

Status: **raw byte-exact**, 35/35 bytes across seven adjacent methods. Names are descriptive; no historical symbols are claimed.

The pinned methods are 16-byte-aligned members of one small accessor family:

- `[0x00177610,0x00177614)` returns the dword at `+0x38`.
- `[0x00177620,0x00177624)` returns the dword at `+0x34`.
- `[0x00177630,0x00177634)` returns the dword at `+0x3c`.
- `[0x00177640,0x00177645)` returns the word at `+0x40`.
- `[0x00177650,0x00177654)` returns the byte at `+0x42`.
- `[0x00177660,0x00177664)` returns the byte at `+0x43`.
- `[0x00177670,0x0017767a)` stores one dword argument at `+0x04` and returns with `ret 4`.

All receive the object pointer in `ecx`, the expected MSVC thiscall shape. Their exact object type and field semantics remain unverified.

`src/reconstructed/object_region_accessors.c` models the observed fields in one packed C++ class compiled with `/TP`. The source order preserves the original accessor order. No assembly or machine-code stubs are used.

The pinned MSVC 4.2 `/TP /O2 /MT` candidate places the seven methods at RVAs `0x00001000` through `0x00001060`, spaced by 16 bytes just like the original family. The strict raw comparison in [the report](object-region-accessors-byteexact-report.json) is exact for every stated range. Source SHA-256 `3ecb454c0688427ab1368ad1667e8b34b26ab2995795681b091d647bb2b4c536`; candidate SHA-256 `e419f14b2e03513df15b1331b72cfea8e889b7ea4af250bdf34fb58e40b700b7`. Exact type identity, complete layout, names, source spelling, translation unit, and final link order remain unverified.

# Adjacent object value accessors (`0x0012d680`–`0x0012d6b3`)

Status: **raw byte-exact**, 22/22 bytes across four adjacent methods. Names are descriptive; no historical symbols are claimed.

The pinned methods are 16-byte-aligned members of one small accessor family:

- `[0x0012d680,0x0012d684)` returns the dword at `+0x0c`.
- `[0x0012d690,0x0012d69a)` stores one dword argument at `+0x10` and returns with `ret 4`.
- `[0x0012d6a0,0x0012d6a4)` returns the dword at `+0x10`.
- `[0x0012d6b0,0x0012d6b4)` returns the dword at `+0x14`.

All receive the object pointer in `ecx`, the expected MSVC thiscall shape. Their exact object type and field semantics remain unverified.

`src/reconstructed/object_value_accessors.c` models the observed fields in one packed C++ class compiled with `/TP`. The source order preserves the original method order. No assembly or machine-code stubs are used.

The pinned MSVC 4.2 `/TP /O2 /MT` candidate places the four methods at RVAs `0x00001000` through `0x00001030`, spaced by 16 bytes just like the original family. The strict raw comparison in [the report](object-value-accessors-byteexact-report.json) is exact for every stated range. Source SHA-256 `e147c6882c8c22d85b2517341ec1a6db3210ddbb293ab947bdc213269880bb85`; candidate SHA-256 `24e250f06fc71ffd8aa787147673b1640294dde2f65896650acfc6d1fb2fa463`. Exact type identity, complete layout, names, source spelling, translation unit, and final link order remain unverified.

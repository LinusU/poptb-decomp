# Object field 10 getter (`0x00159cf0`)

Status: **raw byte-exact**, 4/4 bytes. Names are descriptive; no historical symbol is claimed.

The pinned function occupies `[0x00159cf0,0x00159cf4)`. It receives an object pointer in `ecx`, returns the dword at `+0x10` in `eax`, and uses a plain `ret`. This is a no-argument MSVC thiscall member-function shape. Exact field semantics remain unverified.

`src/reconstructed/object_field10_getter.c` models the observed field in a packed C++ class compiled with `/TP`. No assembly or machine-code stubs are used.

The pinned MSVC 4.2 `/TP /O2 /MT` candidate places the method at RVA `0x00001000`. The strict raw comparison in [the report](object-field10-getter-byteexact-report.json) is exact. Source SHA-256 `401a3b53e8bb3ac56632db4ddc33d4fb46d1f69785b1457ff49b093d55a06981`; candidate SHA-256 `c1a3cd6396cb70a86eb1f11d30f7905381a929a87e15513f0ef979b2fc2881c2`. Exact type identity, complete layout, names, source spelling, translation unit, and final link order remain unverified.

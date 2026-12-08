# Object mode reset (`0x000e9b40`)

Status: **raw byte-exact**, 44/44 bytes. Names are descriptive; no historical symbol is claimed.

The pinned function occupies `[0x000e9b40,0x000e9b6c)`. Under the observed cdecl ABI it receives an object pointer, clears bit `0x800` and bit `0x20000000` in the dword at `+0x0c`, sets bit `0x1000` there, stores zero in the word at `+0x61` and the byte at `+0x66`, then returns. Exact field semantics remain unverified.

`src/reconstructed/object_mode_reset.c` models only the observed fields in a packed structure. The three flag operations remain separate source statements, matching the reference's repeated dword stores. No assembly or machine-code stubs are used.

The pinned MSVC 4.2 `/O2 /MT` candidate places the function at RVA `0x00001000`. The strict raw comparison in [the report](object-mode-reset-byteexact-report.json) is exact. Source SHA-256 `e77be5d8080357f6785864eb094e31bc69f42ad20cf16c85ea98eebcb4625619`; candidate SHA-256 `858dfb4a66d4e627c8a3e393a88ed1b9d8a1c44fad78344a89f8c526b932651a`. Exact type identity, complete layout, names, source spelling, translation unit, and final link order remain unverified.

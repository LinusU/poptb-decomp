# Object state reset (`0x0000fdd0`)

Status: **raw byte-exact**, 12/12 bytes. Names are descriptive; no historical symbol is claimed.

The pinned function occupies `[0x0000fdd0,0x0000fddc)`. Under the observed cdecl ABI it accepts one object pointer, stores zero in the dword at object offset `+0x30`, and returns. Nearby functions test or write related fields, but the exact semantic meaning of the state value remains unverified.

`src/reconstructed/object_state_reset.c` uses a packed structure modeling only the observed dword. The body is `object->state_30 = 0;`. No assembly or machine-code stubs are used.

The pinned MSVC 4.2 `/O2 /MT` candidate places the function at RVA `0x00001000`. The strict raw comparison in [the report](object-state-reset-byteexact-report.json) is exact. Source SHA-256 `6902ddaec266b101bc2b3cedde0f7a8c8e916103dc245194823e9ec6d6e02c73`; candidate SHA-256 `a2b4ad97a32f0498ca7b3f6cee5a6d5af865fe76f5d1fcc56fadd0e3b8604f51`. Complete layout, names, source spelling, translation unit, and final link order remain unverified.

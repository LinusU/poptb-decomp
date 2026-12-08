# Object flag bit setter (`0x0000bae0`)

Status: **raw byte-exact**, 12/12 bytes. Names are descriptive; no historical symbol is claimed.

The pinned function occupies `[0x0000bae0,0x0000baec)`. Under the observed cdecl ABI it accepts one object pointer, sets bit `0x10` in the byte at object offset `+0x9c`, and returns. The adjacent predicate at `0x0000bac0` masks the same bit, providing local field evidence.

`src/reconstructed/object_flag_bit_setter.c` uses a packed structure modeling only the observed byte. The body is `object->flags_9c |= 0x10;`. No assembly or machine-code stubs are used.

The pinned MSVC 4.2 `/O2 /MT` candidate places the function at RVA `0x00001000`. The strict raw comparison in [the report](object-flag-bit-setter-byteexact-report.json) is exact. Source SHA-256 `45dae04e15b86f1e429d8c5600cdff727490525f898de130957d5d5bbe340863`; candidate SHA-256 `8f3e826a9d9e4e59e61bb384669390efcec5b12360ecb8d547d3ab5f62e77509`. Complete layout, names, source spelling, translation unit, and final link order remain unverified.

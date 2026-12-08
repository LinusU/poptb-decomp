# Object multi-field write (`0x0000cc30`)

Status: **raw byte-exact**, 38/38 bytes. Names are descriptive; no historical symbol is claimed.

The pinned function occupies `[0x0000cc30,0x0000cc56)`. Under the observed cdecl ABI it accepts an object pointer and three scalar arguments. It writes the low word of the second argument at `+0x74`, zeroes the word at `+0x72`, sets bit `0x10` in byte `+0x36`, writes the low word of the third argument at `+0x76`, and writes the low byte of the fourth argument at `+0x71`.

`src/reconstructed/object_multi_field_write.c` uses a packed structure modeling only the observed fields. MSVC 4.2 emits the reference register-load order when the zeroing assignment precedes the first word assignment in source; the optimizer reorders those independent field stores into the reference order. No assembly or machine-code stubs are used.

The pinned MSVC 4.2 `/O2 /MT` candidate places the function at RVA `0x00001000`. The strict raw comparison in [the report](object-multi-field-write-byteexact-report.json) is exact. Source SHA-256 `8f33a02aa2f7ba22f306ebe0ed3d3e8eb77e2d8640d3552df519a0f3de68ef92`; candidate SHA-256 `3d0df9115e3b537e790f3d3c5f5265b086b050ea67d48f2a1fe3f911b868a24a`. Complete layout, names, source spelling, translation unit, and final link order remain unverified.

# Object flag bit predicate (`0x0000bac0`)

Status: **raw byte-exact**, 17/17 bytes. Names are descriptive; no historical symbol is claimed.

The pinned function occupies `[0x0000bac0,0x0000bad1)`. Under the observed cdecl ABI it accepts one object pointer, loads the word at object offset `+0x9c`, masks it with `0x10`, and returns the isolated bit as a dword zero or nonzero result. The adjacent setter at `0x0000bae0` updates the same bit in the byte at `+0x9c`, providing local field evidence.

`src/reconstructed/object_flag_bit_predicate.c` uses a packed structure modeling only the observed word. The body is `return object->flags_9c & 0x10;`. No assembly or machine-code stubs are used.

The pinned MSVC 4.2 `/O2 /MT` candidate places the function at RVA `0x00001000`. The strict raw comparison in [the report](object-flag-bit-predicate-byteexact-report.json) is exact. Source SHA-256 `253e3538ad7c61e9848e41b874c5dcf3bfb6ff99cbb03954bf14afbb51103f80`; candidate SHA-256 `f239081d40e10f26c406f0a73f38e93efe8ef9a32424a8d97987abb40dcf6036`. Complete layout, names, source spelling, translation unit, and final link order remain unverified.

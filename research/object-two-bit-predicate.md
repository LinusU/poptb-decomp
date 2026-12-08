# Object two-bit predicate (`0x0000cc10`)

Status: **raw byte-exact**, 27/27 bytes. Names are descriptive; no historical symbol is claimed.

The pinned function occupies `[0x0000cc10,0x0000cc2b)`. Under the observed cdecl ABI it accepts one object pointer and loads the word at object offset `+0x35`. It returns 1 only when bit `0x400` is set and bit `0x800` is clear; otherwise it returns zero. The compiler tests both bits through the high byte register, matching the original byte sequence.

`src/reconstructed/object_two_bit_predicate.c` uses a packed structure modeling only the observed word. The body is a direct `(flags & 0x400) && !(flags & 0x800)` predicate. No assembly or machine-code stubs are used.

The pinned MSVC 4.2 `/O2 /MT` candidate places the function at RVA `0x00001000`. The strict raw comparison in [the report](object-two-bit-predicate-byteexact-report.json) is exact. Source SHA-256 `6a5a9f1b36c254b373a108a3ee2fa43b41ab0416afd2faa06516f2174f985f4b`; candidate SHA-256 `c49ca091e8edc869238e7a732d39664f0c2afda5f615eb7b0c907d34f3aafb28`. Complete layout, names, source spelling, translation unit, and final link order remain unverified.

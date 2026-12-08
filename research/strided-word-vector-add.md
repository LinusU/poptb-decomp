# Strided word vector add (`0x00001ac0`)

Status: **raw byte-exact**, 31/31 bytes. Names are descriptive; no historical symbol is claimed.

The pinned function occupies `[0x00001ac0,0x00001adf)`. Under the observed cdecl ABI it accepts source and destination pointers to at least three 16-bit elements. It adds source element 0 into destination element 0, source element 1 into destination element 2, and source element 2 into destination element 1. The cross-ordering is explicit in the memory operands.

`src/reconstructed/strided_word_vector_add.c` expresses those three additions directly. No assembly or machine-code stubs are used.

The pinned MSVC 4.2 `/O2 /MT` candidate places the function at RVA `0x00001000`. The strict raw comparison in [the report](strided-word-vector-add-byteexact-report.json) is exact. Source SHA-256 `b82ecc46e87d0c3ff787d1a010a10a093368de7a00ff0948ca809066478aca99`; candidate SHA-256 `af4c98395a4b5a011e01bb42bc24356038f04f5cd4a21d759a6304e6ef64329b`. Exact element semantics, names, source spelling, translation unit, and final link order remain unverified.

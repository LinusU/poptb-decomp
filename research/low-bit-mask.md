# Low-bit argument mask (`0x00177950`)

Status: **raw byte-exact**, 10/10 bytes. The name is descriptive; no historical symbol is claimed.

The pinned function occupies `[0x00177950,0x0017795a)`. Under the observed stdcall-shaped ABI it returns the low bit of its dword argument and uses `ret 4`. `src/reconstructed/low_bit_mask.c` uses readable C and no assembly. The pinned MSVC 4.2 `/O2 /MT` candidate is exact in [the report](low-bit-mask-byteexact-report.json). Exact name, translation unit, and final link order remain unverified.

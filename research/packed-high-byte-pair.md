# Packed high-byte pair (`0x00004c50`)

Status: **raw byte-exact**, 44/44 bytes. Names are descriptive; no historical symbol is claimed.

The pinned function occupies `[0x00004c50,0x00004c7c)`. Under the observed cdecl ABI it accepts a pointer to at least two 16-bit input words. It shifts each input right by eight, clears bit zero of each resulting byte, packs the first result into the low byte of a local word and the second into the high byte, and returns that packed word.

`src/reconstructed/packed_high_byte_pair.c` uses a two-byte local array and reinterprets it as a word. MSVC 4.2 reproduces the reference's small stack allocation and byte stores exactly. No assembly or machine-code stubs are used.

The pinned MSVC 4.2 `/O2 /MT` candidate places the function at RVA `0x00001000`. The strict raw comparison in [the report](packed-high-byte-pair-byteexact-report.json) is exact. Source SHA-256 `b1e57cd3e948e8e94cac756be92e3e2f4da3cb1ecf26af243275e541b97a6df9`; candidate SHA-256 `8a0744d0c3ffb85d546ce7cacbc6a6f98cfd56ecb6472c85770e0323e22ee7c5`. Exact input semantics, original type spellings, names, translation unit, and final link order remain unverified.

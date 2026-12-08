# Three-field object clear

Status: **raw byte-exact**, 15/15 bytes. The name is descriptive; no historical symbol is claimed.

`ClearThreeFields` uses the observed `cdecl` one-argument ABI and zeroes three adjacent dword fields at object offsets `+0x00`, `+0x04`, and `+0x08`. The reconstruction uses the MSVC `memset` intrinsic with a constant twelve-byte count. MSVC 4.2 expands that intrinsic into exactly the reference's three dword stores and chooses the reference's object/zero register allocation, unlike explicit individual assignments. The pinned `/O2 /MT` probe was linked without CRT. The strict unmasked comparison in [the report](three-field-clear-byteexact-report.json) matched all 15 reference bytes. Complete object identity, historical naming, translation-unit boundaries, and final link order remain unverified.

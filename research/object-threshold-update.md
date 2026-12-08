# Object threshold update

Status: **raw byte-exact**, 79/79 bytes. The name is descriptive; no historical symbol is claimed.

`UpdateObjectThreshold` uses the observed `cdecl` one-argument ABI. While flag bit `0x100000` is clear in object dword `+0x10`, it writes byte `+0x32` as `0x40`, divides the signed word at `+0x84` by 100 using the observed 16-bit division sequence, clamps nonpositive quotients to one, increments byte `+0x31`, and sets flag bit `0x100000` when the zero-extended byte reaches the quotient.

Writing the byte increment as a distinct byte temporary before widening it is significant: MSVC 4.2 then reproduces the reference's `dl`/`ebx` zero-extension, store order, signed comparison, and branch layout. The pinned `/O2 /MT` probe was linked without CRT. The strict unmasked comparison in [the report](object-threshold-update-byteexact-report.json) matched all 79 reference bytes. Complete object identity, historical naming, translation-unit boundaries, and final link order remain unverified.

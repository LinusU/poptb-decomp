# EH derived constructor (1 function, 76 bytes)

Status: **raw byte-exact** for the full range, direct caller evidence.

- `Op159D50` (`Obj159::Obj159`) at `0x00159d50` (76 bytes, 2 refs) — derived-class constructor: implicit base invocation of the solved `Obj14e` ctor (no ecx reload — the incoming this passes straight through), vtable store from the image_data immediate `0x5930f8`, single field zero. Genuine C++ inheritance reproduces the byte pattern exactly, including the `mov eax,esi` return-this placement before the epilogue. Second member of the EH constructor hierarchy — siblings at `0x155200`/`0x1563b0`/`0x1597b0` decode similarly.

Reconstruction notes: ordinary C++ in [`eh_derived_constructor.cpp`](../src/reconstructed/eh_derived_constructor.cpp); no assembly. See [the range manifest](eh-derived-constructor-ranges.json) and [the strict report](eh-derived-constructor-byteexact-report.json). Historical naming and ownership remain unverified.

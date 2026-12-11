# EH base constructor (1 function, 82 bytes)

Status: **raw byte-exact** for the full range, direct caller evidence.

- `Op14E1A0` (`Obj14e::Obj14e`) at `0x0014e1a0` (82 bytes, 5 refs) — EH-protected base constructor: embedded member at +8 constructed through the solved `0x12bd70`, vtable store from the image_data immediate `0x591d90`, field zeroing with the trailing store interleaved into the SEH epilogue by MSVC's scheduler — all reproduced byte-naturally by genuine C++ construction with `/GX`. Harness notes: the MSVC 4.2 linker garbage-collects unreferenced objects (`/OPT:REF` behavior) — constructors can't be address-taken, so a harness global object `Obj14e g14e;` keeps the ctor in the link; compile pieces must be freshly compiled after harness edits or stale objects produce confusing absences.

Reconstruction notes: ordinary C++ in [`eh_base_constructor.cpp`](../src/reconstructed/eh_base_constructor.cpp); no assembly. See [the range manifest](eh-base-constructor-ranges.json) and [the strict report](eh-base-constructor-byteexact-report.json). Historical naming and ownership remain unverified.

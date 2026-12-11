# EH wide constructor (1 function, 79 bytes)

Status: **raw byte-exact** for the full range, direct caller evidence.

- `Op16EBE0` (`Obj16eb::Obj16eb`) at `0x0016ebe0` (79 bytes, 1 ref) — wide derived constructor: implicit base invocation through the solved `0x171130` (no ecx reload — genuine inheritance, verified against the embedded-member form which emits a spurious `lea ecx,[ecx+0x30]`), vtable store from the image_data immediate `0x593ea8`, zero fields at +0x30 and +0x24 with the second interleaved into the SEH epilogue. Fourth member of the EH constructor family; the derived-struct layout (nine-int base, fields at exact offsets) reproduces byte-perfectly on the first compile.

Reconstruction notes: ordinary C++ in [`eh_wide_constructor.cpp`](../src/reconstructed/eh_wide_constructor.cpp); no assembly. See [the range manifest](eh-wide-constructor-ranges.json) and [the strict report](eh-wide-constructor-byteexact-report.json). Historical naming and ownership remain unverified.

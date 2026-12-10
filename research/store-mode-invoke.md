# Store mode and conditional invoke

Status: **raw byte-exact**, 29/29 bytes at `0x0000d120`. Names are descriptive.

`StoreModeAndInvoke` copies byte `+0x24` of its object argument to byte `0x0089569b`. If its second argument is nonzero, it invokes the operation at `0x0000d140` with argument zero. A direct-call scan found no direct callers, so the entry may be indirect or unreferenced startup/support code; the aligned entry and padding boundary are recorded as location evidence.

The reconstruction is [`store_mode_invoke.cpp`](../src/reconstructed/store_mode_invoke.cpp), ordinary C++ with no assembly. The extern image-data array represents the original data section base, causing MSVC 4.2 to emit the reference's direct absolute byte store. The downstream stub naturally lands at the next aligned boundary, reproducing the short forward-call displacement. The strict unmasked comparison in [the report](store-mode-invoke-byteexact-report.json) has zero unmatched bytes, with the mapping in [the range manifest](store-mode-invoke-ranges.json). Historical naming, object layout, translation-unit membership, and final link order remain unverified.

# Pixel stride calculation

Status: **raw byte-exact**, 24/24 bytes. The entry VA `0x0014d510` is embedded at `.rdata` RVA `0x00191af8`. Names are descriptive; no historical ownership is claimed.

`CalculateStride` multiplies the byte at object field `+0x73` by the 16-bit word at `+0x74` and doubles the product when the byte is three. The natural packed-field implementation reproduces MSVC 4.2 exactly.

The reconstruction is [`pixel_stride_calculation.c`](../src/reconstructed/pixel_stride_calculation.c), ordinary C++ with no assembly. The strict unmasked comparison in [the report](pixel-stride-calculation-byteexact-report.json) has zero unmatched bytes. Historical names, exact structure ownership, translation-unit membership, and final link order remain unverified.

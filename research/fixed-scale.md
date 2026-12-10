# Fixed-point half-width scale

Status: **raw byte-exact**, 43/43 bytes at `0x0004a210`. The name is descriptive; no historical ownership is claimed.

`ScaleByHalfWidth` sign-extends word `0x89c6d1` twice, multiplies it by the dword argument, truncates half of the word to a signed word, adds that rounding term, and divides the sum by `0x10000` with MSVC 4.2's signed-power-of-two adjustment sequence. This is consistent with a fixed-point scale by the width plus a half-width rounding term. A direct-call scan found 63 callers, beginning at RVA `0x00030dfd`.

The reconstruction is [`fixed_scale.cpp`](../src/reconstructed/fixed_scale.cpp), ordinary C++ with no assembly. Volatile-qualified word reads preserve the reference's two independent sign-extended loads and compact `ecx`/`eax` allocation; the emitted arithmetic is ordinary signed integer arithmetic. Harness-controlled data placement places `dta_58f150` at virtual address `0x58f150`, so the global word operand encodes its original absolute address.

The linked map places `ScaleByHalfWidth` at candidate RVA `0x00001000`. The strict unmasked comparison in [the report](fixed-scale-byteexact-report.json) has zero unmatched bytes, with the mapping in [the range manifest](fixed-scale-ranges.json). Historical naming, scaling-unit ownership, translation-unit membership, and final whole-image link order remain unverified.

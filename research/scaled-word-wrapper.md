# Scaled word wrapper

Status: **raw byte-exact**, 35/35 bytes at `0x000c2e00`. The object and operation names are descriptive; no historical ownership is claimed.

`ComputeScaledWord` invokes the operation at `0x000c2e30` with its object argument, object byte `+0x2f` as a character argument, and its second dword argument. It divides the result by `0x200` using MSVC 4.2's signed-power-of-two adjustment sequence. A direct-call scan found three callers at RVAs `0x000c79d5`, `0x000d14b1`, and `0x000f307f`.

The reconstruction is [`scaled_word_wrapper.cpp`](../src/reconstructed/scaled_word_wrapper.cpp), ordinary C++ with no assembly. Modeling the middle helper argument as `char` is required: a wider integer type makes MSVC zero the register before the byte load, while the reference uses only `cl`. The 35-byte wrapper naturally ends before the next 16-byte object boundary, so the linked empty helper lands exactly `0x30` bytes after the wrapper without filler. That helper stub is layout scaffolding only and is not counted as reconstructed logic.

The linked map places `ComputeScaledWord` at candidate RVA `0x00001000` and `ComputeScalingValue` at candidate RVA `0x00001030`. The strict unmasked comparison in [the report](scaled-word-wrapper-byteexact-report.json) covers only the reconstructed wrapper and has zero unmatched bytes, with the mapping in [the range manifest](scaled-word-wrapper-ranges.json). Historical naming, helper semantics, object ownership, translation-unit membership, and final whole-image link order remain unverified.

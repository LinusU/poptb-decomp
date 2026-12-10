# High-nibble adjustments

Status: **raw byte-exact**, 126/126 bytes across two functions. The names are descriptive; no historical ownership is claimed.

- `IncrementHighNibble` at `0x000c2aa0` increments the high nibble in the same stride-56 record byte family, clamps it to 15, preserves the low nibble with a separate compound assignment, and combines the adjusted high nibble. A direct-call scan found one caller at RVA `0x000fb143`.
- `DecrementHighNibble` at `0x000c2a50` performs the corresponding decrement only when the existing high nibble is nonzero. A direct-call scan found two callers, beginning at RVA `0x0003fd55`.

The reconstructions are [`high_nibble_adjustments.cpp`](../src/reconstructed/high_nibble_adjustments.cpp) and [`high_nibble_decrement.cpp`](../src/reconstructed/high_nibble_decrement.cpp), ordinary C++ with no assembly. Byte-sized locals reproduce MSVC 4.2's `shl` low-register forms, while the separate compound assignments preserve the intermediate byte stores. The decrement is intentionally kept in its own translation unit: MSVC 4.2's register allocation is translation-unit-sensitive, and the separate unit reproduces the reference's early zeroed `edx` high-value allocation exactly. Separate translation-unit placement is build evidence only; historical translation-unit membership remains unverified.

The strict unmasked comparison in [the report](high-nibble-adjustments-byteexact-report.json) has zero unmatched bytes, with the mapping in [the range manifest](high-nibble-adjustments-ranges.json). Historical naming, table ownership, and final link order remain unverified.

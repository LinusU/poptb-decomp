# FUNC-0009A2F0 · BeginCellRing reference check

The GOG Direct3D target passed the full executable SHA-256 and PE identity checks. Capstone followed fallthrough and all 11 direct branches from RVA `0x0009a2f0`. The 76 reachable instructions account for every byte in the half-open interval `[0x0009a2f0, 0x0009a3e4)` exactly once. There are no calls or indirect branches. LLVM objdump independently shows the return at VA `0x0049a3e3`, followed by twelve `INT3` padding bytes up to the next function. The [pilot notes](pilot-001.md) record the caller and observed argument widths.

| Reference property | Value |
|---|---|
| Code size | 244 bytes |
| Raw range SHA-256 | `8844a152401ba49e9a7381bc732ad30e73247b3aea5d75d8d509753f40af99ae` |
| PE HIGHLOW operand RVAs | `0x0009a2fe`, `0x0009a398`, `0x0009a3a2`, `0x0009a3ad`, `0x0009a3ca` |

The five address operands are inside the raw comparison interval. A candidate linked with different target addresses can differ at those operands even if its instruction selection agrees. Keep those bytes in the strict check.

## Comparison status

Running `tools.compare_image_ranges` in strict mode with the `BeginCellRing` row from the pilot manifest returned exit code **2**, status `not_compared`, and **244 unresolved reference bytes**. This checkout has no independently built candidate for the routine. Once a candidate PE and its linked function extent are available, follow the [function workflow](../docs/functions.md) to compare the complete intervals.

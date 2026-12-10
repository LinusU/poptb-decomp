# Doubled global initialization

Status: **raw byte-exact**, 32/32 bytes at `0x0004b070`. The name is descriptive; no historical ownership is claimed.

`InitializeDoubledGlobal` runs only when the dword at `0x68b69d` is zero. It zeroes the dword at `0x68c6b7`, doubles the dword at `0x5ca850`, and stores that result at `0x68c6b3`. A direct-call scan found one caller at RVA `0x000aa589`.

The reconstruction is [`doubled_global_initialization.cpp`](../src/reconstructed/doubled_global_initialization.cpp), ordinary C++ with no assembly. The natural conditional expression reproduces MSVC 4.2's exact comparison, branch, memory operation order, and doubling form. Harness-controlled spanning-array placement gives the memory operands their reference absolute addresses and is harness evidence only.

The strict unmasked comparison in [the report](doubled-global-initialization-byteexact-report.json) has zero unmatched bytes, with the mapping in [the range manifest](doubled-global-initialization-ranges.json). Historical naming, ownership of the globals, translation-unit membership, and final link order remain unverified.

# Error mode mapping

Status: **raw byte-exact**, 44/44 bytes at `0x00164590`. Names are descriptive.

`MapErrorMode` maps mode `1` to error value `0x21` and modes `2` through `3` to error value `0x22` through the error-number address operation at `0x0015e880`. Other modes are ignored. A direct-call scan found 4 callers, beginning at RVA `0x00163e84`.

The reconstruction is [`error_mode_map.cpp`](../src/reconstructed/error_mode_map.cpp), ordinary C++ with no assembly. A signed switch reproduces MSVC 4.2's exact signed range tests and case layout. Harness-only filler reproduces the backward call displacement; filler and the downstream stub are layout scaffolding only. The strict unmasked comparison in [the report](error-mode-map-byteexact-report.json) has zero unmatched bytes, with the mapping in [the range manifest](error-mode-map-ranges.json). Historical naming, CRT association, translation-unit membership, and final link order remain unverified.

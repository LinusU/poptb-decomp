# Circular word delta

Status: **raw byte-exact**, 53/53 bytes. The name is descriptive; no historical symbol is claimed.

`CircularWordDelta` uses the observed two-argument cdecl ABI. It masks both inputs to 16 bits, subtracts the second from the first, and returns the signed shortest delta on a 65536-value circular word range. The reconstruction preserves the source-level branch assignments that produce MSVC 4.2's redundant negative-path copy.

The pinned MSVC 4.2 `/O2 /MT` probe was linked without CRT. The strict unmasked comparison in [the report](circular-word-delta-byteexact-report.json) matched all 53 reference bytes. Historical naming, translation-unit boundaries, and final link order remain unverified.

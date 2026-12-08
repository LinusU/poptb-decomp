# Bounded length operations

Status: **raw byte-exact**, 147/147 bytes across three functions. Names are descriptive; no historical symbols are claimed.

The family contains:

- `BoundedWordLength` at RVA `0x00164af0`, which scans at most `limit` 16-bit words and returns the terminator index or `limit`;
- `BoundedByteLength` at RVA `0x00164d60`, which scans at most `limit` bytes and returns the terminator index or `limit`;
- `BoundedWordLengthInclusive` at RVA `0x0016b750`, which returns one past the terminator index when a terminator is found inside the limit and otherwise returns `limit`.

The byte and non-inclusive word versions use the post-decrement form `remaining--!=0` in the scan condition. The inclusive version uses separate decrement and cursor-advance statements. For the byte version, the register allocation depends on declaring the saved start before the remaining count and the cursor. All three functions are sensitive to translation-unit context: the exact probe keeps the implementations in the order inclusive, byte, non-inclusive. This is recorded as compiler evidence, not as final source-file or link-order evidence.

The reconstruction in `src/reconstructed/bounded_length_operations.c` is ordinary C with no assembly. The pinned MSVC 4.2 `/O2 /MT` candidate is exact in [the report](bounded-length-operations-byteexact-report.json). Historical names, exact integer typedefs, translation-unit boundaries, and final link order remain unverified.

# Conditional byte override store

Status: **raw byte-exact**, 55/55 bytes at `0x00042b00`. The name is descriptive; no historical ownership is claimed.

`StoreByteOverrides` accepts four small values. Each of the first three bytes is copied to the adjacent global bytes at `0x88f000` through `0x88f002` only when nonzero. The fourth signed word is stored as a byte at `0x88f003` only when nonnegative, so negative sentinel values leave the existing byte unchanged. A direct-call scan found two callers, beginning at RVA `0x000a527f`.

The reconstruction is [`byte_override_store.cpp`](../src/reconstructed/byte_override_store.cpp), ordinary C++ with no assembly. The strict unmasked comparison in [the report](byte-override-store-byteexact-report.json) has zero unmatched bytes, with the mapping in [the range manifest](byte-override-store-ranges.json). Harness-controlled data placement places the global bytes at their original addresses; historical naming, data ownership, and final link order remain unverified.

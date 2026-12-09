# Stream and reset operations

Status: **raw byte-exact**, 92/92 bytes. Names are descriptive; no historical ownership is claimed.

`ReadVirtualStream` caps the requested amount at the remaining count, conditionally invokes virtual slot `+0x04` on the input object, advances the position by the returned byte count, and returns that count. Its entry VA is embedded at `.rdata` RVA `0x00193a5c`. `ResetInnerObject` requires the inner object at `+0x20`, moves field `+0x14` to `+0x2c`, clears `+0x14`, invokes inner virtual slot `+0x00` with fields `+0x04` and `+0x28`, and returns whether `+0x14` is at least one. Its entry VA is embedded at `.rdata` RVAs `0x0019456c` and `0x001945e4`.

The reconstruction is [`stream_reset_operations.c`](../src/reconstructed/stream_reset_operations.c), ordinary C++ with no assembly. Direct virtual dispatch reproduces the exact receiver reloads and argument schedule. The strict unmasked comparison in [the report](stream-reset-operations-byteexact-report.json) has zero unmatched bytes. Historical names, object ownership, translation-unit membership, and final link order remain unverified.

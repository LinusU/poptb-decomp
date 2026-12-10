# Clamped high-nibble update

Status: **raw byte-exact**, 53/53 bytes at `0x000c2b00`. The name is descriptive; no historical ownership is claimed.

`SetClampedHighNibble` clamps the third argument to a signed maximum of 15, shifts the resulting byte into the high nibble, computes the same stride-56 record address used by the neighboring low-nibble operation, preserves the target byte's low nibble with a separate compound assignment, and combines the new high nibble. A direct-call scan found one caller at RVA `0x0001c5cc`.

The reconstruction is [`clamped_high_nibble_update.cpp`](../src/reconstructed/clamped_high_nibble_update.cpp), ordinary C++ with no assembly. Holding the clamped value in a byte-sized local before shifting reproduces MSVC 4.2's exact `shl cl,4` form and schedule; the separate compound assignments preserve the reference's intermediate byte store.

The strict unmasked comparison in [the report](clamped-high-nibble-update-byteexact-report.json) has zero unmatched bytes, with the mapping in [the range manifest](clamped-high-nibble-update-ranges.json). Historical naming, table ownership, translation-unit membership, and final link order remain unverified.

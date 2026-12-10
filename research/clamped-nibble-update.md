# Clamped low-nibble update

Status: **raw byte-exact**, 50/50 bytes at `0x000c2b60`. The name is descriptive; no historical ownership is claimed.

`UpdateClampedLowNibble` clamps the third argument to a signed maximum of 15, computes a stride-56 record address from the first two arguments and base `0x96071e`, clears the target byte's low nibble with a separate compound assignment, and then combines the clamped value into that byte. The separate source-level compound assignments are significant: MSVC 4.2 preserves the reference's intermediate byte store. A direct-call scan found seven callers, beginning at RVA `0x0001af0f`.

The reconstruction is [`clamped_nibble_update.cpp`](../src/reconstructed/clamped_nibble_update.cpp), ordinary C++ with no assembly. The natural `index * 56` expression reproduces MSVC 4.2's exact `8*x-x` and scale-8 address calculation. Harness-controlled spanning-array placement is present for consistency but does not affect the immediate base expression in the compared body.

The strict unmasked comparison in [the report](clamped-nibble-update-byteexact-report.json) has zero unmatched bytes, with the mapping in [the range manifest](clamped-nibble-update-ranges.json). Historical naming, table ownership, translation-unit membership, and final link order remain unverified.

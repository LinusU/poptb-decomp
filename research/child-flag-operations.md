# Child and flag operations

Status: **raw byte-exact**, 112/112 bytes. Names are descriptive; no historical ownership is claimed.

`ReplaceChild18` conditionally notifies the replacement object through virtual slot `+0x18` with the old child, then stores the replacement at `+0x04`. `ReplaceChild2c` is the corresponding virtual slot `+0x2c` form. Their entry VAs are embedded at multiple `.rdata` locations beginning at RVAs `0x00191da8` and `0x00192d64`. `CopyFlaggedFields` copies input dwords `+0x00` and `+0x04` to output fields `+0x2c` and `+0x30` when input flag byte bits `0x80` and `0x08` are set. Its entry VA is embedded repeatedly in `.rdata`, beginning at RVA `0x001946e8`.

The reconstruction is [`child_flag_operations.c`](../src/reconstructed/child_flag_operations.c), ordinary C++ with no assembly. Direct virtual dispatch reproduces the exact receiver reloads and shared replacement epilogues. The strict unmasked comparison in [the report](child-flag-operations-byteexact-report.json) has zero unmatched bytes. Historical names, object ownership, translation-unit membership, and final link order remain unverified.

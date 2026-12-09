# Device information query

Status: **raw byte-exact**, 106/106 bytes. The entry VA `0x000e4ed0` is embedded at `.rdata` RVA `0x0018f860`. Names are descriptive; no historical ownership is claimed.

`GetDeviceInfo` clears the trailing 100 bytes of a 116-byte stack device-information record, sets the nested size field to 100, invokes external slot `0xd0c8e0` with object fields `+0x30` and `+0x34`, then clears one linked node or sets a fallback byte flag depending on object fields `+0x60` and `+0x5c`.

The reconstruction is [`device_info_query.c`](../src/reconstructed/device_info_query.c), ordinary C++ with no assembly. The strict unmasked comparison in [the report](device-info-query-byteexact-report.json) has zero unmatched bytes. Historical names, exact structure ownership, translation-unit membership, and final link order remain unverified.

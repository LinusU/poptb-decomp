# Empty device stubs

Status: **raw byte-exact**, 7/7 bytes across three methods. Names are descriptive; no historical ownership is claimed.

- `Empty8` is an empty two-argument thiscall-shaped method. Its entry VA is embedded at `.rdata` RVA `0x00193f6c`.
- `Empty4` is an empty one-argument thiscall-shaped method. Its entry VA is embedded at `.rdata` RVAs `0x00193f70` and `0x00194008`.
- `Empty0` is an empty zero-argument method. Its entry VA is embedded at `.rdata` RVA `0x001940f4`.

The reconstruction is [`empty_device_stubs.c`](../src/reconstructed/empty_device_stubs.c), ordinary C++ with no assembly. The strict unmasked comparison in [the report](empty-device-stubs-byteexact-report.json) has zero unmatched bytes. Historical names, class ownership, translation-unit membership, and final link order remain unverified.

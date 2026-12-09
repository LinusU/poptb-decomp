# Duplicate device stubs

Status: **raw byte-exact**, 28/28 bytes across five methods. Names are descriptive; no historical ownership is claimed.

- `Empty8A` and `Empty8B` are duplicate empty two-argument thiscall-shaped methods. Their entry VAs are embedded at `.rdata` RVAs `0x00193e78` and `0x00193e7c`.
- `Error4A` and `Error4B` are duplicate one-argument methods returning `-1`. Their entry VAs are embedded at `.rdata` RVA pairs `0x00193ec8`/`0x00193ff0` and `0x00193ecc`/`0x00193ff4`.
- `Error0` is a zero-argument method returning `-1`. Its entry VA is embedded at `.rdata` RVAs `0x00193ed4` and `0x00193ffc`.

The reconstruction is [`duplicate_device_stubs.c`](../src/reconstructed/duplicate_device_stubs.c), ordinary C++ with no assembly. The strict unmasked comparison in [the report](duplicate-device-stubs-byteexact-report.json) has zero unmatched bytes. Historical names, class ownership, translation-unit membership, and final link order remain unverified.

# Secondary device stubs

Status: **raw byte-exact**, 132/132 bytes across seventeen methods. Names are descriptive; no historical ownership is claimed.

This batch covers the secondary-vtable leaf entries from `0x00171240` through `0x00171340`: empty zero- and two-argument methods, a one-argument zero-result method, and error methods returning `-1` with zero through six stack arguments. Their entry VAs occur in the consecutive secondary vtable run from `.rdata` RVA `0x00193fd8` through `0x00194058`, interleaved with already reconstructed shared implementations.

The reconstruction is [`secondary_device_stubs.c`](../src/reconstructed/secondary_device_stubs.c), ordinary C++ with no assembly. The strict unmasked comparison in [the report](secondary-device-stubs-byteexact-report.json) has zero unmatched bytes. Historical names, exact interface ownership, translation-unit membership, and final link order remain unverified.

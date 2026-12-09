# Device interface leaf methods

Status: **raw byte-exact**, 147/147 bytes across twenty-one methods. Names are descriptive; no historical ownership is claimed.

This batch covers the small vtable entries from `0x0016f210` through `0x0016f350`: field getters at object offsets `+0x04` and `+0x30`, OR/AND-NOT updates of the flags field at `+0x08`, empty one- and two-argument methods, a zero-result method, and repeated error methods returning `-1` with zero through four stack arguments. Every entry is supported by one or more embedded entry pointers in `.rdata`; for example `Error0A` appears at `.rdata` RVAs `0x00193ed8` and `0x00194000`, `GetField4` at `0x00193ee8`, `0x00193f78`, and `0x00194010`, and the later entries occupy the consecutive vtable run through `0x00193f30`.

The reconstruction is [`device_interface_leaf_methods.c`](../src/reconstructed/device_interface_leaf_methods.c), ordinary C++ with no assembly. The strict unmasked comparison in [the report](device-interface-leaf-methods-byteexact-report.json) has zero unmatched bytes. Historical names, exact interface ownership, translation-unit membership, and final link order remain unverified.

# Small guarded virtual forwarders

Status: **raw byte-exact**, 129/129 bytes. Names are descriptive; no historical class or method ownership is claimed.

This adjacent family forwards through the inner object at outer `+0x04`. The first three entries return `-1` when that object is null and otherwise forward two arguments to inner virtual slots `+0x04`, `+0x08`, and `+0x0c`. The final two entries use the same guard but tail-jump to no-argument virtual slots `+0x10` and `+0x14`. Every entry has four exact entry pointers in vtable-like `.rdata` tables, beginning at RVA `0x00191670`.

The reconstruction is [`small_guarded_virtual_forwarders.c`](../src/reconstructed/small_guarded_virtual_forwarders.c), ordinary C++ with no assembly. Direct virtual dispatch reproduces the reference receiver reload, argument ordering, and tail-jump forms exactly. The strict unmasked comparison in [the report](small-guarded-virtual-forwarders-byteexact-report.json) has zero unmatched bytes. Historical names, class layouts, translation-unit membership, and final link order remain unverified.

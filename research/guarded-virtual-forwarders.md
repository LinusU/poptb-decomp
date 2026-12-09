# Guarded virtual forwarders

Status: **raw byte-exact**, 294/294 bytes across ten entries. Names are descriptive; no historical class or method ownership is claimed.

This adjacent family forwards calls through the inner object at outer `+0x04`. Most entries return `-1` when the inner object is null; otherwise they forward one to four stack arguments to a fixed inner virtual slot. The covered slots are `+0x04`, `+0x08`, `+0x0c`, `+0x10`, `+0x14`, `+0x1c`, `+0x20`, `+0x24`, and `+0x28`. The `+0x18` entry instead returns zero for a null inner object and tail-jumps to the virtual slot when present.

Every entry is embedded in three vtable-like `.rdata` locations. The first repeated table starts at RVA `0x00191ba4`, the second at `0x00191bd4`, and the third at `0x00191dbc`.

The reconstruction is [`guarded_virtual_forwarders.c`](../src/reconstructed/guarded_virtual_forwarders.c), ordinary C++ with no assembly. Direct virtual dispatch reproduces the reference receiver reload and argument ordering exactly. The strict unmasked comparison in [the report](guarded-virtual-forwarders-byteexact-report.json) has zero unmatched bytes. Historical names, class layouts, translation-unit membership, and final link order remain unverified.

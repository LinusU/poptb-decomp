# Guarded byte marker

Status: **raw byte-exact**, 61/61 bytes. The entry VA `0x00174dd0` is embedded at `.rdata` RVA `0x001942f8`. Names are descriptive; no historical ownership is claimed.

`MarkBytes` validates object field `+0x0c` and the linked node's unsigned capacity at `+0x1c`, invokes virtual slot `+0x30` with the third argument, and on success sets bit `0x40` at byte `+0x1b` of the object referenced by the first argument. Invalid input and virtual-call failure return `-1`.

The reconstruction is [`guarded_byte_marker.c`](../src/reconstructed/guarded_byte_marker.c), ordinary C++ with no assembly. Writing the validation directly against the node field, rather than through a local pointer variable, reproduces MSVC 4.2's reference register allocation exactly. The strict unmasked comparison in [the report](guarded-byte-marker-byteexact-report.json) has zero unmatched bytes. Historical names, exact class ownership, translation-unit membership, and final link order remain unverified.

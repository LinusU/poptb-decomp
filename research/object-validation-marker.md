# Object validation marker

Status: **raw byte-exact**, 59/59 bytes. The name is descriptive; no historical class or method ownership is claimed.

`ValidateAndMark` requires the child object at outer offset `+0x0c` to be present and its dword at `+0x1c` to be at least the requested position, then invokes the outer object's virtual slot `+0x30` with the flag argument. If validation succeeds, it sets bit `0x40` in byte `+0x1b` of the object obtained by dereferencing the first argument. Its entry VA is embedded at `.rdata` RVA `0x001942f8`.

The reconstruction is [`object_validation_marker.c`](../src/reconstructed/object_validation_marker.c), ordinary C++ with no assembly. The shared outer failure path reproduces the reference's branch layout, while direct virtual dispatch reproduces the receiver reload exactly. The strict unmasked comparison in [the report](object-validation-marker-byteexact-report.json) has zero unmatched bytes. Historical names, child ownership, translation-unit membership, and final link order remain unverified.

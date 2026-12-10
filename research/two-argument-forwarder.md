# Two-argument forwarder

Status: **raw byte-exact**, 24/24 bytes at `0x0002fd60`. The class and method names are descriptive; no historical ownership is claimed.

`Forwarder::Forward` is a thiscall member wrapper accepting two dword stack arguments. It preserves its receiver in `esi`, forwards both arguments and the original `ecx` receiver to the operation at `0x0002fd80`, returns the receiver in `eax`, and uses `ret 8`. A direct-call scan found one caller at RVA `0x00088188`.

The reconstruction is [`two_argument_forwarder.cpp`](../src/reconstructed/two_argument_forwarder.cpp), ordinary C++ with no assembly. MSVC 4.2 naturally reproduces the receiver preservation, argument reload order, thiscall cleanup and forward displacement. The linked empty implementation of `Forwarder::Inner` is layout scaffolding only; because the 24-byte wrapper ends exactly at the next 16-byte object boundary, no filler was needed to place the target `0x20` bytes after the wrapper.

The linked map places `Forwarder::Forward` at candidate RVA `0x00001000` and `Forwarder::Inner` at candidate RVA `0x00001020`. The strict unmasked comparison in [the report](two-argument-forwarder-byteexact-report.json) covers only the reconstructed 24-byte wrapper and has zero unmatched bytes, with the mapping in [the range manifest](two-argument-forwarder-ranges.json). Historical class naming, inner semantics, translation-unit membership, and final whole-image link order remain unverified.

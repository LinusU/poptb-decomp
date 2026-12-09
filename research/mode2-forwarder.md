# Mode-2 forwarder

Status: **raw byte-exact**, 11/11 bytes. The names are descriptive; no historical ownership is claimed.

`InvokeMode2` at `0x00166dd0` pushes constant `2`, calls the downstream routine at `0x0015d870`, removes the outgoing argument, and returns. Six embedded copies of the entry VA occur beginning at `.data` RVA `0x001a2b60`, consistent with repeated method-table slots.

The reconstruction is [`mode2_forwarder.c`](../src/reconstructed/mode2_forwarder.c), ordinary C with no assembly. Harness-only padding places the downstream stub exactly `0x9560` bytes before the wrapper, reproducing the reference call displacement; the padding and empty downstream stub are layout scaffolding, not reconstructed logic.

The pinned MSVC 4.2 `/O2 /MT` candidate was linked without the CRT. The strict unmasked comparison in [the report](mode2-forwarder-byteexact-report.json) has zero unmatched bytes, with the mapping in [the range manifest](mode2-forwarder-ranges.json). Historical names, downstream semantics, translation-unit membership, and final link order remain unverified.

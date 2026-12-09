# Mode command operations

Status: **raw byte-exact**, 52/52 bytes across three functions. The names are descriptive; no historical ownership is claimed.

- `SetMode38` at `0x0004bb30` stores mode constant `0x26` in dword `0x5cae8c`, stores one in byte `0x5cd2a0`, then tail-jumps to the common operation at `0x0004b130`. A direct-call scan found nine callers, beginning at RVA `0x0001c50f`.
- `SetMode39` at `0x0004bb50` stores mode constant `0x27` and tail-jumps to the same common operation. A direct-call scan found four callers, beginning at RVA `0x00081a6a`.
- `SetMode40` at `0x0004bb60` stores mode constant `0x28` and tail-jumps to the same common operation. A direct-call scan found two callers, beginning at RVA `0x00092e4f`.

The reconstruction is [`mode_command_operations.c`](../src/reconstructed/mode_command_operations.c), ordinary C with no assembly. Harness-only padding places the downstream stub exactly `0xa00` bytes before `SetMode38`; the three reconstructed entries then have the reference’s 16-byte spacing, reproducing all three tail-jump displacements. The padding and empty downstream stub are layout scaffolding, not reconstructed logic. Controlled data placement gives the two globals their reference absolute addresses and is harness evidence only.

The pinned MSVC 4.2 `/O2 /MT` candidate was linked without the CRT. The strict unmasked comparison in [the report](mode-command-operations-byteexact-report.json) has zero unmatched bytes, with the mapping in [the range manifest](mode-command-operations-ranges.json). Historical names, downstream semantics, translation-unit membership, and final link order remain unverified.

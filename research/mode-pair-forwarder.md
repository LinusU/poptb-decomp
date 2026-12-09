# Adjacent mode-pair forwarder

Status: **raw byte-exact**, 16/16 bytes. The names are descriptive; no historical ownership is claimed.

`ForwardModePair` at `0x00169140` has one direct caller at `0x00164e1d`. It forwards its dword argument as the first argument and constant `1` as the second argument to the adjacent mode-pair routine at `0x00169150`, removes both arguments, and returns with the downstream result still in `eax`.

The reconstruction is [`mode_pair_forwarder.c`](../src/reconstructed/mode_pair_forwarder.c), ordinary C with no assembly. The downstream routine is declared but not reconstructed here. In the validation harness a reachable stub immediately follows the 16-byte wrapper, matching the reference's call displacement exactly.

The pinned MSVC 4.2 `/O2 /MT` candidate was linked without the CRT. The strict unmasked comparison in [the report](mode-pair-forwarder-byteexact-report.json) has zero unmatched bytes.

# High-call mode-pair wrapper

Status: **raw byte-exact**, 16/16 bytes. The names are descriptive; no historical ownership is claimed.

`ValidateObjectMode` at `0x0015aca0` has 162 direct callers, beginning at `0x000019b7`. It forwards its dword argument as the first argument and constant `1` as the second argument to the validation routine at `0x0015c230`, removes both arguments, and returns with the downstream result still in `eax`.

The reconstruction is [`high_call_mode_pair_wrapper.c`](../src/reconstructed/high_call_mode_pair_wrapper.c), ordinary C with no assembly. The downstream routine is declared but not reconstructed here. A harness-only padding function places the downstream stub exactly `0x1590` bytes after the wrapper, matching the reference call displacement.

The pinned MSVC 4.2 `/O2 /MT` candidate was linked without the CRT. The strict unmasked comparison in [the report](high-call-mode-pair-wrapper-byteexact-report.json) has zero unmatched bytes.

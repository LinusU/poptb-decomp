# Mode normalization wrapper

Status: **raw byte-exact**, 20/20 bytes. The name is descriptive; no historical ownership is claimed.

`NormalizeMode` at `0x0000c670` has 4 direct callers, beginning at `0x00026f21`. It reads a byte mode argument, substitutes mode `2` when the input is zero, passes the byte to the larger mode-processing routine at `0x0000c690`, and returns immediately after removing the argument.

The reconstruction is [`mode_normalization_wrapper.c`](../src/reconstructed/mode_normalization_wrapper.c), ordinary C with no assembly. The downstream routine is declared but not reconstructed here. In the validation harness a reachable stub is placed exactly `0x20` bytes after the wrapper, matching the reference's forward call displacement; reconstructing `0x0000c690` remains future work.

The pinned MSVC 4.2 `/O2 /MT` candidate was linked without the CRT. The strict unmasked comparison in [the report](mode-normalization-wrapper-byteexact-report.json) has zero unmatched bytes.

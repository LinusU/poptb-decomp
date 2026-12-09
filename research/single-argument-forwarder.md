# Single-argument forwarder

Status: **raw byte-exact**, 14/14 bytes. The names are descriptive; no historical ownership is claimed.

`ForwardSingleArgument` at `0x00015ad50` has 287 direct callers, beginning at `0x00001a24`. It forwards its single dword argument to the larger routine at `0x00015bdd0`, removes the argument, and returns. Because the downstream result remains in `eax`, it may act as a result-preserving wrapper even though the reconstruction uses a void signature.

The reconstruction is [`single_argument_forwarder.c`](../src/reconstructed/single_argument_forwarder.c), ordinary C with no assembly. The downstream routine is declared but not reconstructed here. A harness-only padding function places the downstream stub exactly `0x1080` bytes later, matching the reference call displacement.

The pinned MSVC 4.2 `/O2 /MT` candidate was linked without the CRT. The strict unmasked comparison in [the report](single-argument-forwarder-byteexact-report.json) has zero unmatched bytes.

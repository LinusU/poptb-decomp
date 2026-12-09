# Alternate single-argument wrapper

Status: **raw byte-exact**, 14/14 bytes. The names are descriptive; no historical ownership is claimed.

`ForwardSingleArgumentDuplicate` at `0x00126650` has 116 direct callers, beginning at `0x0000cf98`. Its body is operationally identical to the already reconstructed `ForwardSingleArgument` at `0x00015ad50`: it forwards its dword argument to the routine at `0x00015bdd0`, removes the argument, and returns with the downstream result still in `eax`.

The reconstruction is [`alternate_single_argument_wrapper.c`](../src/reconstructed/alternate_single_argument_wrapper.c), ordinary C with no assembly. The downstream routine is declared but not reconstructed here. Harness-only padding functions place the downstream stub exactly `0x35780` bytes after this wrapper, matching the reference call displacement; the padding is layout scaffolding, not reconstructed logic.

The first probe used the neighboring preparation routine as the target and differed in one displacement byte. Correcting the target to `0x00015bdd0` produced the strict pass. The pinned MSVC 4.2 `/O2 /MT` candidate was linked without the CRT. The strict unmasked comparison in [the report](alternate-single-argument-wrapper-byteexact-report.json) has zero unmatched bytes.

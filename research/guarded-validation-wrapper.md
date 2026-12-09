# Guarded validation wrapper

Status: **raw byte-exact**, 21/21 bytes. The names are descriptive; no historical ownership is claimed.

`ValidateObjectIfPresent` at `0x00126630` has 91 direct callers, beginning at `0x0000d059`. It returns zero when its dword argument is null and otherwise forwards the argument to the validation routine at `0x0015c210`, returning that routine's result.

The reconstruction is [`guarded_validation_wrapper.c`](../src/reconstructed/guarded_validation_wrapper.c), ordinary C with no assembly. The downstream routine is declared but not reconstructed here. Harness-only padding functions place the downstream stub exactly `0x35be0` bytes after the wrapper, matching the reference call displacement; the padding is layout scaffolding, not reconstructed logic.

The pinned MSVC 4.2 `/O2 /MT` candidate was linked without the CRT. The strict unmasked comparison in [the report](guarded-validation-wrapper-byteexact-report.json) has zero unmatched bytes.

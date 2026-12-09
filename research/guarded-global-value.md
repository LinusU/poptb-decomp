# Guarded global value getter

Status: **raw byte-exact**, 18/18 bytes. The names are descriptive; no historical ownership is claimed.

`GetGuardedGlobalValue` at `0x000b2670` has 23 direct callers, beginning at `0x0004c793`. If the dword at original VA `0x00afc2f4` is zero it returns zero; otherwise it returns the dword at original VA `0x005cdc40`.

The reconstruction is [`guarded_global_value.c`](../src/reconstructed/guarded_global_value.c), ordinary C with no assembly. Modeling both objects as extern globals makes MSVC 4.2 emit direct absolute memory operands. Harness-only initialized padding places `object_value` at VA `0x005cdc40` and `object_active` at VA `0x00afc2f4`; the padding is layout scaffolding, not reconstructed data.

The pinned MSVC 4.2 `/O2 /MT` candidate was linked without the CRT. The strict unmasked comparison in [the report](guarded-global-value-byteexact-report.json) has zero unmatched bytes.

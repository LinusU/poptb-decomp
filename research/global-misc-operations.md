# Global miscellaneous operations

Status: **raw byte-exact**, 77/77 bytes. Names are descriptive; no historical ownership is claimed.

- `CopyGlobalWord94` copies the low word of global dword `0x5aa4fc` into object word `+0x94`. Three direct calls support the entry, beginning at `0x00008c20`.
- `StoreModePresence` stores a boolean indicating whether global dword `0x5d54d0` is nonzero into object dword `+0x28`. Its entry VA is embedded at `.data` RVA `0x001d94d0`.
- `UpdateGlobalCounter` reloads global `0x5cae90`; when zero it initializes it from `0x5ca850`, writes that intermediate value, clamps it to at least 12, writes the final value back, then stores value-plus-one at `0x68c6af`. Two direct calls support the entry, beginning at `0x001042f7`.

The reconstruction is [`global_misc_operations.c`](../src/reconstructed/global_misc_operations.c), ordinary C with no assembly. The globals are modeled as volatile because the reference preserves the intermediate store in `UpdateGlobalCounter`; without that behavior MSVC correctly eliminates the redundant store. As with other direct-global reconstructions, `dta_58f150` is an implementation-layout model rather than a claim that the original source used one array. The strict unmasked comparison in [the report](global-misc-operations-byteexact-report.json) has zero unmatched bytes. Historical names, ownership, translation-unit membership, and final link order remain unverified.

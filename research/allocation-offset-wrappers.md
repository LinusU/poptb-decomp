# Allocation-offset wrappers

Status: **raw byte-exact**, 18/18 bytes across two functions. The names are descriptive; no historical ownership is claimed.

- `AllocateObjectPlusEight` at `0x00015e880` has 46 direct callers, beginning at `0x00015afb6`. It calls the object-block routine at `0x0001628c0` and returns that result advanced by 8 bytes.
- `AllocateObjectPlusTwelve` at `0x00015e890` has 21 direct callers, beginning at `0x00015e1db`. It calls the same object-block routine and returns that result advanced by 12 bytes.

The reconstruction is [`allocation_offset_wrappers.c`](../src/reconstructed/allocation_offset_wrappers.c), ordinary C with no assembly. The downstream routine is declared but not reconstructed here. Harness-only padding places the downstream stub at the two reference displacements (`0x4040` and `0x4030` bytes after the corresponding wrapper); the padding is layout scaffolding, not reconstructed logic.

The pinned MSVC 4.2 `/O2 /MT` candidates were linked without the CRT. The strict unmasked [plus-eight report](allocation-plus-eight-byteexact-report.json) and [plus-twelve report](allocation-plus-twelve-byteexact-report.json) both have zero unmatched bytes.

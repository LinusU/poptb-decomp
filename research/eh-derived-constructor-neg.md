# EH derived constructor neg-init (1 function, 79 bytes)

Status: **raw byte-exact** for the full range, direct caller evidence.

- `Op1597B0` (`Obj159b::Obj159b`) at `0x001597b0` (79 bytes, 1 ref) — sibling of [`Op159D50`](eh-derived-constructor.md) in the same hierarchy: same implicit base invocation and vtable store, but the field initializes to `-1` instead of zero — the compiler preloads `mov eax,-1` before the vtable store and reuses it for both the field store and the eh-state end store, reproduced naturally. Third member of the EH constructor hierarchy.

Reconstruction notes: ordinary C++ in [`eh_derived_constructor_neg.cpp`](../src/reconstructed/eh_derived_constructor_neg.cpp); no assembly. See [the range manifest](eh-derived-constructor-neg-ranges.json) and [the strict report](eh-derived-constructor-neg-byteexact-report.json). Historical naming and ownership remain unverified.

# Masked object state update

Status: **raw byte-exact**, 67/67 bytes.

`UpdateMaskedObjectState` at RVA `0x00002e70` copies a dword through the object state pair at `+0x68`, updates the overlapping words at `+0x68` and `+0x6a` with `(value & 0xfe00) + 0x100`, then performs the ordered byte masks at `+0x82` by storing `value & 0xf0` before storing `value & 0x0f`. The overlapping dword/word accesses are represented with a small union in `src/reconstructed/masked_object_state_update.c`; no assembly is used.

The natural MSVC 4.2 `/O2 /MT` compilation is exact without a codegen workaround. Strict evidence is in `research/masked-object-state-update-byteexact-report.json` with the candidate mapping in `research/masked-object-state-update-ranges.json`. Historical names, complete object layout, translation-unit boundary, and link order remain unclaimed.

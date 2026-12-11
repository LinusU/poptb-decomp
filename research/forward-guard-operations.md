# Forward and guard operations (3 functions, 140 bytes)

Status: **raw byte-exact** for all three ranges, direct caller evidence each.

- `Op1516c0` at `0x001516c0` (41 bytes, 32 references) — invokes two three-argument operations in sequence with the same arguments. The first target `0x14c260` is itself already reconstructed (`Dispatch14c260`) — the reconstruction graph is becoming self-referential.
- `Op151440` at `0x00151440` (57 bytes, 31 references) — guard-clause operation: returns zero when either pointer argument is null; otherwise invokes a query on the second and, when the query fails, invokes a reporting operation with the first argument and the embedded data object at `0x5e1748`.
- `Op15d870` at `0x0015d870` (42 bytes, 13 references) — when the dword at `0x5e242c` equals 1, invokes a no-argument operation; then a one-argument operation; then an indirect cdecl invoke of the function pointer at `0x5e2428` with argument `0xff` (caller-side `add esp,4` confirms cdecl).

Major reusable codegen fact: **calling through `*(FP volatile *)&image_data[x]` reproduces the memory-indirect `ff15` exactly** with no frame or prologue side effects. Without `volatile`, MSVC 4.2 folds the dereference into a direct call to the *address* `image_data+x` in most contexts (verified across cdecl/stdcall, used/discarded results). The only other observed inhibitor is an escaping local-address in the function (the batch34 cases all had `buf` arrays passed to prior callees). All future import/indirect-invoke reconstructions should use the volatile form.

Reconstruction notes: ordinary C++ in [`forward_guard_operations.cpp`](../src/reconstructed/forward_guard_operations.cpp); no assembly. See [the range manifest](forward-guard-operations-ranges.json) and [the strict report](forward-guard-operations-byteexact-report.json). Historical naming and ownership remain unverified.

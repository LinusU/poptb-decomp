# Import resolve operations (2 functions, 107 bytes)

Status: **raw byte-exact** for both ranges, direct caller evidence each.

- `Obj12a13::M` at `0x0012a130` (66 bytes) — thiscall member: when both the argument and the object field at `+0` are nonzero, invokes a six-argument stdcall import through `0xd0c58c` with an output local. Reproducing the two disjoint return-zero tails required writing the nested positive `if (p && f0)` form with an inner `return 0` and an outer `return 0` — MSVC keeps the textually separate tails unmerged.
- `Op161820` at `0x00161820` (41 bytes) — dynamic-resolve-and-invoke: stdcall import-indirect through `0xd0c68c` with the embedded string at `0x59324c` (module name), then resolve through `0xd0c660` with the string at `0x593230`, and on success invoke the resolved pointer register-indirect (`call eax`) with argument 0. The control flow is the nested-positive form where **both failure paths fall through to a shared tail-call** (`if (h) { if (r) { fp(0); return; } } Tjmp()`): the second `jz +5` jumps to the same terminal tail-jump as the first — the key decode being that `jz +5` targets the tail-jump, not the inline `ret`. The void tail position compiles to `jmp` exactly.

Reconstruction notes: ordinary C++ in [`import_resolve_operations.cpp`](../src/reconstructed/import_resolve_operations.cpp); no assembly. See [the range manifest](import-resolve-operations-ranges.json) and [the strict report](import-resolve-operations-byteexact-report.json). Historical naming and ownership remain unverified.

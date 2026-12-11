# Object invoke operations (4 functions, 180 bytes)

Status: **raw byte-exact** for all four ranges, direct caller evidence each.

- `Obj175::M` at `0x00175780` (29 bytes) — thiscall member: guards field `+0` against -1, then stdcall import-invoke through `0xd0c91c` with `(field0, this+4)`; the `cmp eax,1/sbb/neg` tail is reproduced by the plain `return r==0` booleanize.
- `Obj175b::M` at `0x001757a0` (43 bytes) — sibling taking one stack argument (`ret 4`): the intermediate callee is **stdcall** — identified by the absence of caller cleanup after its call — and its result feeds the second import argument.
- `Obj175c::Release` at `0x00175560` (51 bytes) — two-field release sequence: field `+0xc` released through the stdcall import at `0xd0c934` then zeroed; field `+8` released through a cdecl operation then zeroed. The `add esp,4` landing *after* the second clear confirms MSVC's scheduling freedom across the store.
- `Op162c20` at `0x00162c20` (57 bytes) — object lifecycle initialization: create through the stdcall import at `0xd0c648` with `(0, 0x1000, 0)`, store into the global at `0xd0a880` (reproduced via the image_data absolute-store idiom), run a startup operation, and on its failure destroy through `0xd0c64c` and return 0, else return 1.

Reconstruction notes: ordinary C++ in [`object_invoke_operations.cpp`](../src/reconstructed/object_invoke_operations.cpp); no assembly. See [the range manifest](object-invoke-operations-ranges.json) and [the strict report](object-invoke-operations-byteexact-report.json). Historical naming and ownership remain unverified.

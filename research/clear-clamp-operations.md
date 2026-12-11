# Clear and clamp operations (2 functions, 81 bytes)

Status: **raw byte-exact** for both ranges, direct caller evidence each.

- `Obj127::Clear` at `0x00127320` (42 bytes) — thiscall member: when field `+4` is nonzero, invokes an operation on it, then zeroes fields `+4` and `+8`; field `+8` is zeroed again unconditionally — the double zero store is reproduced by writing it exactly that way in the source (once inside the branch, once after).
- `Clamp63750` at `0x00063750` (39 bytes) — passes the word fields `+0`/`+2` to an operation whose parameters are typed `short` (reproducing the partial-register word pushes), sign-truncates the result, and raises field `+4` to it when the field is smaller. Key codegen fact: reproducing the `movsx eax,ax`/`movsx ecx,word`/`cmp` sequence requires materializing both sides as **int locals** — direct short comparisons demote back to a word memory compare (verified negative).

Reconstruction notes: ordinary C++ in [`clear_clamp_operations.cpp`](../src/reconstructed/clear_clamp_operations.cpp); no assembly. See [the range manifest](clear-clamp-operations-ranges.json) and [the strict report](clear-clamp-operations-byteexact-report.json). Historical naming and ownership remain unverified.

# Init and table operations batch (5 functions, 160 bytes)

Status: **raw byte-exact** for all five ranges, direct caller evidence each, aligned and `int3`-delimited.

- `Init29c` at `0x00029c00` (30 bytes) — two argument-free initializers (one backward) then a configure of the global object pointer at `0x59df0c` with size `0xc8000`.
- `InitPair58b` at `0x00058b00` (30 bytes) — fills a two-word local pair with `0x64`/`0x64` and passes its address to an initializer. The `add esp,0xc` cleanup covers both the 8-byte frame and the pushed argument, identifying the callee as cdecl.
- `Op176` at `0x00176140` (32 bytes) — `thiscall` member: when field `+0x10` is non-null, invokes the stdcall import at `0xd0c8f8` with the field and the result of a stdcall three-argument backward helper `(0xb0,0x7b,0)`. No caller cleanup anywhere, fixing both callees as stdcall.
- `Op2cd3` at `0x0002cd30` (34 bytes) — stores `0xffff` into the word at `0x89ce7a`, runs two initializers, then tail-dispatches when bit 3 of the byte at `0x895da9` is set. Geometric finding: the tail-jump target lies 16 bytes *before* the second call target — the reference ordering had to be mirrored in the stub layout before the iteration could converge.
- `TableOp48c` at `0x00048ca0` (34 bytes) — loads the byte at object+0x2b, indexes a stride-30 table at `0x5a7848` (MSVC factorizes ×30 as ×2,×3,×5 — reproduced exactly with `#pragma pack(1)` on a 30-byte entry, since default alignment rounds the stride to 32 and MSVC emits `shl ecx,5` instead), increments field +8 of the table head, and forwards the object. Notable scheduling fact: the call argument push happens once, before the entire index computation.

Reconstruction notes: ordinary C++ in [`init_table_operations.cpp`](../src/reconstructed/init_table_operations.cpp); no assembly. See [the range manifest](init-table-operations-ranges.json) and [the strict report](init-table-operations-byteexact-report.json). Historical naming and ownership remain unverified.

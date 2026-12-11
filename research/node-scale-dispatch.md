# Node, scale, and dispatch operations (3 functions, 152 bytes)

Status: **raw byte-exact** for all three ranges, direct caller evidence each.

- `MoveNode1ba0` at `0x00001ba0` (67 bytes) — doubly-linked-list move with no calls: unlinks the node from the active list headed at `0x00890324` (next/prev fixups with a head-store when the node is first), then pushes it onto the second list headed at `0x00890328`. The straightforward pointer-chasing C form reproduces the exact reload schedule.
- `Scale4a210` at `0x0004a210` (43 bytes, 49 references) — fixed-point scaling leaf: reads a signed word from `0x0089c6d1` and returns `(w*p + w/2) / 65536` — the half-addend is rounding bias. Signed division by 65536 reproduces the `cdq/and edx,0xffff/add/sar 0x10` sequence, signed division by 2 the `cdq/sub/sar` sequence, and the `movsx eax,ax` truncation falls out of the short arithmetic exactly.
- `Dispatch116890` at `0x00116890` (42 bytes) — tests bit 2 of the byte at `0x005da074` and forwards all three arguments to one of two operations, both targets forward and close (`0x1168e0`/`0x116a00`). Two-axis filler iteration converged in two rounds.

Reconstruction notes: ordinary C++ in [`node_scale_dispatch.cpp`](../src/reconstructed/node_scale_dispatch.cpp); no assembly. See [the range manifest](node-scale-dispatch-ranges.json) and [the strict report](node-scale-dispatch-byteexact-report.json). Historical naming and ownership remain unverified.

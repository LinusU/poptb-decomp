# Bit-test dispatch operation (1 function, 42 bytes)

Status: **raw byte-exact**, direct caller evidence.

- `Dispatch116890` at `0x00116890` (42 bytes) — tests bit 2 of the byte at `0x005da074` and forwards all three arguments to one of two operations, both targets forward and close (`0x1168e0`/`0x116a00`). Two-axis filler iteration converged in two rounds.

Note: the same probe batch independently rediscovered `0x00001ba0` and `0x0004a210` byte-exact under the probe names `MoveNode1ba0`/`Scale4a210`, but both were already reconstructed in earlier sessions (`PushFreeListNode` in `free_list_push.cpp`, `ScaleByHalfWidth` in `fixed_scale.cpp`) — the `build/queue.tsv` state column is stale and must not be trusted for coverage; cross-check `config/gog-1.02-d3d/tasks.json` byteexact entries before probing. The duplicate probe evidence is not integrated here.

Reconstruction notes: ordinary C++ in [`node_scale_dispatch.cpp`](../src/reconstructed/node_scale_dispatch.cpp); no assembly. See [the range manifest](node-scale-dispatch-ranges.json) and [the strict report](node-scale-dispatch-byteexact-report.json). Historical naming and ownership remain unverified.

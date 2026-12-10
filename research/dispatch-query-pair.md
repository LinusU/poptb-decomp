# DispatchByQuery6c2 at `0x0006c2f0` (32 bytes)

Status: **raw byte-exact**, 32/32 bytes, direct caller evidence, aligned and `int3`-delimited.

Recovered behavior: the exact twin of `DispatchByQuery6c3` — queries once, then dispatches the object argument to one of two targets. Notable codegen fact: MSVC **hoists the common argument push ahead of the branch** — both tails share the already-pushed argument and the `add esp,4; ret` cleanup, which is why the naive if/else source reproduces the byte layout exactly with no restructuring. The backward target displacement `0xfffe64cd` is identical to the sibling copy's, evidence that the twins share at least one callee.

Reconstruction notes: ordinary C++ in [`dispatch_query_pair.cpp`](../src/reconstructed/dispatch_query_pair.cpp); no assembly. See [the range manifest](dispatch-query-pair-ranges.json) and [the strict report](dispatch-query-pair-byteexact-report.json). Historical naming and ownership remain unverified.

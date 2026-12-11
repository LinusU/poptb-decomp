# Object release and vector store operations (3 functions, 163 bytes)

Status: **raw byte-exact** for all three ranges, direct caller evidence each, aligned and `int3`-delimited.

- `Release296` at `0x00029680` (41 bytes) — `thiscall` member releasing field +4 and field +0 through the shared free function at `0x0015ad50`, zeroing each after its release. Both calls target the same function (displacements differ by exactly the call-site distance).
- `Store25180` at `0x00025180` (55 bytes) — `thiscall` vector operation on the same class as `Append251` (`0x00025140`): when `capacity-count==1` shifts the array down by one element with the three-argument move helper at `0x00158c80` (`data`, `data+4`, `capacity*4-4`), then stores the new element at `data[count]`. Cross-confirms the vector layout: data +0, count +4, mirror +8, capacity +0xc.
- `Release25240` at `0x00025240` (67 bytes) — `thiscall` nested-list teardown: walks the head list at +0x18 (nodes: packed, sublist pointer at +2, next at +6), draining each node's sublist (next at +0xa) through the shared free function before freeing the node itself. The unaligned offsets confirm `#pragma pack(1)` on the node types.

Harness note: the shared free-target geometry across probes was decoupled by duplicating the stub per probe and placing fillers so upstream adjustments never affect converged downstream targets — one-iteration convergence.

Reconstruction notes: ordinary C++ in [`object_release_operations.cpp`](../src/reconstructed/object_release_operations.cpp); no assembly. See [the range manifest](object-release-operations-ranges.json) and [the strict report](object-release-operations-byteexact-report.json). Historical naming and ownership remain unverified.

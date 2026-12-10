# Indexed node traversal

Status: **raw byte-exact**, 51/51 bytes at `0x0000bce0`. Names are descriptive.

`TraverseIndexedNodes` sign-extends a byte index, scales it by stride 3173, loads a node pointer from `0x0089da4d + index * 3173`, invokes the downstream operation at `0x0000bd20` for each node in the `+0x08` linked list, and returns zero. Direct-call evidence includes callers at `0x00041921` and `0x0008e2b7`.

The reconstruction is [`indexed_node_traverse.cpp`](../src/reconstructed/indexed_node_traverse.cpp), ordinary C++ with no assembly. The constant stride naturally reproduces MSVC 4.2's exact five-`lea` strength-reduction sequence, and the extern image-data array reproduces direct absolute memory addressing. The downstream stub naturally lands at the next aligned boundary. The strict unmasked comparison in [the report](indexed-node-traverse-byteexact-report.json) has zero unmatched bytes, with the mapping in [the range manifest](indexed-node-traverse-ranges.json). Historical naming, table layout, translation-unit membership, and final link order remain unverified.

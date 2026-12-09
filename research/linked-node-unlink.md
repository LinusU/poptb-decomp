# Linked node unlink

Status: **raw byte-exact**, 50/50 bytes. The name is descriptive; no historical class or list ownership is claimed.

`0x00109680` receives a node in `ecx`, clears its field `+0x54`, updates the list head at `0x5d6c00` when unlinking the head, and splices the forward/backward node links at fields `+0x04` and `+0x08`. Five direct calls support the entry: `0x00063133`, `0x00076503`, `0x000e4a75`, `0x000e4ad0`, and `0x000e4e83`.

The reconstruction is [`linked_node_unlink.c`](../src/reconstructed/linked_node_unlink.c), ordinary C with no assembly, compiled as C++ with MSVC `/TP`. C++ compilation is significant: it reproduces the reference's `cmp ecx,dword ptr [head]` operand order, while the otherwise identical C compilation chooses the inverse memory/register comparison encoding. As with other direct-global reconstructions, `dta_58f150` is an implementation-layout model rather than a claim about the original data layout.

The strict unmasked comparison in [the report](linked-node-unlink-byteexact-report.json) matches all 50 reference bytes with zero unmatched candidate bytes. Historical names, node ownership, translation-unit membership, and final link order remain unverified.

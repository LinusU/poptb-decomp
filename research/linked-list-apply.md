# Linked-list apply

Status: **raw byte-exact**, 35/35 bytes at `0x0008b450`. The node and operation names are descriptive; no historical ownership is claimed.

`ApplyToLinkedNodes` loads the linked-list head at `0x89ce6d`. For each node it invokes the operation at `0x0008b010` with the node and the wrapper's second argument, then follows node pointer `+0x00`. A direct-call scan found six callers, beginning at RVA `0x0001c5c9`.

The reconstruction is [`linked_list_apply.cpp`](../src/reconstructed/linked_list_apply.cpp), ordinary C++ with no assembly. Harness-only volatile filler places the empty `ApplyNodeValue` linkage stub exactly `0x440` bytes before the reconstructed wrapper, reproducing the backward call displacement. The filler and stub are layout scaffolding only. A separate data object keeps `dta_58f150` at virtual address `0x58f150` before later filler variables affect BSS layout.

The linked map places `ApplyNodeValue` at candidate RVA `0x00001000` and `ApplyToLinkedNodes` at candidate RVA `0x00001440`. The strict unmasked comparison in [the report](linked-list-apply-byteexact-report.json) covers only the reconstructed 35-byte wrapper and has zero unmatched bytes, with the mapping in [the range manifest](linked-list-apply-ranges.json). Historical naming, node ownership, helper semantics, translation-unit membership, and final whole-image link order remain unverified.

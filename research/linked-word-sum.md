# Linked word sum

Status: **raw byte-exact**, 66/66 bytes at `0x0001ae60`. The name is descriptive; no historical ownership is claimed.

`SumLinkedWords` scans the linked list at object field `+0x885`. For each node it uses byte index `+0x2b` to test bit zero in a stride-indexed dword table at `0x5a7270`; when set, it adds the zero-extended word at node `+0x98` to the result. A direct-call scan found one caller at RVA `0x000d600d`.

The reconstruction is [`linked_word_sum.cpp`](../src/reconstructed/linked_word_sum.cpp), ordinary C++ with no assembly. Loading the node head before initializing the total reproduces MSVC 4.2's object-in-`eax` and delayed zero-result schedule exactly. The strict unmasked comparison in [the report](linked-word-sum-byteexact-report.json) has zero unmatched bytes, with the mapping in [the range manifest](linked-word-sum-ranges.json). Historical naming, table ownership, and final link order remain unverified.

# List object operations

Status: **raw byte-exact**, 107/107 bytes across three functions. Names are descriptive; no historical symbol is claimed.

`SetObjectByteAndFlags` stores a byte at object offset `+0x70` and sets two adjacent bitfields in the unaligned word at `+0x35`. The source repeats the byte assignment; MSVC eliminates the redundant store but uses the extra dataflow edge to reproduce the reference register schedule. `FindByteInObjectLists` searches 221 linked lists for a byte at node offset `+1` and returns the unsigned byte table index, or zero when absent. `CountHighBitListBytes` counts linked nodes whose byte `+0x7a` has bit `0x80` set. `src/reconstructed/list_object_operations.c` uses readable C++ bitfields and control flow, with no assembly. The pinned MSVC 4.2 `/TP /O2 /MT` candidate is exact in [the report](list-object-operations-byteexact-report.json). Exact field semantics, names, translation unit, and final link order remain unverified.

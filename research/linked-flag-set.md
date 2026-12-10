# Linked flag set

Status: **raw byte-exact**, 45/45 bytes at `0x000d4840`. The record and operation names are descriptive; no historical ownership is claimed.

`SetLinkedFlags` sign-extends its byte mode index, uses the stride-`0xc65` record table based at `0x89d1c8`, and loads the linked-list head at record offset `+0x881`. For each node it ORs the second argument into node dword `+0x0c` and follows node pointer `+0x08`. A direct-call scan found one caller at RVA `0x0003ec10`.

The reconstruction is [`linked_flag_set.cpp`](../src/reconstructed/linked_flag_set.cpp), ordinary C++ with no assembly. Natural packed structure indexing reproduces MSVC 4.2's stride decomposition and linked-list loop exactly. Harness-controlled data placement places `dta_58f150` at virtual address `0x58f150`, so the table operand encodes its original absolute address.

The linked map places `SetLinkedFlags` at candidate RVA `0x00001000`. The strict unmasked comparison in [the report](linked-flag-set-byteexact-report.json) has zero unmatched bytes, with the mapping in [the range manifest](linked-flag-set-ranges.json). Historical naming, table ownership, record semantics, translation-unit membership, and final whole-image link order remain unverified.

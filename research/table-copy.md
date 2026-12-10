# Table copy

Status: **raw byte-exact**, 28/28 bytes at `0x000a3420`. The name is descriptive; no historical ownership is claimed.

`CopyTableStruct` copies 256 dwords from its source argument to the table at `0x98dfc0`, then stores the original source pointer in dword `0x98df50`. A direct-call scan found four callers at RVAs `0x0001112a`, `0x00029cd6`, `0x00059b3f`, and `0x000a94f6`.

The reconstruction is [`table_copy.cpp`](../src/reconstructed/table_copy.cpp), ordinary C++ with no assembly. Assigning a 256-dword structure naturally reproduces MSVC 4.2's inline `rep movsd` copy, including the preserved source pointer in `eax`. Harness-controlled data placement places `dta_58f150` at virtual address `0x58f150`, so both memory operands encode their original absolute addresses.

The linked map places `CopyTableStruct` at candidate RVA `0x00001000`. The strict unmasked comparison in [the report](table-copy-byteexact-report.json) has zero unmatched bytes, with the mapping in [the range manifest](table-copy-ranges.json). Historical naming, table ownership, source object type, translation-unit membership, and final whole-image link order remain unverified.

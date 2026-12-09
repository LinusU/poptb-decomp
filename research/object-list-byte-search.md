# Object-list byte search

Status: **raw byte-exact**, 45/45 bytes. The name is descriptive; no historical symbol is claimed.

The range is `[0x000f5240,0x000f526d)`. It uses two stack arguments and plain `ret`, while direct callers at `0x00091f19` and `0x000e6093` are each followed by `add esp,8`; this is the observed two-argument cdecl ABI. The first argument is an owner object whose list-head pointer is at `+0x885`. Each node has its key byte at `+0x2b` and its next-node pointer at `+0x8`. The scan returns the first node whose key byte equals the second argument, or zero when no node matches.

The reconstruction is [`object_list_byte_search.c`](../src/reconstructed/object_list_byte_search.c). The loop is written as the natural early-exit scan `for(node=owner->head;node&&!result;node=node->next)`. That source form is significant for MSVC 4.2: an equivalent manually rotated `if`/`do` loop emits `test edx,edx` for the first null check, while the reference and this reconstruction emit `cmp edx,eax`, using the zeroed result register as the comparison operand. The rest of the operation ordering already matched.

The pinned MSVC 4.2 `/O2 /MT` probe was compiled as C and linked without CRT. It contains no assembly blocks or linked CRT code. The strict unmasked comparison in [the report](object-list-byte-search-byteexact-report.json) matched all 45 reference bytes with zero unmatched candidate bytes. Historical naming, exact owner/node type ownership, translation-unit boundaries, and final link order remain unverified.

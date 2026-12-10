# Global list method invocations

Status: **raw byte-exact**, 94/94 bytes across two adjacent operations. The object, node and method names are descriptive; no historical ownership is claimed.

Both operations test the object pointer at `0x89ce71`, then iterate the linked list whose head is stored at `0x89ce6d`. For each node they invoke virtual-table slot byte offset `+0x10`—the fifth slot—with the receiver in `ecx` and node dword `+0x08` as the first argument.

- `InvokeGlobalMethodForNodes2` at `0x0008b480` supplies trailing arguments one and two. A direct-call scan found five callers, beginning at RVA `0x0005841a`.
- `InvokeGlobalMethodForNodes6` at `0x0008b4b0` supplies trailing arguments two and six. A direct-call scan found two callers, beginning at RVA `0x0007a237`.

The reconstruction is [`global_list_methods.cpp`](../src/reconstructed/global_list_methods.cpp), ordinary C++ with no assembly. Natural virtual dispatch reproduces the repeated global-object reloads, receiver-in-`ecx` indirect call, argument order, and callee-cleaned stack exactly. Harness-controlled data placement places `dta_58f150` at virtual address `0x58f150`, so the global operands encode their original absolute addresses.

The linked map places `InvokeGlobalMethodForNodes2` at candidate RVA `0x00001000` and `InvokeGlobalMethodForNodes6` at candidate RVA `0x00001030`. The strict unmasked comparison in [the report](global-list-methods-byteexact-report.json) has zero unmatched bytes, with the mapping in [the range manifest](global-list-methods-ranges.json). Historical naming, object/list ownership, virtual-slot meaning, translation-unit membership, and final whole-image link order remain unverified.

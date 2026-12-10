# Global method five invocation

Status: **raw byte-exact**, 32/32 bytes at `0x0008b4e0`. The object and method names are descriptive; no historical ownership is claimed.

`InvokeGlobalMethodFive` tests the object pointer at `0x89ce71`. When present, it invokes virtual-table slot byte offset `+0x10`—the fifth slot—with the receiver in `ecx` and dword arguments zero, three, and five. A direct-call scan found two callers at RVAs `0x0007a2f2` and `0x000a4650`.

The reconstruction is [`global_method_five.cpp`](../src/reconstructed/global_method_five.cpp), ordinary C++ with no assembly. Natural C++ virtual dispatch reproduces the receiver-in-`ecx` indirect call, argument order, and callee-cleaned stack exactly. Harness-controlled data placement places `dta_58f150` at virtual address `0x58f150`, so the global object operands encode their original absolute addresses.

The linked map places `InvokeGlobalMethodFive` at candidate RVA `0x00001000`. The strict unmasked comparison in [the report](global-method-five-byteexact-report.json) has zero unmatched bytes, with the mapping in [the range manifest](global-method-five-ranges.json). Historical naming, object ownership, virtual-slot meaning, translation-unit membership, and final whole-image link order remain unverified.

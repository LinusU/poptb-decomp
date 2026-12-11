# Interface test operation (1 function, 45 bytes)

Status: **raw byte-exact**, direct caller evidence.

- `Test129910` at `0x00129910` (45 bytes) — loads the interface pointer at object `+0x4c`, invokes vtable slot 24 and compares the result against the constant `0x887601c2` (in the `0x8876xxxx` DirectDraw result-code range); if equal, invokes slot 27 the same way and returns 0 only when that result is nonzero — otherwise 1. Key reusable codegen facts: the slot entries are **stdcall** function pointers invoked through a manually-indexed vtable (`typedef int (__stdcall *M)(void *); M *vt=*(M**)iface; vt[n](iface)`) — the object pointer is pushed as an ordinary stack argument with no ecx setup and no caller cleanup, unlike a C++ virtual call. The control flow is positive-nesting (`if (a==X) { if (b!=0) return 0; } return 1;`), reproducing the forward-jne/forward-je layout with the shared return-1 tail; the flattened early-return form booleanizes and inverts the block layout (verified negative).

Reconstruction notes: ordinary C++ in [`interface_test_operation.cpp`](../src/reconstructed/interface_test_operation.cpp); no assembly. See [the range manifest](interface-test-operation-ranges.json) and [the strict report](interface-test-operation-byteexact-report.json). Historical naming and ownership remain unverified.

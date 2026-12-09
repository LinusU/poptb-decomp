# Object virtual operations

Status: **raw byte-exact**, 111/111 bytes. Names are descriptive; no historical class or method ownership is claimed.

- `StoreAndInvokeVirtualPair` stores its argument at object dword `+0x04`, invokes virtual slot `+0x60`, and forwards the same argument to the returned object's virtual slot `+0x2c`. Its entry VA is embedded repeatedly in `.rdata`, beginning at RVA `0x0019445c`.
- `ResetDeviceWords` clears object words `+0x2404` and `+0x2406`, then invokes virtual slot `+0x00` of the object at `+0x440c` with the pointer at `+0x11bc` and size `0x2000`. Its entry VA is embedded at `.rdata` RVA `0x00194b78`.
- `CleanupObject` conditionally invokes virtual slot `+0x0c` on the owned object at `+0x2c`, clears that pointer, conditionally invokes its own virtual slot `+0x10`, and returns zero or one. Its entry VA is embedded at `.rdata` RVAs `0x00194574` and `0x001945ec`.

The reconstruction is [`object_virtual_operations.c`](../src/reconstructed/object_virtual_operations.c), ordinary C++ with no assembly. Direct virtual dispatch reproduces MSVC 4.2's exact receiver reloads, argument ordering, callee-save usage, and tail control flow. The strict unmasked comparison in [the report](object-virtual-operations-byteexact-report.json) has zero unmatched bytes. Historical names, class layouts, translation-unit membership, and final link order remain unverified.

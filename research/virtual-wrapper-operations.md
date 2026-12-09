# Virtual wrapper operations

Status: **raw byte-exact**, 87/87 bytes. Names are descriptive; no historical class or method ownership is claimed.

- `InvokeInner4` forwards two arguments to virtual slot `+0x04` of the inner object at outer `+0x04`, then adds the result to outer dword `+0x10`. Its entry VA is embedded at `.rdata` RVA `0x000058fc`.
- `InvokeOuter8` forwards two arguments to the outer object's own virtual slot `+0x08`, then performs the same accumulating update. Its entry VA is embedded at `.rdata` RVA `0x00005900`.
- `InvokeInnerC` forwards two arguments to inner virtual slot `+0x0c`, then stores rather than adds the result at outer `+0x10`. Its entry VA is embedded at `.rdata` RVA `0x00005904`.

The reconstruction is [`virtual_wrapper_operations.c`](../src/reconstructed/virtual_wrapper_operations.c), ordinary C++ with no assembly. Direct C++ virtual dispatch reproduces MSVC 4.2's exact receiver, argument, and update scheduling. The strict unmasked comparison in [the report](virtual-wrapper-operations-byteexact-report.json) has zero unmatched bytes. Historical names, class layouts, translation-unit membership, and final link order remain unverified.

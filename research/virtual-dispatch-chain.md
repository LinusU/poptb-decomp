# Virtual dispatch chain

Status: **raw byte-exact**, 27/27 bytes at `0x001786b0`. Names are descriptive.

`InvokeDispatchChain` clears the object dword at offset `+4`, invokes virtual slot `+0x60` on the receiver, then invokes virtual slot `+0x2c` on the returned object with the original stack argument. It uses the observed receiver-in-`ecx` convention and returns with `ret 4`. A direct-call scan found 0 callers, beginning at RVA `none`.

The reconstruction is [`virtual_dispatch_chain.cpp`](../src/reconstructed/virtual_dispatch_chain.cpp), ordinary C++ virtual dispatch with no assembly. Placeholder virtual declarations model only observed slot positions and do not claim historical class or method names. The strict unmasked comparison in [the report](virtual-dispatch-chain-byteexact-report.json) has zero unmatched bytes, with the mapping in [the range manifest](virtual-dispatch-chain-ranges.json). Historical naming, class hierarchy, semantics, translation-unit membership, and final link order remain unverified.

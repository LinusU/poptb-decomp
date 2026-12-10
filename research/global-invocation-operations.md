# Global invocation operations

Status: **raw byte-exact**, 63/63 bytes across two functions. The names are descriptive; no historical ownership is claimed.

- `InvokeGlobalMethod0` at `0x00127d10` loads the dispatch object from dword `0xd05af0` and invokes virtual slot `+0x00` with four input arguments. A direct-call scan found eight callers, beginning at RVA `0x0001e8a9`.
- `InvokeExternalPairInverted` at `0x00167680` invokes external indirect slot `0xd0c604` with two input arguments. It initializes its result to one, changes it to zero when the downstream result is nonzero, and returns the result. A direct-call scan found five callers, beginning at RVA `0x00161eb4`.

The reconstruction is [`global_invocation_operations.cpp`](../src/reconstructed/global_invocation_operations.cpp), ordinary C++ with no assembly. Ordinary virtual dispatch reproduces the receiver-in-`ecx` form in the first function. In the second, an initialized result variable reproduces MSVC 4.2's preserved-`esi` branch form rather than the compact `cmp`/`sbb` form produced by a direct conditional expression. Harness-controlled spanning-array placement reproduces reference absolute addresses and is harness evidence only.

The strict unmasked comparison in [the report](global-invocation-operations-byteexact-report.json) has zero unmatched bytes, with the mapping in [the range manifest](global-invocation-operations-ranges.json). Historical names, object ownership, translation-unit membership, and final link order remain unverified.

Two additional inverted-result operations reuse the same initialized-result formulation: `InvokeExternalPairInverted600` at `0x001676a0` (32 bytes, slot `0xd0c600`, four callers beginning at `0x001625b8`) and `InvokeExternalUnaryInverted5FC` at `0x001676c0` (26 bytes, slot `0xd0c5fc`, two callers beginning at `0x001626c5`). Their strict comparison is in [this report](inverted-external-results-byteexact-report.json).

# Call wrapper operations

Status: **raw byte-exact**, 56/56 bytes across three functions. The names are descriptive; no historical ownership is claimed.

- `InvokePreviousIndex` at `0x0007ed40` decrements its argument, forwards it to the operation at `0x00085e40`, removes the outgoing argument, and returns the downstream result. A direct-call scan found 14 callers, beginning at RVA `0x00012a02`.
- `InvokeByteResult` at `0x000f39d0` forwards its argument to the operation at `0x000df1c0` and zero-extends only the low byte of the downstream result. A direct-call scan found four callers, beginning at RVA `0x00061818`.
- `InvokeMode1AndSetFlag` at `0x000998c0` invokes the mode operation at `0x0008bc90` with argument one, sets bit `0x4000000` in dword `0x895da8`, and removes the outgoing argument. A direct-call scan found one caller at RVA `0x000c5739`.

The reconstructions are [`previous_index_invocation.c`](../src/reconstructed/previous_index_invocation.c), [`byte_result_invocation.c`](../src/reconstructed/byte_result_invocation.c), and [`mode_one_flag_operation.c`](../src/reconstructed/mode_one_flag_operation.c), ordinary C with no assembly. Harness-only padding places each downstream stub at the reference displacement. The padding and empty downstream stubs are layout scaffolding, not reconstructed logic. The mode-one harness uses controlled data placement for dword `0x895da8`; that placement is harness evidence only.

The pinned MSVC 4.2 `/O2 /MT` candidates were linked without the CRT. The strict unmasked comparisons in [the previous-index report](prev-index-byteexact-report.json), [the byte-result report](byte-result-byteexact-report.json), and [the mode-one report](mode-one-byteexact-report.json) have zero unmatched bytes, with mappings in the corresponding range manifests. Historical names, downstream semantics, translation-unit membership, and final link order remain unverified.

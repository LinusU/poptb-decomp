# AdjustPointer

Status: **raw byte-exact**, 33/33 bytes. The name is descriptive; no historical symbol is claimed.

The range is `[0x001627c0,0x001627e1)`. It uses the observed two-argument cdecl ABI. Five direct call sites — `0x001625d5`, `0x00162642`, `0x0016268f`, `0x001626e0` and `0x001626fd` — are each followed by `add esp,8`, confirming caller cleanup of two arguments. The first argument is a byte-address base. The second points to three dword adjustment fields. The result begins as base plus adjustment field zero. If signed field one is nonnegative, the function loads a dword from base plus that offset, loads another dword from the resulting pointer plus field two, adds both that dword and the signed offset to the result, and returns it. Negative field one skips both additions.

The reconstruction is [`adjust_pointer.c`](../src/reconstructed/adjust_pointer.c). MSVC 4.2 memory-operand base/index selection is translation-unit sensitive. An isolated probe emits `[esi+ecx]` for the inner byte-address load, while the reference emits the equivalent encoding `[ecx+esi]`; the bytes differ even though the effective address is the same. The small unclaimed `AddScaledIndex` predecessor reproduces the reference allocation. The linker drops that unreferenced predecessor from the probe, so it is not counted as reconstruction coverage and no neighboring implementation claim is made.

The pinned MSVC 4.2 `/O2 /MT` probe was compiled as C and linked without CRT. It contains no assembly blocks or linked CRT code. The strict unmasked comparison in [the report](adjust-pointer-byteexact-report.json) matched all 33 reference bytes with zero unmatched candidate bytes. Historical naming, adjustment-record ownership, translation-unit boundaries, and final link order remain unverified.

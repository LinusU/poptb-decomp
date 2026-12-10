# Allocation wrapper

Status: **raw byte-exact**, 20/20 bytes at `0x0015c210`. The function name is descriptive; no historical ownership or CRT source attribution is claimed.

`Allocate` loads dword `0x5e34b4`, passes it with the size argument to the allocation operation at `0x0015c230`, returns the result, and cleans both stack arguments. The downstream control flow has the shape of MSVC's allocation-with-new-handler helper, so the global is consistent with a new-handler mode, but the historical CRT name remains unverified. A direct-call scan found 60 callers, beginning at RVA `0x0001fd4d`.

The reconstruction is [`allocation_wrapper.cpp`](../src/reconstructed/allocation_wrapper.cpp), ordinary C++ with no assembly. The 20-byte wrapper naturally ends before the next 16-byte object boundary, so the empty downstream stub lands exactly `0x20` bytes later without filler; it is layout scaffolding only. Harness-controlled data placement places `dta_58f150` at virtual address `0x58f150`, so the mode operand encodes its original absolute address.

The linked map places `Allocate` at candidate RVA `0x00001000` and `AllocateWithNewHandler` at candidate RVA `0x00001020`. The strict unmasked comparison in [the report](allocation-wrapper-byteexact-report.json) covers only the reconstructed wrapper and has zero unmatched bytes, with the mapping in [the range manifest](malloc-wrapper-ranges.json). Historical naming, allocation semantics, translation-unit membership, and final whole-image link order remain unverified.

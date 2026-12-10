# Flagged operation call

Status: **raw byte-exact**, 19/19 bytes at `0x0016e460`. The object and operation names are descriptive; no historical ownership or source attribution is claimed.

`InvokeFlaggedOperation` sets bit zero of the object dword at offset `+0x10`, invokes the two-argument object operation at `0x0016e480` with the original argument and mode one, and uses the observed `thiscall` receiver-in-`ecx` convention with one caller-owned stack argument. A direct-call scan found one caller at RVA `0x0008b815`.

The reconstruction is [`flagged_operation_call.cpp`](../src/reconstructed/flagged_operation_call.cpp), ordinary C++ with no assembly. The 19-byte body naturally ends before the next 16-byte object boundary, so the empty downstream stub lands exactly `0x20` bytes later without filler; it is layout scaffolding only and is not counted as reconstructed logic.

The strict unmasked comparison in [the report](flagged-operation-call-byteexact-report.json) covers only the reconstructed wrapper and has zero unmatched bytes, with the mapping in [the range manifest](flagged-operation-call-ranges.json). Historical naming, operation semantics, object layout beyond the observed field, translation-unit membership, and final whole-image link order remain unverified.

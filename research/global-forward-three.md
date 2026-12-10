# Global three-argument forwarder

Status: **raw byte-exact**, 31/31 bytes at `0x000b25a0`. The controller and operation names are descriptive; no historical ownership is claimed.

`InvokeGlobalOperation` loads the controller pointer at `0xafc2f4` into `ecx`. When present, it forwards three dword arguments to the controller operation at `0x000b1850` using the receiver-in-`ecx` member calling convention; the callee cleans the stack. A direct-call scan found 26 callers, beginning at RVA `0x00058b69`.

The reconstruction is [`global_forward_three.cpp`](../src/reconstructed/global_forward_three.cpp), ordinary C++ with no assembly. Assigning the global pointer to a local before the guard is required: MSVC then preserves the receiver in `ecx`, matching the reference instead of reloading it after pushing the arguments. Harness-only volatile filler places the empty operation stub exactly `0xd50` bytes before the reconstructed wrapper. The filler and stub are layout scaffolding only.

The linked map places `GlobalController::Operation` at candidate RVA `0x00001000` and `InvokeGlobalOperation` at candidate RVA `0x00001d50`. The strict unmasked comparison in [the report](global-forward-three-byteexact-report.json) covers only the reconstructed 31-byte wrapper and has zero unmatched bytes, with the mapping in [the range manifest](global-forward-three-ranges.json). Historical naming, controller ownership, operation semantics, translation-unit membership, and final whole-image link order remain unverified.

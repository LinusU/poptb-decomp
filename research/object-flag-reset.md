# Object flag reset

Status: **raw byte-exact**, 31/31 bytes at `0x00009bb0`. The name is descriptive; no historical ownership is claimed.

`ResetObjectFlags` accepts an object pointer followed by a value pointer. It passes only the second argument to the operation at `0x00009580`, reloads the first argument after that call, clears word `+0x85`, and clears bit `0x20` in object dword `+0x14`. The post-call stack-addressing form confirms the two-argument interpretation: the reloaded `[esp+8]` is the original first argument while the call is still adjusting the stack. A direct-call scan found one caller at RVA `0x000d4c99`.

The reconstruction is [`object_flag_reset.cpp`](../src/reconstructed/object_flag_reset.cpp), ordinary C++ with no assembly. Harness-only volatile filler and an empty helper stub place the helper exactly `0x630` bytes before the reconstructed entry, reproducing the backward call displacement. The filler and stub are linkage scaffolding only, not claims about the helper implementation.

The linked map places the helper anchor at candidate RVA `0x00001000` and `ResetObjectFlags` at candidate RVA `0x00001630`. The strict unmasked comparison in [the report](object-flag-reset-byteexact-report.json) covers only the reconstructed 31-byte entry and has zero unmatched bytes, with the mapping in [the range manifest](object-flag-reset-ranges.json). Historical naming, object ownership, helper semantics, translation-unit membership, and final whole-image link order remain unverified.

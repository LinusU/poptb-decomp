# Context reset operation (1 function, 57 bytes)

Status: **raw byte-exact** for the range, direct caller evidence.

- `OpF570` at `0x0000f570` (57 bytes) — gated indirect thiscall plus context clear: when the argument is zero and the word at `0x894e2a` is nonzero, invokes a member-function pointer read from the import-adjacent slot at `0xd0c9b8` on the object at `0x599c38` with arguments `(-1, &word, 0, 0)`, then unconditionally zeroes the 128-byte structure at `0x894e2a` (`memset` compiles to the inline `rep stosd` exactly).

**Reusable breakthrough:** the memory-indirect `ff15` thiscall — object in ecx interleaved with the argument pushes, no caller cleanup — is reproduced by casting the slot to a **pointer-to-member-function** and invoking `(obj->*pmf)(...)`. The plain stdcall fp typedef leaves the ecx load out entirely (verified negative); MSVC 4.2 has no `__thiscall` keyword for free functions. Several other sites loading the `0x599c38` object before an `ff15` call are the same family.

Reconstruction notes: ordinary C++ in [`context_reset_operation.cpp`](../src/reconstructed/context_reset_operation.cpp); no assembly. See [the range manifest](context-reset-operation-ranges.json) and [the strict report](context-reset-operation-byteexact-report.json). Historical naming and ownership remain unverified.

# DispatchNotify at 0x0000fa10

Status: **raw byte-exact**, 56/56 bytes.

Recovered behavior: reads the global object pointer at `0x005d9da0` — when bit `0x1` of byte `+1` in the sub-object at field `+4` is set, calls the no-argument notify; otherwise forwards the field `+0x8c` to the second notify — then toggles bit `0x100` of the dword at the head of the `+4` sub-object.

Reconstruction notes: the significant structural fact is that the object pointer is **never cached in a register** — it is reloaded from the global three times, including for the shared xor tail. Introducing a local variable makes MSVC cache the pointer in `esi` and duplicate the xor tail into both branches — verified as a negative result. Writing the accesses as repeated struct-member loads through the global reproduces the exact reload layout, including the `jmp` over the else branch to the single shared tail. Ordinary C++ in [`dispatch_notify.cpp`](../src/reconstructed/dispatch_notify.cpp); no assembly. One filler iteration for the two forward call displacements; the converged geometry is consistent with the reference target spacing. See [the range manifest](dispatch-notify-ranges.json) and [the strict report](dispatch-notify-byteexact-report.json). Historical naming and ownership remain unverified.

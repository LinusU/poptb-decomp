# Deleting destructor at 0x00011630

Status: **raw byte-exact**, 36/36 bytes. 16-aligned, `int3`-delimited entry — the fifth instance of the deleting-destructor shape (see the four-entry batch in `deleting_destructors.cpp`).

Recovered behavior: stores the vtable immediate `0x0058f0c0` into the object, invokes the base-destructor target (a forward call — the callee receives `this` in `ecx`, consistent with a `thiscall` base destructor, though the byte shape does not depend on the convention since no stack arguments pass), then conditionally invokes the deallocation target when the low flag bit is set and returns `this` — `ret 4`.

Reconstruction notes: ordinary C++ in [`deleting_destructor_11630.cpp`](../src/reconstructed/deleting_destructor_11630.cpp); no assembly. Shape exact on first compile — only the two forward displacements needed one filler iteration using the independent filla/fillb geometry. See [the range manifest](deleting-destructor-11630-ranges.json) and [the strict report](deleting-destructor-11630-byteexact-report.json). Historical naming and ownership remain unverified.

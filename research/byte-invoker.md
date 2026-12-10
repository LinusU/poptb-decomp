# ByteInvoker::Invoke at 0x0012b7a0

Status: **raw byte-exact**, 48/48 bytes. The entry is 16-aligned and `int3`-delimited; `.data` vtable evidence covers the sibling series in the `0x0012bxxx` region.

Recovered behavior: `thiscall` member of a virtual class. Reads the first byte of the argument object; when zero it invokes vtable slot 1 with argument 0 and returns. Otherwise it invokes slot 1 with argument 1, copies the byte into the location pointed to by the member at offset 8, and returns `this`. The object layout implied by the byte test: vtable at offset 0, one dword member at offset 4, and the byte-target pointer at offset 8.

Key toolchain fact: virtual member calls through slots reproduce exactly (no harness filler needed) once the class layout and slot indices are right — the initial probe missed only the field offset because the struct lacked the padding member at offset 4.

Reconstruction notes: ordinary C++ in [`byte_invoker.cpp`](../src/reconstructed/byte_invoker.cpp); no assembly. See [the range manifest](byte-invoker-ranges.json) and [the strict report](byte-invoker-byteexact-report.json). Historical naming and ownership remain unverified.

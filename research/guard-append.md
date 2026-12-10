# GuardAppend::AppendByte at 0x00159730

Status: **raw byte-exact**, 48/48 bytes. 16-aligned, `int3`-delimited entry; the family is corroborated by sibling `.data` vtable references.

Recovered behavior: the guarded counterpart of [CopyObject::AppendByte](copy-object-members.md) — grows the byte-string by one through vtable slot 1 when the source byte is nonzero, and writes the byte at the end of the field-8 buffer only when the guard member at offset `0x10` is zero. The object layout matches [GuardInvoker](guard-invoker.md) exactly (dword count at 4, buffer pointer at 8, guard at 0x10), confirming these are sibling operations on the same class compiled into different modules. The reproduced byte ordering also independently matches the `mov ecx,[esi+4]`/`mov dl,[edi]` load order of the unguarded sibling.

Reconstruction notes: ordinary C++ in [`guard_append.cpp`](../src/reconstructed/guard_append.cpp); no assembly, no harness filler — exact on the first probe compile once the sibling evidence supplied the layout and guard polarity. See [the range manifest](guard-append-ranges.json) and [the strict report](guard-append-byteexact-report.json). Historical naming and ownership remain unverified.

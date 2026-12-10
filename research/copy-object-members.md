# CopyObject member operations (2 entries)

Status: **raw byte-exact**, 96/96 bytes across two `thiscall` members of the same virtual object family as [ByteInvoker](byte-invoker.md) (vtable slot 1 takes an integer; object layout: vtable at 0, dword `field4` at 4, pointer `field8` at 8).

| function | range | bytes |
|---|---|---:|
| CopyObject::CopyFrom | `[0x0012b870,0x0012b8a4)` | 52 |
| CopyObject::AppendByte | `[0x0012b8e0,0x0012b90c)` | 44 |

Recovered behavior:

- `CopyFrom` returns immediately when source and target are the same object; otherwise it passes the source count field to vtable slot 1 and invokes a two-argument content-copy member on the two field-8 buffers.
- `AppendByte` does nothing when the first byte of the source is zero; otherwise it grows the object by one through slot 1 (`field4+1`) and writes the byte at the end of the field-8 buffer (`field8[field4-1]`). The consistent layout across both members corroborates the sibling `ByteInvoker` reconstruction — together they describe a byte-string object with a count field and a heap buffer.

Reconstruction notes: ordinary C++ in [`copy_object_members.cpp`](../src/reconstructed/copy_object_members.cpp); no assembly. `AppendByte` reproduced with no harness filler at all; `CopyFrom` needed one filler iteration for its forward member call (after correcting a manual hex-addition error in the target computation — an arithmetic slip, not a structural one). See the range manifests ([CopyFrom](copy-from-ranges.json), [AppendByte](append-byte-ranges.json)) and strict reports. Historical naming and ownership remain unverified.

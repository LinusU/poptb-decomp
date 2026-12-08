# Virtual slot twelve forwarder (`0x00178550`)

Status: **raw byte-exact**, 25/25 bytes. `ForwardVirtualSlot12` and the surrounding `DoublyLinkedListNode` names are descriptive; no historical symbol or translation-unit boundary is claimed.

## Reference evidence

The pinned GOG Direct3D image contains this 25-byte leaf at RVA `0x00178550`:

```text
mov ecx, [ecx+0x14]
test ecx, ecx
je 0x00178564
mov eax, [esp+4]
push eax
mov eax, [ecx]
call dword [eax+0x30]
ret 4
0x00178564:
xor eax, eax
ret 4
```

The range is `[0x00178550,0x00178569)`. `ecx` is the object register and one dword argument is passed on the stack. If the object's next link at `+0x14` is nonzero, the argument is forwarded to virtual slot 12 (`+0x30`) of that node and the slot result is returned. Otherwise the function returns zero. Both exits use `ret 4`.

A direct-call scan found no direct callers. The function is entry 12 in the vtable at RVA `0x00194c68` (VA `0x00594c68`), following the entries documented for the adjacent list-node methods. Entry 13 is the tail-forwarding jump at `0x001785a0`; entries 14 and 15 are zero before another copy of the same method table begins.

## Reconstruction

[`src/reconstructed/list_virtual_forward12.c`](../src/reconstructed/list_virtual_forward12.c) contains a C++ class-type structure compiled with `/TP`. Thirteen virtual declarations establish the observed slot positions; the reconstructed method is slot 12:

```cpp
long DoublyLinkedListNode::ForwardVirtualSlot12(long value)
{
    if (next_14)
        return next_14->ForwardVirtualSlot12(value);
    return 0;
}
```

The vtable occupies object offset zero, so the packed prefix is 16 bytes before the observed next link at `+0x14`. The structure models only observed layout. No assembly, globals, or callee stubs are used.

## Build and raw comparison

The candidate used pinned MSVC 4.2 `/TP /O2 /MT` through Wibo 1.2.0. The ignored harness supplies simple implementations for the other slots and checks the null fallback and one-node forward path. The linked map places `?ForwardVirtualSlot12@DoublyLinkedListNode@@UAEJJ@Z` at candidate RVA `0x00001000`. The strict command was:

```sh
python3 -m tools.compare_image_ranges original/D3DPopTB.exe \
  --candidate build/list-forward12/list_virtual_forward12.exe \
  --ranges research/list-virtual-forward12-ranges.json --require-exact \
  > research/list-virtual-forward12-byteexact-report.json
```

The [raw report](list-virtual-forward12-byteexact-report.json) records source SHA-256 `9c904929f26fbc5bd06cb13b1a35310d3f0c14bc9a02451ebc67767a7b59c5bc`, candidate SHA-256 `8e4d1bfa82e460b6796114c644568ff94c835ea2ec844cd4da54360130f09aae`, and an exact 25/25-byte result with zero unmatched bytes.

This establishes function-byte equality only. The exact virtual-slot semantics, complete object layout, original names, source spelling, translation-unit membership, and final whole-image link order remain unverified, so `splits.csv` is unchanged.

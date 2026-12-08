# Virtual slot thirteen tail forwarder (`0x001785a0`)

Status: **raw byte-exact**, 13/13 bytes. `ForwardVirtualSlot13` and the surrounding `DoublyLinkedListNode` names are descriptive; no historical symbol or translation-unit boundary is claimed.

## Reference evidence

The pinned GOG Direct3D image contains this 13-byte leaf at RVA `0x001785a0`:

```text
mov ecx, [ecx+0x14]
test ecx, ecx
je 0x001785ac
mov eax, [ecx]
jmp dword [eax+0x34]
0x001785ac:
ret
```

The range is `[0x001785a0,0x001785ad)`. `ecx` is the object register. If the next link at `+0x14` is nonzero, the object register is replaced by that node and control tail-jumps through virtual slot 13 (`+0x34`). Otherwise the function returns immediately. The empty fallback uses plain `ret`, consistent with a no-explicit-argument virtual method; a forwarded target would return to the original caller.

A direct-call scan found no direct callers. The function is entry 13 in the vtable at RVA `0x00194c68` (VA `0x00594c68`), immediately after the slot-12 forwarder reconstructed separately. Entries 14 and 15 are zero before another copy of the method table begins.

## Reconstruction

[`src/reconstructed/list_virtual_forward13.c`](../src/reconstructed/list_virtual_forward13.c) contains a C++ class-type structure compiled with `/TP`. Fourteen virtual declarations establish the observed slot positions; the reconstructed method is slot 13:

```cpp
void DoublyLinkedListNode::ForwardVirtualSlot13()
{
    if (next_14)
        next_14->ForwardVirtualSlot13();
}
```

MSVC 4.2's `/O2` output tail-jumps through the virtual slot rather than emitting a separate call and return. The vtable occupies object offset zero, so the packed prefix is 16 bytes before the observed next link at `+0x14`. No assembly, globals, or callee stubs are used.

## Build and raw comparison

The candidate used pinned MSVC 4.2 `/TP /O2 /MT` through Wibo 1.2.0. The ignored harness supplies simple implementations for the other slots and exercises empty and one-node lists. The linked map places `?ForwardVirtualSlot13@DoublyLinkedListNode@@UAEXXZ` at candidate RVA `0x00001000`. The strict command was:

```sh
python3 -m tools.compare_image_ranges original/D3DPopTB.exe \
  --candidate build/list-forward13/list_virtual_forward13.exe \
  --ranges research/list-virtual-forward13-ranges.json --require-exact \
  > research/list-virtual-forward13-byteexact-report.json
```

The [raw report](list-virtual-forward13-byteexact-report.json) records source SHA-256 `d14a9b56f2ada5c1d06e750131f27668c2248936961fc3e21ee10e046eaf3ac8`, candidate SHA-256 `98fe627aeeaa34d0a150f906b5bd1a6299625379aebbcc4e34ea134d8612092a`, and an exact 13/13-byte result with zero unmatched bytes.

This establishes function-byte equality only. The exact virtual-slot semantics, complete object layout, original names, source spelling, translation-unit membership, and final whole-image link order remain unverified, so `splits.csv` is unchanged.

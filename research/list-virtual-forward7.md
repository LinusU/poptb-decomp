# Virtual slot seven forwarder (`0x001785e0`)

Status: **raw byte-exact**, 17/17 bytes. `ForwardVirtualSlot7` and `DoublyLinkedListNode` are descriptive names; no historical symbol or translation-unit boundary is claimed.

## Reference evidence

The pinned GOG Direct3D image contains this 17-byte leaf at RVA `0x001785e0`:

```text
mov ecx, [ecx+0x14]
test ecx, ecx
je 0x001785f1
mov eax, [esp+4]
push eax
mov eax, [ecx]
call dword [eax+0x1c]
0x001785f1:
ret 4
```

The range is `[0x001785e0,0x001785f4)`. `ecx` is the object register and one dword argument is passed on the stack. If the next link at `+0x14` is nonzero, the argument is forwarded to virtual slot 7 (`+0x1c`) of that node. Whether or not the forward occurs, the method returns with `ret 4`.

A direct-call scan found no direct callers. The function is entry 7 in the vtable at RVA `0x00194c68` (VA `0x00594c68`), in the same linked-list method table documented for slots 0, 12, and 13.

## Reconstruction

[`src/reconstructed/list_virtual_forward7.c`](../src/reconstructed/list_virtual_forward7.c) contains a C++ class-type structure compiled with `/TP`. Eight virtual declarations establish the observed slot position; the reconstructed method is slot 7:

```cpp
void DoublyLinkedListNode::ForwardVirtualSlot7(void *value)
{
    if (next_14)
        next_14->ForwardVirtualSlot7(value);
}
```

The vtable occupies object offset zero, so the packed prefix is 16 bytes before the observed next link at `+0x14`. No assembly, globals, or callee stubs are used.

## Build and raw comparison

The candidate used pinned MSVC 4.2 `/TP /O2 /MT` through Wibo 1.2.0. The ignored harness supplies simple implementations for earlier slots and exercises empty and one-node lists. The linked map places `?ForwardVirtualSlot7@DoublyLinkedListNode@@UAEXPAX@Z` at candidate RVA `0x00001000`. The strict command was:

```sh
python3 -m tools.compare_image_ranges original/D3DPopTB.exe \
  --candidate build/list-forward7/list_virtual_forward7.exe \
  --ranges research/list-virtual-forward7-ranges.json --require-exact \
  > research/list-virtual-forward7-byteexact-report.json
```

The [raw report](list-virtual-forward7-byteexact-report.json) records source SHA-256 `ee40e2c0340366bd24751ff57ace7be433303ce28f95637ee3a21aaf3b33e38e`, candidate SHA-256 `60a424860c66357a70489f8cda1d9e23e6ef3140859a06aba4fd8d26a386ea0c`, and an exact 17/17-byte result with zero unmatched bytes.

This establishes function-byte equality only. Exact virtual semantics, complete layout, original names, source spelling, translation-unit membership, and final link order remain unverified, so `splits.csv` is unchanged.

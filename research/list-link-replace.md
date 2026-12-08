# Doubly linked list link replacement (`0x00178510`)

Status: **raw byte-exact**, 30/30 bytes. `DoublyLinkedListNode`, `Replace`, `SetPreviousLink`, and `ReleaseLink` are descriptive names; no historical symbol or translation-unit boundary is claimed.

## Reference evidence

The pinned GOG Direct3D image contains this 30-byte leaf at RVA `0x00178510`:

```text
push esi
mov esi, ecx
mov ecx, [ecx+0x14]
test ecx, ecx
je 0x0017851f
mov eax, [ecx]
call dword [eax+0x0c]
0x0017851f:
mov ecx, [esp+8]
push esi
mov [esi+0x14], ecx
mov eax, [ecx]
call dword [eax+4]
pop esi
ret 4
```

The range is `[0x00178510,0x0017852e)`. `ecx` is the object register and the single explicit argument is a dword on the stack, matching the MSVC thiscall shape. The callee removes the argument with `ret 4`.

The method first conditionally invokes virtual slot 3 (`+0x0c`) on the current next node at object offset `+0x14`. It then stores the supplied node in that next-link field and invokes virtual slot 1 (`+0x04`) on the new node with the current object as its argument. The ordering of the argument push before the visible next-link store is compiler scheduling; the source-level assignment and virtual call are adjacent.

A direct-call scan found no direct callers. Instead, the function is the first entry in the vtable at RVA `0x00194c68` (VA `0x00594c68`). The constructor at `0x001784d0` writes that vtable pointer to new objects. The next vtable entries are the adjacent methods at `0x00178530`, `0x00178540`, `0x00178570`, `0x00178630`, and `0x001784f0`. The slot-1 target at `0x00178530` writes its argument to link offset `+0x18`, supporting the descriptive `SetPreviousLink` interpretation for the virtual call made here. The exact semantic meaning of virtual slot 3 remains less certain because overrides may differ.

## Reconstruction

[`src/reconstructed/list_link_replace.c`](../src/reconstructed/list_link_replace.c) contains a C++ class-type structure compiled with `/TP`. Relevant declarations place the reconstructed method in virtual slot 0, the previous-link setter in slot 1, and the release-like operation in slot 3:

```cpp
void DoublyLinkedListNode::Replace(DoublyLinkedListNode *node)
{
    if (next_14)
        next_14->ReleaseLink();
    next_14 = node;
    node->SetPreviousLink(this);
}
```

The vtable occupies object offset zero, so the packed prefix is 16 bytes before the observed next link at `+0x14`. The structure models only observed layout. No assembly, globals, or callee stubs are used.

## Build and raw comparison

The candidate used pinned MSVC 4.2 `/TP /O2 /MT` through Wibo 1.2.0. The ignored harness supplies simple slot implementations and checks the next-link store and previous-link callback behavior. The linked map places `?Replace@DoublyLinkedListNode@@UAEXPAU1@@Z` at candidate RVA `0x00001000`. The strict command was:

```sh
python3 -m tools.compare_image_ranges original/D3DPopTB.exe \
  --candidate build/list-link-replace/list_link_replace.exe \
  --ranges research/list-link-replace-ranges.json --require-exact \
  > research/list-link-replace-byteexact-report.json
```

The [raw report](list-link-replace-byteexact-report.json) records source SHA-256 `3262fbe5cd8eeaeba4962defe442176ae4aa24ffcfb17a5e4d84b4fe0e8dd87f`, candidate SHA-256 `c674e1cfcdc7d803cabec32aff9ccba0628929d6a60e0b1e99145c0afe3a3028`, and an exact 30/30-byte result with zero unmatched bytes.

This establishes function-byte equality only. The exact virtual-slot semantics, complete object layout, original names, source spelling, translation-unit membership, and final whole-image link order remain unverified, so `splits.csv` is unchanged.

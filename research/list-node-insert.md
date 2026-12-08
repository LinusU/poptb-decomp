# Doubly linked list node insert (`0x001784f0`)

Status: **raw byte-exact**, 30/30 bytes. `DoublyLinkedListNode` and `Insert` are descriptive names; no historical symbol or translation-unit boundary is claimed.

## Reference evidence

The pinned GOG Direct3D image contains this 30-byte leaf at RVA `0x001784f0`:

```text
cmp dword [ecx+0x14], 0
je 0x0017850c
mov edx, [esp+4]
mov [edx+0x18], ecx
mov eax, [ecx+0x14]
mov [edx+0x14], eax
mov [ecx+0x14], edx
mov eax, [edx+0x14]
mov [eax+0x18], edx
0x0017850c:
ret 4
```

The range is `[0x001784f0,0x0017850e)`. `ecx` is the object register and the single explicit argument is a dword on the stack, matching the MSVC thiscall shape. The callee removes that stack argument with `ret 4`. When the object's next link at `+0x14` is nonzero, the supplied node is inserted after the object: the node's previous link at `+0x18` receives the object, its next link at `+0x14` receives the object's old next node, the object's next link receives the new node, and the old next node's previous link is updated.

The pinned export records one reference. A scan found the same direct-call site at `0x001766d8`. The caller places the object in `ecx`, pushes one pointer argument, calls the function, and performs no stack cleanup afterward. That confirms the register-object plus one-stack-argument callee-pop form.

## Reconstruction

[`src/reconstructed/list_node_insert.c`](../src/reconstructed/list_node_insert.c) contains a small C++ class-type structure and member function, compiled as C++ with `/TP` despite the portable file extension:

```cpp
void DoublyLinkedListNode::Insert(DoublyLinkedListNode *node)
{
    if (next_14) {
        node->previous_18 = this;
        node->next_14 = next_14;
        next_14 = node;
        node->next_14->previous_18 = node;
    }
}
```

Using a real member function is significant ABI evidence: MSVC places `this` in `ecx`, passes the explicit argument on the stack, and emits `ret 4`. A C `__fastcall` approximation instead passes a second parameter in `edx` and does not match. The packed structure models only observed link offsets, not the complete object layout. No assembly, globals, or callee stubs are used.

## Build and raw comparison

The candidate used pinned MSVC 4.2 `/TP /O2 /MT` through Wibo 1.2.0. The ignored harness checks the no-next-node guard and all four link updates for insertion before a tail. The linked map places `?Insert@DoublyLinkedListNode@@QAEXPAU1@@Z` at candidate RVA `0x00001000`. The strict command was:

```sh
python3 -m tools.compare_image_ranges original/D3DPopTB.exe \
  --candidate build/list-node-insert/list_node_insert.exe \
  --ranges research/list-node-insert-ranges.json --require-exact \
  > research/list-node-insert-byteexact-report.json
```

The [raw report](list-node-insert-byteexact-report.json) records source SHA-256 `339ac3d01ad741796190f8c98f7e76136dc3f91d2192443145a0f3c061358c1f`, candidate SHA-256 `e4e9df0657f64ee1f5e4090f5a7044015c0f3cd2738035d4311d49ae606a958d`, and an exact 30/30-byte result with zero unmatched bytes.

This establishes function-byte equality only. The complete object layout, exact list invariants, original name, source spelling, translation-unit membership, and final whole-image link order remain unverified, so `splits.csv` is unchanged.

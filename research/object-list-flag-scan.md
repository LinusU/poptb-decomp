# Object list flag scan (`0x000f5f40`)

Status: **raw byte-exact**, 34/34 bytes. `FindObjectListFlag`, `ObjectWithFlagList`, and `ObjectListFlagNode` are descriptive names; no historical symbol or translation-unit boundary is claimed.

## Reference evidence

The pinned GOG Direct3D image contains this 34-byte leaf at RVA `0x000f5f40`:

```text
mov eax, [esp+4]
mov eax, [eax+0x881]
test eax, eax
je 0x000f5f61
mov ecx, 0x40000
0x000f5f53:
test [eax+0x10], ecx
jne 0x000f5f61
mov eax, [eax+8]
test eax, eax
jne 0x000f5f53
xor eax, eax
0x000f5f61:
ret
```

The range is `[0x000f5f40,0x000f5f62)`, followed by fourteen `int3` bytes before `0x000f5f70`. Under the observed cdecl ABI the argument is an object pointer. The head node is the dword at object offset `+0x881`; each node links through dword `+0x08` and tests flag bit `0x40000` in dword `+0x10`. The function returns the first matching node or zero.

The pinned export records one reference. A scan found the same direct-call site at `0x000e58c7`. The caller pushes `esi`, calls the scan, discards four bytes with `add esp,4`, and checks the returned pointer for nonzero. That confirms the one-argument cdecl form and pointer-or-null result.

## Reconstruction

[`src/reconstructed/object_list_flag_scan.c`](../src/reconstructed/object_list_flag_scan.c) contains:

```c
ObjectListFlagNode *FindObjectListFlag(ObjectWithFlagList *object)
{
    ObjectListFlagNode *node;

    for (node = object->node_881; node; node = node->next_08) {
        if (node->flags_10 & 0x40000)
            return node;
    }
    return 0;
}
```

The packed structures model only observed field offsets, not complete object layouts. No assembly, globals, or callee stubs are used.

## Build and raw comparison

The candidate used pinned MSVC 4.2 `/O2 /MT` through Wibo 1.2.0. The ignored harness checks an empty list, a match in a later node, and a match in the first node. The linked map places `_FindObjectListFlag` at candidate RVA `0x00001000`. The strict command was:

```sh
python3 -m tools.compare_image_ranges original/D3DPopTB.exe \
  --candidate build/object-list-flag-scan/object_list_flag_scan.exe \
  --ranges research/object-list-flag-scan-ranges.json --require-exact \
  > research/object-list-flag-scan-byteexact-report.json
```

The [raw report](object-list-flag-scan-byteexact-report.json) records source SHA-256 `dffd8dea422414b46449591080e3413e2dada1e01f6196a763d1136642d03259`, candidate SHA-256 `97886057c7f09f2351834b99aa42c171ad4979016015a4f740731f1241611b3c`, and an exact 34/34-byte result with zero unmatched bytes.

This establishes function-byte equality only. The complete object layouts, exact list semantics, original name, source spelling, translation-unit membership, and final whole-image link order remain unverified, so `splits.csv` is unchanged.

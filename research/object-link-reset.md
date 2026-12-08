# Object link reset (`0x00087e10`)

Status: **raw byte-exact**, 31/31 bytes. `ResetObjectLink` and `ObjectWithLink` are descriptive names; no historical symbol or translation-unit boundary is claimed.

## Reference evidence

The pinned GOG Direct3D image contains this 31-byte leaf at RVA `0x00087e10`:

```text
mov eax, [esp+4]
cmp dword [eax+4], 0
je 0x00087e2a
mov dword [eax+4], 0
mov eax, [eax+0x24]
mov dword [eax], 0
0x00087e2a:
xor eax, eax
ret 4
```

The range is `[0x00087e10,0x00087e2f)`, followed by one `int3` byte before `0x00087e30`. The sole argument is a dword at `[esp+4]`; the callee pops four bytes with `ret 4`, so the observed ABI is stdcall. If dword `+0x04` is nonzero, the function clears it and also clears the dword pointed to by the pointer at `+0x24`. It returns zero in both paths.

The pinned export records one reference. A scan found the same direct-call site at `0x000b7da0`. The caller pushes an object pointer from a table and makes no stack adjustment after the call, confirming callee cleanup. The surrounding loop passes entries indexed up to `0x3ff`.

## Reconstruction

[`src/reconstructed/object_link_reset.c`](../src/reconstructed/object_link_reset.c) contains:

```c
long __stdcall ResetObjectLink(ObjectWithLink *object)
{
    if (object->active_04) {
        object->active_04 = 0;
        *object->pointer_24 = 0;
    }
    return 0;
}
```

The packed structure models only the observed field offsets, not the complete object layout. No assembly, globals, or callee stubs are used.

## Build and raw comparison

The candidate used pinned MSVC 4.2 `/O2 /MT` through Wibo 1.2.0. The ignored harness checks the inactive no-write path, active reset, pointed reset, and zero result. The linked map places `_ResetObjectLink@4` at candidate RVA `0x00001000`. The strict command was:

```sh
python3 -m tools.compare_image_ranges original/D3DPopTB.exe \
  --candidate build/object-link-reset/object_link_reset.exe \
  --ranges research/object-link-reset-ranges.json --require-exact \
  > research/object-link-reset-byteexact-report.json
```

The [raw report](object-link-reset-byteexact-report.json) records source SHA-256 `d27921a41262c64e61b26cf2616cd9f324022941f71347064f70673aa7c30cd9`, candidate SHA-256 `7dd4132f6421e70f1c501943df1e768c80da05100d1ea6c64ad506ff42de23ae`, and an exact 31/31-byte result with zero unmatched bytes.

This establishes function-byte equality only. The complete object layout, field semantics, original name, source spelling, translation-unit membership, and final whole-image link order remain unverified, so `splits.csv` is unchanged.

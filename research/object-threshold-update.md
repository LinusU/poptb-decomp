# Thresholded object byte update (`0x0014bea0`)

Status: **raw byte-exact**, 25/25 bytes. `UpdateObjectThreshold` and `ObjectWithThreshold` are descriptive names; no historical symbol or translation-unit boundary is claimed.

## Reference evidence

The pinned GOG Direct3D image contains this 25-byte leaf at RVA `0x0014bea0`:

```text
mov eax, [esp+4]
cmp byte [eax+0x11f], 8
jae 0x0014beb8
or dword [eax+0x68], 4
mov byte [eax+0x120], 8
0x0014beb8:
ret
```

The range is `[0x0014bea0, 0x0014beb9)`. The next export entry is RVA `0x0014bec0`; seven `int3` padding bytes separate the entries. Under the observed cdecl ABI the sole argument is an object pointer. When the unsigned byte at `+0x11f` is below 8, the function sets bit 2 in dword `+0x68` and writes 8 to byte `+0x120`. Values 8 or higher leave the object unchanged.

The pinned export records one reference. A scan of executable sections for direct `call rel32` instructions targeting the entry found the same site at `0x001285f6`. The caller loads dword `+0x434` from another structure into `edx`, pushes it, invokes the function, and discards the argument with `add esp,4`. This confirms the one-argument cdecl form.

## Reconstruction

The source is [`src/reconstructed/object_threshold_update.c`](../src/reconstructed/object_threshold_update.c):

```c
void UpdateObjectThreshold(ObjectWithThreshold *object)
{
    if (object->byte_11f < 8) {
        object->flags_68 |= 4;
        object->byte_120 = 8;
    }
}
```

The packed structure models only the observed field offsets, not the complete object layout. No assembly, globals, or callee stubs are used.

## Build and raw comparison

The candidate used pinned MSVC 4.2 `/O2 /MT` through Wibo 1.2.0. The ignored harness checks the unchanged threshold-equal case, the below-threshold update, and preservation of unrelated flag bits. The linked map places `_UpdateObjectThreshold` at candidate RVA `0x00001000`. The strict command was:

```sh
python3 -m tools.compare_image_ranges original/D3DPopTB.exe \
  --candidate build/object-threshold-update/object_threshold_update.exe \
  --ranges research/object-threshold-update-ranges.json --require-exact \
  > research/object-threshold-update-byteexact-report.json
```

The [raw report](object-threshold-update-byteexact-report.json) records source SHA-256 `679a1fd3bffe4a342a615a3a393fa0875a5bff3e1527bb7dc0df5e98006ce5e8`, candidate SHA-256 `bd02130f249ad04a595763591431de69e262f0d85be6e048e1da2b2c2a3b369e`, and an exact 25/25-byte result with zero unmatched bytes.

This establishes function-byte equality only. The complete object layout, original name, source spelling, translation-unit membership, and final whole-image link order remain unverified, so `splits.csv` is unchanged.

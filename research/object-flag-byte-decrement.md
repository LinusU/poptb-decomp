# Object flag clear and byte decrement (`0x0011ff40`)

Status: **raw byte-exact**, 24/24 bytes. `ClearObjectFlagAndDecrementByte` and `ObjectWithFlagByte` are descriptive names; no historical symbol or translation-unit boundary is claimed.

## Reference evidence

The pinned GOG Direct3D image contains this 24-byte leaf at RVA `0x0011ff40`:

```text
mov eax, [esp+4]
and dword [eax+0x10], 0xffefffff
mov cl, [eax+0x31]
test cl, cl
je 0x0011ff57
dec cl
mov [eax+0x31], cl
0x0011ff57:
ret
```

The range is `[0x0011ff40, 0x0011ff58)`. The next export entry is RVA `0x0011ff60`; eight `int3` padding bytes separate the entries. Under the observed cdecl ABI the sole argument is an object pointer. The function clears bit 20 (`0x00100000`) in dword `+0x10`, then decrements byte `+0x31` when it is nonzero.

The pinned export records one reference. A scan of executable sections for direct `call rel32` instructions targeting the entry found the same site at `0x0003653f`. There the caller tests `ecx`, pushes it as the object, invokes the function, and discards the argument with `add esp,4`. This confirms the one-argument cdecl form.

## Reconstruction

The source is [`src/reconstructed/object_flag_byte_decrement.c`](../src/reconstructed/object_flag_byte_decrement.c):

```c
void ClearObjectFlagAndDecrementByte(ObjectWithFlagByte *object)
{
    object->flags_10 &= 0xffefffff;
    if (object->byte_31)
        --object->byte_31;
}
```

The packed structure models only the observed field offsets, not the complete object layout. No assembly, globals, or callee stubs are used.

## Build and raw comparison

The candidate used pinned MSVC 4.2 `/O2 /MT` through Wibo 1.2.0. The ignored harness checks the bit clear, nonzero decrement, zero-byte preservation, and unrelated flag preservation. The linked map places `_ClearObjectFlagAndDecrementByte` at candidate RVA `0x00001000`. The strict command was:

```sh
python3 -m tools.compare_image_ranges original/D3DPopTB.exe \
  --candidate build/object-flag-byte-decrement/object_flag_byte_decrement.exe \
  --ranges research/object-flag-byte-decrement-ranges.json --require-exact \
  > research/object-flag-byte-decrement-byteexact-report.json
```

The [raw report](object-flag-byte-decrement-byteexact-report.json) records source SHA-256 `80ecd15f4fca11ce7410a25fec1b17a52121081058ba50f81bf44d4dc9020084`, candidate SHA-256 `c79f32ce726eaa3730e5b630b402531990c847f14aa2da9a1f89b1f67c9176ff`, and an exact 24/24-byte result with zero unmatched bytes.

This establishes function-byte equality only. The complete object layout, signedness, original name, source spelling, translation-unit membership, and final whole-image link order remain unverified, so `splits.csv` is unchanged.

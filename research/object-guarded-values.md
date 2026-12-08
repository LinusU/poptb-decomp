# Guarded object flag values write (`0x00158b50`)

Status: **raw byte-exact**, 35/35 bytes. `SetGuardedObjectValues` and `GuardedValuesObject` are descriptive names; no historical symbol or translation-unit boundary is claimed.

## Reference evidence

The pinned GOG Direct3D image contains this 35-byte leaf at RVA `0x00158b50`:

```text
cmp dword [esp+4], 0
je 0x00158b72
mov ecx, [esp+8]
test ecx, ecx
je 0x00158b72
mov eax, [esp+0xc]
mov edx, [esp+0x10]
or dword [ecx+8], 8
mov word [ecx+0x14], dx
mov [ecx+0x10], eax
0x00158b72:
ret
```

The range is `[0x00158b50,0x00158b73)`, followed by thirteen `int3` bytes before `0x00158b80`. Under the observed cdecl ABI there are four dword-sized arguments. The first is a nonzero guard and the second is an object pointer that must also be nonzero. When both pass, bit 3 is set in dword `+0x08`, the low 16 bits of the fourth argument are written at `+0x14`, and the third argument is written at `+0x10`.

The pinned export records one reference. A scan found the same direct-call site at `0x00151bc9`. The caller pushes four arguments, invokes the function, and discards 16 bytes with `add esp,0x10`, confirming the cdecl form.

## Reconstruction

[`src/reconstructed/object_guarded_values.c`](../src/reconstructed/object_guarded_values.c) contains:

```c
void SetGuardedObjectValues(void *guard, GuardedValuesObject *object,
    unsigned long value_10, unsigned long value_14)
{
    if (guard && object) {
        object->flags_08 |= 8;
        object->value_10 = value_10;
        object->value_14 = (unsigned short)value_14;
    }
}
```

Both value parameters are dword-sized at the ABI. The explicit truncation for the second is required because only its low 16 bits are stored. The packed structure models only observed field offsets, not the complete object layout. No assembly, globals, or callee stubs are used.

## Build and raw comparison

The candidate used pinned MSVC 4.2 `/O2 /MT` through Wibo 1.2.0. The ignored harness checks null guards, the normal update, high-bit truncation, and preservation of unrelated flag bits. The linked map places `_SetGuardedObjectValues` at candidate RVA `0x00001000`. The strict command was:

```sh
python3 -m tools.compare_image_ranges original/D3DPopTB.exe \
  --candidate build/object-guarded-values/object_guarded_values.exe \
  --ranges research/object-guarded-values-ranges.json --require-exact \
  > research/object-guarded-values-byteexact-report.json
```

The [raw report](object-guarded-values-byteexact-report.json) records source SHA-256 `03122abe26cfa8771381f53a48223a44f6dcea7524d3df856e22e664ca71cb1a`, candidate SHA-256 `9f7d480863b390018cbafd66593fb2267bc169eb0884a3583db9b2290f4c59c5`, and an exact 35/35-byte result with zero unmatched bytes.

This establishes function-byte equality only. The complete object layout, argument semantics, original name, source spelling, translation-unit membership, and final whole-image link order remain unverified, so `splits.csv` is unchanged.

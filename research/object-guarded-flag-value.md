# Guarded object flag and value write (`0x001588c0`)

Status: **raw byte-exact**, 27/27 bytes. `SetGuardedObjectFlagValue` and `GuardedObject` are descriptive names; no historical symbol or translation-unit boundary is claimed.

## Reference evidence

The pinned GOG Direct3D image contains this 27-byte leaf at RVA `0x001588c0`:

```text
cmp dword [esp+4], 0
je 0x001588da
mov eax, [esp+8]
test eax, eax
je 0x001588da
or dword [eax+8], 0x40
mov ecx, [esp+0xc]
mov [eax+0x7c], ecx
0x001588da:
ret
```

The range is `[0x001588c0,0x001588db)`, followed by five `int3` padding bytes before `0x001588e0`. Under the observed cdecl ABI there are three arguments. The first argument is a nonzero guard; the second is an object pointer that must also be nonzero. When both pass, bit 6 (`0x40`) is set in dword `+0x08`, and the third argument is written to dword `+0x7c`.

The pinned export records one reference. A scan found the same direct-call site at `0x00152d29`. The caller pushes a value from `esi+0x1e8`, then object `edi`, then guard `esi`; after return it discards 12 bytes with `add esp,0xc`. This confirms the three-argument cdecl form and argument order.

## Reconstruction

[`src/reconstructed/object_guarded_flag_value.c`](../src/reconstructed/object_guarded_flag_value.c) contains:

```c
void SetGuardedObjectFlagValue(void *guard, GuardedObject *object, unsigned long value)
{
    if (guard && object) {
        object->flags_08 |= 0x40;
        object->value_7c = value;
    }
}
```

The packed structure models only the observed field offsets, not the complete object layout. No assembly, globals, or callee stubs are used.

## Build and raw comparison

The candidate used pinned MSVC 4.2 `/O2 /MT` through Wibo 1.2.0. The ignored harness checks a null guard, null object, normal update, zero value, and preservation of unrelated bits. The linked map places `_SetGuardedObjectFlagValue` at candidate RVA `0x00001000`. The strict command was:

```sh
python3 -m tools.compare_image_ranges original/D3DPopTB.exe \
  --candidate build/object-guarded-flag-value/object_guarded_flag_value.exe \
  --ranges research/object-guarded-flag-value-ranges.json --require-exact \
  > research/object-guarded-flag-value-byteexact-report.json
```

The [raw report](object-guarded-flag-value-byteexact-report.json) records source SHA-256 `e9db490bba03c0fb44415ac46743c71644715c275557ab1801358f4e9679d81d`, candidate SHA-256 `275905802173bb283f71704f44761889315540dfee93c93c0bbba5bc02dad2ed`, and an exact 27/27-byte result with zero unmatched bytes.

This establishes function-byte equality only. The complete object layout, argument types beyond observed width, original name, source spelling, translation-unit membership, and final whole-image link order remain unverified, so `splits.csv` is unchanged.

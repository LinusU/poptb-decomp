# Object word scan count (`0x00102060`)

Status: **raw byte-exact**, 28/28 bytes. `StoreObjectWordScanCount` and `ObjectWithWordScan` are descriptive names; no historical symbol or translation-unit boundary is claimed.

## Reference evidence

The pinned GOG Direct3D image contains this 28-byte leaf at RVA `0x00102060`:

```text
xor edx, edx
mov eax, [esp+4]
lea ecx, [eax+0x6a]
0x00102069:
cmp word [ecx], 0
je 0x00102078
add ecx, 2
inc edx
cmp edx, 0x0c
jl 0x00102069
0x00102078:
mov [eax+0x69], dl
ret
```

The range is `[0x00102060,0x0010207c)`, followed by four `int3` padding bytes before `0x00102080`. Under the observed cdecl ABI the sole argument is an object pointer. The function scans at most twelve 16-bit words beginning at `+0x6a`, stops at the first zero word or after twelve nonzero words, and writes the resulting count as a byte at `+0x69`.

The pinned export records two references. A scan found the same direct-call sites. At `0x0010133c`, the caller passes object `edi` inside a loop, discards the argument, and later tests the first word at `+0x6a`. At `0x001016b9`, the caller passes object `edi` after decrementing byte `+0x68`, then discards the argument. These sites confirm the one-argument cdecl form.

## Reconstruction

[`src/reconstructed/object_word_scan_count.c`](../src/reconstructed/object_word_scan_count.c) contains:

```c
void StoreObjectWordScanCount(ObjectWithWordScan *object)
{
    int index;

    for (index = 0; index < 12; ++index) {
        if (!object->words_6a[index])
            break;
    }
    object->count_69 = (unsigned char)index;
}
```

The packed structure models only the observed count byte and word array, not the complete object layout. MSVC's induction-variable lowering reproduces the reference cursor in `ecx` and count in `edx`. No assembly, globals, or callee stubs are used.

## Build and raw comparison

The candidate used pinned MSVC 4.2 `/O2 /MT` through Wibo 1.2.0. The ignored harness checks an initial zero terminator, a two-word prefix, and the saturated twelve-word case. The linked map places `_StoreObjectWordScanCount` at candidate RVA `0x00001000`. The strict command was:

```sh
python3 -m tools.compare_image_ranges original/D3DPopTB.exe \
  --candidate build/object-word-scan-count/object_word_scan_count.exe \
  --ranges research/object-word-scan-count-ranges.json --require-exact \
  > research/object-word-scan-count-byteexact-report.json
```

The [raw report](object-word-scan-count-byteexact-report.json) records source SHA-256 `3a1c7734856fab5b57b52b6110bfd25f67c5151e4ee871370ce746163f0ce435`, candidate SHA-256 `62b1ac0d9732d4f4d6dcf69d7fa1aca4c5980b818e3f4816d1a7652f75e28406`, and an exact 28/28-byte result with zero unmatched bytes.

This establishes function-byte equality only. The complete object layout, exact element semantics, original name, source spelling, translation-unit membership, and final whole-image link order remain unverified, so `splits.csv` is unchanged.

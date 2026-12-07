# Ten-item object scan (`0x000f2840`)

Status: **raw byte-exact**, 74/74 bytes. `ScanObjectItems`, `ObjectItem`, and `ObjectItemScan` are descriptive names; no historical symbol or translation-unit boundary is claimed.

## Reference evidence

The pinned GOG Direct3D image contains this 74-byte loop at RVA `0x000f2840`:

```text
mov eax, [esp+4]
push ebx
xor edx, edx
mov ecx, [eax+0x89d]
test ecx, ecx
je 0x000f2886
cmp byte [ecx+0xaf], dl
jne 0x000f2886
add eax, 0x74
mov ecx, 0x14
xor ebx, ebx
0x000f2863:
test byte [eax], 1
je 0x000f2872
cmp byte [eax+0x11], cl
jne 0x000f2872
cmp byte [eax+0x0f], bl
jne 0x000f2882
0x000f2872:
add eax, 0x52
inc edx
cmp edx, 0x0a
jl 0x000f2863
mov eax, 1
pop ebx
ret
0x000f2882:
xor eax, eax
pop ebx
ret
0x000f2886:
xor eax, eax
pop ebx
ret
```

The range is `[0x000f2840, 0x000f288a)`. Under the observed cdecl ABI it takes one object pointer. The object contains:

- a pointer at `+0x89d`;
- ten packed items starting at `+0x74`, each `0x52` bytes;
- item flags at `+0x00`, a byte at `+0x0f`, and a byte at `+0x11`.

The function returns 0 when the target pointer is null, when `target[+0xaf]` is nonzero, or when any item has `(flags & 1)`, `byte_11 == 0x14`, and `byte_0f != 0`. Otherwise it returns 1.

A full direct-call scan found one caller at RVA `0x0008d679`.

## Reconstruction

The source is [`src/reconstructed/object_item_scan.c`](../src/reconstructed/object_item_scan.c):

```c
int ScanObjectItems(ObjectItemScan *object)
{
    unsigned char *target = (unsigned char *)object->target_89d;
    int index = 0;

    if (target == 0)
        goto no_target;
    if (target[0xaf] != 0)
        goto no_target;

    for (; index < 10; ++index) {
        ObjectItem *item = &object->items[index];
        if ((item->flags & 1) && item->byte_11 == 0x14 &&
            item->byte_0f != 0)
            goto matched_item;
    }
    return 1;

matched_item:
    return 0;
no_target:
    return 0;
}
```

Three formulation details are required:

1. The packed item stride is `0x52`; natural alignment changes the layout.
2. Declaring `target` before `index = 0` makes MSVC emit the reference's `xor edx,edx` before loading the target into `ecx`, while keeping the object/item cursor in `eax`.
3. The two zero-return labels preserve the reference's separate item-failure and target-failure blocks. Early `return 0` statements change the branch layout.

The structure models only observed fields, not the complete object. No assembly or synthetic callees are used.

## Build and raw comparison

The reference was verified first:

```sh
python3 tools/project.py verify-reference original/D3DPopTB.exe
# GOG102D3D: reference verified (815ba8a550f571c38b602cf3386f65aab942667a4a2d9c7096b3660deac2eacd)
```

The candidate used the pinned MSVC 4.2 `/O2 /MT` through Wibo 1.2.0. The ignored harness checks the empty scan, matching item, ignored item, nonzero target byte, and null target paths:

```sh
mkdir -p build/object-item-scan
cp src/reconstructed/object_item_scan.c build/object-item-scan/
cp local/object_item_scan_harness.c build/object-item-scan/
msvc=$(pwd)/local/msvc-src
runner=$(pwd)/local/wibo
INCLUDE=$("$runner" path -w "$msvc/include")
LIB=$("$runner" path -w "$msvc/lib")
PATH="$msvc/bin:$PATH"
export INCLUDE LIB PATH
"$runner" -C build/object-item-scan "$msvc/bin/CL.EXE" /nologo /c /O2 /MT \
  /Foobject_item_scan.obj object_item_scan.c
"$runner" -C build/object-item-scan "$msvc/bin/CL.EXE" /nologo /c /O2 /MT \
  /Foobject_item_scan_harness.obj object_item_scan_harness.c
"$runner" -C build/object-item-scan "$msvc/bin/LINK.EXE" /nologo /subsystem:console \
  /incremental:no /nodefaultlib /entry:main /map:object_item_scan.map \
  /out:object_item_scan.exe object_item_scan.obj object_item_scan_harness.obj
```

The linked map places `_ScanObjectItems` at candidate RVA `0x00001000`. The [range manifest](object-item-scan-ranges.json) maps all 74 bytes. The strict command was:

```sh
python3 -m tools.compare_image_ranges original/D3DPopTB.exe \
  --candidate build/object-item-scan/object_item_scan.exe \
  --ranges research/object-item-scan-ranges.json --require-exact \
  > research/object-item-scan-byteexact-report.json
```

The [raw report](object-item-scan-byteexact-report.json) records:

- source SHA-256: `b47a5a860aecede79ae725f2c9c2d10dc40981996ed3a4cd9a6c5bf2a419250f`
- candidate SHA-256: `f585847c5c47903cc014a7478186557f0c67f178b09a8ca8d7dee32378e698df`
- reference range: RVA `0x000f2840`, 74 bytes
- candidate range: RVA `0x00001000`, 74 bytes
- result: `exact`, 74 matched, 0 unmatched reference, 0 unmatched candidate

This establishes function-byte equality only. The complete object layout, original names, source spelling, translation-unit membership, and final whole-image link order remain unverified, so `splits.csv` is unchanged.

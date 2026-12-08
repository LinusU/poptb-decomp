# Indexed ten-item scan (`0x000f7920`)

Status: **raw byte-exact**, 63/63 bytes. `FindIndexedItem`, `IndexedItemFlags`, and `IndexedItemObject` are descriptive names; no historical symbol or translation-unit boundary is claimed.

## Reference evidence

The pinned GOG Direct3D image contains this 63-byte loop at RVA `0x000f7920`:

```text
push ebx
xor edx, edx
mov ecx, [esp+8]
push esi
add ecx, 0x74
mov eax, [esp+0x10]
mov ebx, 0x11
0x000f7934:
test byte [ecx], 1
je 0x000f7949
cmp byte [ecx+0x11], bl
jne 0x000f7949
xor esi, esi
mov si, [eax+0x24]
cmp esi, [ecx-0x0c]
je 0x000f7957
0x000f7949:
add ecx, 0x52
inc edx
cmp edx, 0x0a
jl 0x000f7934
xor eax, eax
pop esi
pop ebx
ret
0x000f7957:
mov eax, 1
pop esi
pop ebx
ret
```

The range is `[0x000f7920, 0x000f795f)`. Under the observed cdecl ABI the arguments are an object pointer and a source pointer. The object contains ten packed `0x52`-byte item records beginning at `+0x74`. Each item has flags at `+0x00`, a byte at `+0x11`, and a dword id at `-0x0c` relative to the item start. The source word at `+0x24` is zero-extended and compared with that id.

The function returns 1 on the first item where `(flags & 1)`, `byte_11 == 0x11`, and `id == source_word`; otherwise it returns 0. A full direct-call scan found one caller at RVA `0x00061844`.

## Reconstruction

The source is [`src/reconstructed/indexed_item_scan.c`](../src/reconstructed/indexed_item_scan.c):

```c
int FindIndexedItem(IndexedItemObject *object, long source)
{
    int index;

    for (index = 0; index < 10; ++index) {
        IndexedItemFlags *item = &object->items[index];
        if ((item->flags & 1) && item->byte_11 == 0x11 &&
            *(unsigned long *)((unsigned char *)item - 0x0c) ==
                *(unsigned short *)(source + 0x24))
            return 1;
    }
    return 0;
}
```

Array indexing inside the loop is required. A persistent item-pointer loop produced the same semantics but swapped the reference's `ecx` item cursor and `edx` index. The indexed form also preserves the memory-immediate `test byte [ecx],1` and the `[ecx-0x0c]` id access. The structure models only observed fields, not the complete object. No assembly or synthetic callees are used.

## Build and raw comparison

The reference was verified first:

```sh
python3 tools/project.py verify-reference original/D3DPopTB.exe
# GOG102D3D: reference verified (815ba8a550f571c38b602cf3386f65aab942667a4a2d9c7096b3660deac2eacd)
```

The candidate used the pinned MSVC 4.2 `/O2 /MT` through Wibo 1.2.0. The ignored harness checks the empty scan, matching id, wrong source word, and wrong item type:

```sh
mkdir -p build/indexed-item-scan
cp src/reconstructed/indexed_item_scan.c build/indexed-item-scan/
cp local/indexed_item_scan_harness.c build/indexed-item-scan/
msvc=$(pwd)/local/msvc-src
runner=$(pwd)/local/wibo
INCLUDE=$("$runner" path -w "$msvc/include")
LIB=$("$runner" path -w "$msvc/lib")
PATH="$msvc/bin:$PATH"
export INCLUDE LIB PATH
"$runner" -C build/indexed-item-scan "$msvc/bin/CL.EXE" /nologo /c /O2 /MT \
  /Foindexed_item_scan.obj indexed_item_scan.c
"$runner" -C build/indexed-item-scan "$msvc/bin/CL.EXE" /nologo /c /O2 /MT \
  /Foindexed_item_scan_harness.obj indexed_item_scan_harness.c
"$runner" -C build/indexed-item-scan "$msvc/bin/LINK.EXE" /nologo /subsystem:console \
  /incremental:no /nodefaultlib /entry:main /map:indexed_item_scan.map \
  /out:indexed_item_scan.exe indexed_item_scan.obj indexed_item_scan_harness.obj
```

The linked map places `_FindIndexedItem` at candidate RVA `0x00001000`. The [range manifest](indexed-item-scan-ranges.json) maps all 63 bytes. The strict command was:

```sh
python3 -m tools.compare_image_ranges original/D3DPopTB.exe \
  --candidate build/indexed-item-scan/indexed_item_scan.exe \
  --ranges research/indexed-item-scan-ranges.json --require-exact \
  > research/indexed-item-scan-byteexact-report.json
```

The [raw report](indexed-item-scan-byteexact-report.json) records:

- source SHA-256: `8f5c4971121733f58dadcd2cc6f2990c4a1cf445ad675be06e81ad6ebc923fd6`
- candidate SHA-256: `c4a69a397378f245d3c15177a4da0202c4f69e47dd532cf839e6971018ae2cfd`
- reference range: RVA `0x000f7920`, 63 bytes
- candidate range: RVA `0x00001000`, 63 bytes
- result: `exact`, 63 matched, 0 unmatched reference, 0 unmatched candidate

This establishes function-byte equality only. The complete object layout, original names, source spelling, translation-unit membership, and final whole-image link order remain unverified, so `splits.csv` is unchanged.

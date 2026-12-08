# Inactive object-item scan (`0x00062730`)

Status: **raw byte-exact**, 29/29 bytes. `FindInactiveObjectItem`, `ObjectWithItemSlots`, and `ObjectItemSlot` are descriptive names; no historical symbol or translation-unit boundary is claimed.

## Reference evidence

The pinned GOG Direct3D image contains this 29-byte leaf at RVA `0x00062730`:

```text
xor eax, eax
mov ecx, [esp+4]
add ecx, 0x74
0x00062739:
test byte [ecx], 1
je 0x0006274c
add ecx, 0x52
inc eax
cmp eax, 0x0a
jl 0x00062739
mov eax, 0xffffffff
0x0006274c:
ret
```

The range is `[0x00062730, 0x0006274d)`. The next export entry is RVA `0x00062750`; three `int3` padding bytes separate the entries. Under the observed cdecl ABI the sole argument is an object pointer. The object contains ten packed `0x52`-byte item slots beginning at `+0x74`; bit 0 of the first byte of each slot is tested. The function returns the index of the first slot whose bit is clear, or -1 when all ten bits are set.

The pinned export records 18 references. A scan of executable sections for direct `call rel32` instructions targeting the entry found the same 18 sites. At `0x000c5db8`, the caller pushes object `edi`, calls the function, uses `add esp,4`, copies `eax` to `ebx`, and compares it with -1. At `0x000e54f9`, the caller pushes object `esi`, uses `add esp,4`, compares the result with -1, and passes a successful index to the adjacent routine at `0x00062790`. These sites confirm the one-argument cdecl form and the negative-one failure case.

## Reconstruction

The source is [`src/reconstructed/inactive_object_item.c`](../src/reconstructed/inactive_object_item.c):

```c
int FindInactiveObjectItem(ObjectWithItemSlots *object)
{
    int index;

    for (index = 0; index < 10; ++index) {
        if (!(object->items[index].flags & 1))
            return index;
    }
    return -1;
}
```

The packed structure models only the observed item prefix and stride, not the complete object or item layout. Array indexing in the loop reproduces the reference's `eax` index and `ecx` item cursor. No assembly, globals, or callee stubs are used.

## Build and raw comparison

The reference was verified first:

```sh
python3 tools/project.py verify-reference original/D3DPopTB.exe
# GOG102D3D: reference verified (815ba8a550f571c38b602cf3386f65aab942667a4a2d9c7096b3660deac2eacd)
```

The candidate used pinned MSVC 4.2 `/O2 /MT` through Wibo 1.2.0. The ignored harness checks the empty scan, first and middle inactive slots, all-active failure, and the final slot:

```sh
mkdir -p build/inactive-object-item
cp src/reconstructed/inactive_object_item.c build/inactive-object-item/
cp local/inactive_object_item_harness.c build/inactive-object-item/
msvc=$(pwd)/local/msvc-src
runner=$(pwd)/local/wibo
INCLUDE=$("$runner" path -w "$msvc/include")
LIB=$("$runner" path -w "$msvc/lib")
PATH="$msvc/bin:$PATH"
export INCLUDE LIB PATH
"$runner" -C build/inactive-object-item "$msvc/bin/CL.EXE" /nologo /c /O2 /MT \
  /Foinactive_object_item.obj inactive_object_item.c
"$runner" -C build/inactive-object-item "$msvc/bin/CL.EXE" /nologo /c /O2 /MT \
  /Foinactive_object_item_harness.obj inactive_object_item_harness.c
"$runner" -C build/inactive-object-item "$msvc/bin/LINK.EXE" /nologo /subsystem:console \
  /incremental:no /nodefaultlib /entry:main /map:inactive_object_item.map \
  /out:inactive_object_item.exe inactive_object_item.obj inactive_object_item_harness.obj
```

The linked map places `_FindInactiveObjectItem` at candidate RVA `0x00001000`. The strict command was:

```sh
python3 -m tools.compare_image_ranges original/D3DPopTB.exe \
  --candidate build/inactive-object-item/inactive_object_item.exe \
  --ranges research/inactive-object-item-ranges.json --require-exact \
  > research/inactive-object-item-byteexact-report.json
```

The [raw report](inactive-object-item-byteexact-report.json) records source SHA-256 `38c6a0f6fb570cadb395ee41fea23bb0c1bc160f9b38c42e225201ee634e492a`, candidate SHA-256 `107fabdaf80d29c45c93fc098ef9fbfa103de5150ac65c41ce11b4dc9339e6e2`, and an exact 29/29-byte result with zero unmatched bytes.

This establishes function-byte equality only. The complete object and item layouts, original names, source spelling, translation-unit membership, and final whole-image link order remain unverified, so `splits.csv` is unchanged.

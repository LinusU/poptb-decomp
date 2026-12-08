# Active object-item count (`0x00062750`)

Status: **raw byte-exact**, 27/27 bytes. `CountActiveObjectItems`, `ObjectWithItemSlots`, and `ObjectItemSlot` are descriptive names; no historical symbol or translation-unit boundary is claimed.

## Reference evidence

The pinned GOG Direct3D image contains this 27-byte leaf at RVA `0x00062750`:

```text
xor eax, eax
mov edx, [esp+4]
add edx, 0x74
mov ecx, 0x0a
0x0006275e:
test byte [edx], 1
je 0x00062764
inc eax
0x00062764:
add edx, 0x52
dec ecx
jne 0x0006275e
ret
```

The range is `[0x00062750, 0x0006276b)`. The next export entry is RVA `0x00062770`; five `int3` padding bytes separate the entries. Under the observed cdecl ABI the sole argument is an object pointer. The object contains the same ten packed `0x52`-byte item slots beginning at `+0x74` used by the adjacent scan at `0x00062730`; bit 0 of the first byte of each slot is counted. The result is the number of slots whose bit is set.

The pinned export records 12 references. A scan of executable sections for direct `call rel32` instructions targeting the entry found the same 12 sites. The caller ending at `0x0008f7ee` pushes the object, discards the argument with `add esp,4`, subtracts the returned count from 10, and returns that complement. At `0x000f632c`, the caller adds the low 16 bits of the returned count to word `+0x06` of another object before invoking the adjacent first-inactive scan at `0x00062730`. These sites confirm the one-argument cdecl form and integer result.

## Reconstruction

The source is [`src/reconstructed/active_object_item_count.c`](../src/reconstructed/active_object_item_count.c):

```c
int CountActiveObjectItems(ObjectWithItemSlots *object)
{
    int count;
    int index;

    count = 0;
    for (index = 0; index < 10; ++index) {
        if (object->items[index].flags & 1)
            ++count;
    }
    return count;
}
```

The packed structure models only the observed item prefix and stride, not the complete object or item layout. MSVC strength-reduces the unused ascending induction variable into the observed descending `ecx` counter while advancing `edx` by the item stride. No assembly, globals, or callee stubs are used.

## Build and raw comparison

The candidate used pinned MSVC 4.2 `/O2 /MT` through Wibo 1.2.0. The ignored harness checks the empty count, separated active slots, inactive high-bit data, and the all-active count:

```sh
mkdir -p build/active-object-item-count
cp src/reconstructed/active_object_item_count.c build/active-object-item-count/
cp local/active_object_item_count_harness.c build/active-object-item-count/
msvc=$(pwd)/local/msvc-src
runner=$(pwd)/local/wibo
INCLUDE=$("$runner" path -w "$msvc/include")
LIB=$("$runner" path -w "$msvc/lib")
PATH="$msvc/bin:$PATH"
export INCLUDE LIB PATH
"$runner" -C build/active-object-item-count "$msvc/bin/CL.EXE" /nologo /c /O2 /MT \
  /Foactive_object_item_count.obj active_object_item_count.c
"$runner" -C build/active-object-item-count "$msvc/bin/CL.EXE" /nologo /c /O2 /MT \
  /Foactive_object_item_count_harness.obj active_object_item_count_harness.c
"$runner" -C build/active-object-item-count "$msvc/bin/LINK.EXE" /nologo /subsystem:console \
  /incremental:no /nodefaultlib /entry:main /map:active_object_item_count.map \
  /out:active_object_item_count.exe active_object_item_count.obj active_object_item_count_harness.obj
```

The linked map places `_CountActiveObjectItems` at candidate RVA `0x00001000`. The strict command was:

```sh
python3 -m tools.compare_image_ranges original/D3DPopTB.exe \
  --candidate build/active-object-item-count/active_object_item_count.exe \
  --ranges research/active-object-item-count-ranges.json --require-exact \
  > research/active-object-item-count-byteexact-report.json
```

The [raw report](active-object-item-count-byteexact-report.json) records source SHA-256 `0baa4333289df0c453b07282a1aa1d6d95368f34a66d425b5da59f18b94b76db`, candidate SHA-256 `36cd86303bb197b3a682ce1b1ceae8fecee56b74fa39755f537b4e7e7cc58360`, and an exact 27/27-byte result with zero unmatched bytes.

This establishes function-byte equality only. The complete object and item layouts, original names, source spelling, translation-unit membership, and final whole-image link order remain unverified, so `splits.csv` is unchanged.

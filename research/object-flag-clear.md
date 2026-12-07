# Ordered object flag clear (`0x000f1590`)

Status: **raw byte-exact**, 60/60 bytes. `ClearObjectFlags` and `ObjectFlagView` are descriptive names; no historical symbol or translation-unit boundary is claimed.

## Reference evidence

The pinned GOG Direct3D image contains this 60-byte leaf at RVA `0x000f1590`:

```text
mov edx, [esp+4]
mov ecx, [edx+0x0c]
mov eax, [edx+0x14]
and ecx, 0xffefffff
and eax, 0xffffbfff
mov [edx+0x0c], ecx
mov [edx+0x14], eax
and eax, 0xffdfffff
and ecx, 0xfdffffff
mov [edx+0x14], eax
mov [edx+0x0c], ecx
mov eax, [esp+8]
mov word [eax], 0
mov word [edx+0x1c], 0
ret
```

The range is `[0x000f1590, 0x000f15cc)`. Under the observed cdecl ABI the arguments are an object pointer and an output-word pointer. The function clears `0x00100000` and `0x00200000` from the dword at `+0x0c`, clears `0x00004000` and `0x00200000` from the dword at `+0x14`, then clears the output word and the object word at `+0x1c`.

The two-phase store order is explicit: the first pair of stores writes `+0x0c` then `+0x14`; the second pair writes `+0x14` then `+0x0c`. A full direct-call scan found callers at RVAs `0x00079419`, `0x00079448`, `0x000794d5`, and `0x00079504`.

## Reconstruction

The source is [`src/reconstructed/object_flag_clear.c`](../src/reconstructed/object_flag_clear.c):

```c
typedef struct ObjectFlagView {
    unsigned char prefix[0x0c];
    unsigned long flags_0c;
    unsigned char gap_10[4];
    unsigned long flags_14;
    unsigned char gap_18[4];
    unsigned short word_1c;
} ObjectFlagView;

void ClearObjectFlags(ObjectFlagView *object, unsigned short *out)
{
    unsigned long flags_14 = object->flags_14;
    unsigned long flags_0c = object->flags_0c;
    flags_0c &= 0xffefffff;
    flags_14 &= 0xffffbfff;
    object->flags_0c = flags_0c;
    object->flags_14 = flags_14;
    flags_14 &= 0xffdfffff;
    flags_0c &= 0xfdffffff;
    object->flags_14 = flags_14;
    object->flags_0c = flags_0c;
    *out = 0;
    object->word_1c = 0;
}
```

Declaration order is observable here: declaring `flags_14` first makes MSVC keep it in `eax` and `flags_0c` in `ecx`, matching the reference. Reversing the declarations swaps those registers. The structure models only observed offsets, not the full object. No assembly or synthetic callees are used.

## Build and raw comparison

The reference was verified first:

```sh
python3 tools/project.py verify-reference original/D3DPopTB.exe
# GOG102D3D: reference verified (815ba8a550f571c38b602cf3386f65aab942667a4a2d9c7096b3660deac2eacd)
```

The candidate used the pinned MSVC 4.2 `/O2 /MT` through Wibo 1.2.0. The ignored harness checks both final dwords and both cleared words:

```sh
mkdir -p build/object-flag-clear
cp src/reconstructed/object_flag_clear.c build/object-flag-clear/
cp local/object_flag_clear_harness.c build/object-flag-clear/
msvc=$(pwd)/local/msvc-src
runner=$(pwd)/local/wibo
INCLUDE=$("$runner" path -w "$msvc/include")
LIB=$("$runner" path -w "$msvc/lib")
PATH="$msvc/bin:$PATH"
export INCLUDE LIB PATH
"$runner" -C build/object-flag-clear "$msvc/bin/CL.EXE" /nologo /c /O2 /MT \
  /Foobject_flag_clear.obj object_flag_clear.c
"$runner" -C build/object-flag-clear "$msvc/bin/CL.EXE" /nologo /c /O2 /MT \
  /Foobject_flag_clear_harness.obj object_flag_clear_harness.c
"$runner" -C build/object-flag-clear "$msvc/bin/LINK.EXE" /nologo /subsystem:console \
  /incremental:no /nodefaultlib /entry:main /map:object_flag_clear.map \
  /out:object_flag_clear.exe object_flag_clear.obj object_flag_clear_harness.obj
```

The linked map places `_ClearObjectFlags` at candidate RVA `0x00001000`. The [range manifest](object-flag-clear-ranges.json) maps all 60 bytes. The strict command was:

```sh
python3 -m tools.compare_image_ranges original/D3DPopTB.exe \
  --candidate build/object-flag-clear/object_flag_clear.exe \
  --ranges research/object-flag-clear-ranges.json --require-exact \
  > research/object-flag-clear-byteexact-report.json
```

The [raw report](object-flag-clear-byteexact-report.json) records:

- source SHA-256: `4676308ae8310235dd437b5ecb0943a1215e891bd5003be7f3ccf0e63846e1fd`
- candidate SHA-256: `68ebcad2237d017b378e15b716976bbba275682136a341f649d7629b4d8d1a6c`
- reference range: RVA `0x000f1590`, 60 bytes
- candidate range: RVA `0x00001000`, 60 bytes
- result: `exact`, 60 matched, 0 unmatched reference, 0 unmatched candidate

This establishes function-byte equality only. The complete object layout, original names, source spelling, translation-unit membership, and final whole-image link order remain unverified, so `splits.csv` is unchanged.

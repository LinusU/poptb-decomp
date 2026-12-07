# Ordered object flag update (`0x000f1500`)

Status: **raw byte-exact**, 47/47 bytes. `UpdateObjectFlags` and `ObjectFlagView` are descriptive names; no historical symbol or translation-unit boundary is claimed.

## Reference evidence

The pinned GOG Direct3D image contains this 47-byte leaf at RVA `0x000f1500`:

```text
mov ecx, [esp+4]
mov edx, [esp+8]
mov eax, [ecx+0x14]
or eax, 0x200000
mov [ecx+0x14], eax
or eax, 0x4000
mov [ecx+0x14], eax
or dword [ecx+0x0c], 0x2000000
mov word [edx], 0
or dword [ecx+0x0c], 0x100000
ret
```

The range is `[0x000f1500, 0x000f152f)`. Under the observed cdecl ABI the arguments are an object pointer and an output-word pointer. The reference:

1. loads the dword at `+0x14`, sets `0x00200000`, and stores it;
2. sets `0x00004000` in the retained value and stores it again;
3. sets `0x2000000` in the dword at `+0x0c`;
4. clears the output word;
5. sets `0x00100000` in the dword at `+0x0c`.

The store order is part of the raw evidence. A full direct-call scan found callers at RVAs `0x000031ca`, `0x000a6434`, and `0x000fa8b6`.

## Reconstruction

The source is [`src/reconstructed/object_flag_update.c`](../src/reconstructed/object_flag_update.c):

```c
typedef struct ObjectFlagView {
    unsigned char prefix[0x0c];
    unsigned long flags_0c;
    unsigned char gap_10[4];
    unsigned long flags_14;
} ObjectFlagView;

void UpdateObjectFlags(ObjectFlagView *object, unsigned short *out)
{
    unsigned long flags = object->flags_14;
    flags |= 0x200000;
    object->flags_14 = flags;
    flags |= 0x4000;
    object->flags_14 = flags;
    object->flags_0c |= 0x2000000;
    *out = 0;
    object->flags_0c |= 0x100000;
}
```

The local `flags` variable is required to reproduce the load/store pair at `+0x14`; writing the two updates as independent memory ORs changes the instruction form. The structure models only observed offsets, not the full object. No assembly or synthetic callees are used.

## Build and raw comparison

The reference was verified first:

```sh
python3 tools/project.py verify-reference original/D3DPopTB.exe
# GOG102D3D: reference verified (815ba8a550f571c38b602cf3386f65aab942667a4a2d9c7096b3660deac2eacd)
```

The candidate used the pinned MSVC 4.2 `/O2 /MT` through Wibo 1.2.0. The ignored harness checks both final dwords and the cleared output word:

```sh
mkdir -p build/object-flag-update
cp src/reconstructed/object_flag_update.c build/object-flag-update/
cp local/object_flag_update_harness.c build/object-flag-update/
msvc=$(pwd)/local/msvc-src
runner=$(pwd)/local/wibo
INCLUDE=$("$runner" path -w "$msvc/include")
LIB=$("$runner" path -w "$msvc/lib")
PATH="$msvc/bin:$PATH"
export INCLUDE LIB PATH
"$runner" -C build/object-flag-update "$msvc/bin/CL.EXE" /nologo /c /O2 /MT \
  /Foobject_flag_update.obj object_flag_update.c
"$runner" -C build/object-flag-update "$msvc/bin/CL.EXE" /nologo /c /O2 /MT \
  /Foobject_flag_update_harness.obj object_flag_update_harness.c
"$runner" -C build/object-flag-update "$msvc/bin/LINK.EXE" /nologo /subsystem:console \
  /incremental:no /nodefaultlib /entry:main /map:object_flag_update.map \
  /out:object_flag_update.exe object_flag_update.obj object_flag_update_harness.obj
```

The linked map places `_UpdateObjectFlags` at candidate RVA `0x00001000`. The [range manifest](object-flag-update-ranges.json) maps all 47 bytes. The strict command was:

```sh
python3 -m tools.compare_image_ranges original/D3DPopTB.exe \
  --candidate build/object-flag-update/object_flag_update.exe \
  --ranges research/object-flag-update-ranges.json --require-exact \
  > research/object-flag-update-byteexact-report.json
```

The [raw report](object-flag-update-byteexact-report.json) records:

- source SHA-256: `9b96813cec60643496b2789bd02b7b801ad41ffe36e5d81e64f880b533f7591f`
- candidate SHA-256: `744afb5abfe02866a0292b3767efd506775abbfa6b8bf66f4b78ef071b0d870a`
- reference range: RVA `0x000f1500`, 47 bytes
- candidate range: RVA `0x00001000`, 47 bytes
- result: `exact`, 47 matched, 0 unmatched reference, 0 unmatched candidate

This establishes function-byte equality only. The complete object layout, original names, source spelling, translation-unit membership, and final whole-image link order remain unverified, so `splits.csv` is unchanged.

# Packed-word flag update (`0x0000cbd0`)

Status: **raw byte-exact**, 25/25 bytes. `SetClearWordFlags` and `WordFlagObject` are descriptive names; no historical symbol or translation-unit boundary is claimed.

## Reference evidence

The pinned GOG Direct3D image contains this 25-byte leaf at RVA `0x0000cbd0`:

```text
mov eax, [esp+4]
mov cx, [eax+0x35]
or ch, 4
mov [eax+0x35], cx
and cx, 0xf7ff
mov [eax+0x35], cx
ret
```

The range is `[0x0000cbd0, 0x0000cbe9)`. Under the observed cdecl ABI it takes one object pointer, loads the unaligned 16-bit word at `+0x35`, sets mask `0x0400`, stores the intermediate value, clears mask `0x0800`, and stores again. The two stores are semantically observable and must not be merged.

The direct caller at RVA `0x000ee95d` passes its object pointer in `esi`. Adjacent routines at RVAs `0x0000cb90` and `0x0000cbb0` use the same `+0x35` word and `+0x70` byte, independently supporting the packed offset.

## Reconstruction

The source is [`src/reconstructed/word_flag_update.c`](../src/reconstructed/word_flag_update.c):

```c
#pragma pack(push, 1)
typedef struct WordFlagObject {
    unsigned char prefix[0x35];
    unsigned short flags;
} WordFlagObject;
#pragma pack(pop)

void SetClearWordFlags(WordFlagObject *object)
{
    unsigned short flags = object->flags;
    flags |= 0x400;
    object->flags = flags;
    flags &= 0xf7ff;
    object->flags = flags;
}
```

The packed declaration is required: natural alignment places the word at `+0x36`, while the reference accesses `+0x35`. Keeping the loaded word in a local produces the observed `or ch, 4` partial-register form and preserves both stores. No assembly or synthetic callees are used.

## Build and raw comparison

The reference was verified first:

```sh
python3 tools/project.py verify-reference original/D3DPopTB.exe
# GOG102D3D: reference verified (815ba8a550f571c38b602cf3386f65aab942667a4a2d9c7096b3660deac2eacd)
```

The candidate used the pinned MSVC 4.2 `/O2 /MT` through Wibo 1.2.0. The ignored harness checks the final flag value:

```sh
mkdir -p build/word-flag-update
cp src/reconstructed/word_flag_update.c build/word-flag-update/
cp local/word_flag_update_harness.c build/word-flag-update/
msvc=$(pwd)/local/msvc-src
runner=$(pwd)/local/wibo
INCLUDE=$("$runner" path -w "$msvc/include")
LIB=$("$runner" path -w "$msvc/lib")
PATH="$msvc/bin:$PATH"
export INCLUDE LIB PATH
"$runner" -C build/word-flag-update "$msvc/bin/CL.EXE" /nologo /c /O2 /MT \
  /Foword_flag_update.obj word_flag_update.c
"$runner" -C build/word-flag-update "$msvc/bin/CL.EXE" /nologo /c /O2 /MT \
  /Foword_flag_update_harness.obj word_flag_update_harness.c
"$runner" -C build/word-flag-update "$msvc/bin/LINK.EXE" /nologo /subsystem:console \
  /incremental:no /nodefaultlib /entry:main /map:word_flag_update.map \
  /out:word_flag_update.exe word_flag_update.obj word_flag_update_harness.obj
```

The linked map places `_SetClearWordFlags` at candidate RVA `0x00001000`. The [range manifest](word-flag-update-ranges.json) maps all 25 bytes. The strict command was:

```sh
python3 -m tools.compare_image_ranges original/D3DPopTB.exe \
  --candidate build/word-flag-update/word_flag_update.exe \
  --ranges research/word-flag-update-ranges.json --require-exact \
  > research/word-flag-update-byteexact-report.json
```

The [raw report](word-flag-update-byteexact-report.json) records:

- source SHA-256: `5be9b8099273a319147664c48cb054222ed12bf1637e0fda23dd5a2411b38610`
- candidate SHA-256: `4511756817d577dcdef0792269ac4ba48871d38244c2146fb186c85200a4b145`
- reference range: RVA `0x0000cbd0`, 25 bytes
- candidate range: RVA `0x00001000`, 25 bytes
- result: `exact`, 25 matched, 0 unmatched reference, 0 unmatched candidate

This establishes function-byte equality only. The complete containing object layout, original names, source spelling, translation-unit membership, and final whole-image link order remain unverified, so `splits.csv` is unchanged.

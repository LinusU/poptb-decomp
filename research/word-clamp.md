# Signed-word nonnegative clamp (`0x000e96d0`)

Status: **raw byte-exact**, 18/18 bytes. `ClampWordNonnegative` and `WordClampView` are descriptive names; no historical symbol or translation-unit boundary is claimed.

## Reference evidence

The pinned GOG Direct3D image contains this 18-byte leaf at RVA `0x000e96d0`:

```text
mov eax, [esp+4]
cmp word [eax+2], 0
jge 0x000e96e1
mov word [eax+2], 0
ret
```

The range is `[0x000e96d0, 0x000e96e2)`. Under the observed cdecl ABI it takes one object pointer and clamps the signed 16-bit field at `+0x2` to zero when negative. Nonnegative values are left untouched. A full direct-call scan found callers at RVAs `0x000d2c8b`, `0x000d379a`, and `0x000ddf3a`.

## Reconstruction

The source is [`src/reconstructed/word_clamp.c`](../src/reconstructed/word_clamp.c):

```c
typedef struct WordClampView {
    unsigned short prefix;
    short value;
} WordClampView;

void ClampWordNonnegative(WordClampView *object)
{
    if (object->value < 0)
        object->value = 0;
}
```

The signed `short` field is required for the `jge` condition. The structure models only the observed prefix, not the full object. No assembly or synthetic callees are used.

## Build and raw comparison

The reference was verified first:

```sh
python3 tools/project.py verify-reference original/D3DPopTB.exe
# GOG102D3D: reference verified (815ba8a550f571c38b602cf3386f65aab942667a4a2d9c7096b3660deac2eacd)
```

The candidate used the pinned MSVC 4.2 `/O2 /MT` through Wibo 1.2.0. The ignored harness checks both the negative and nonnegative paths:

```sh
mkdir -p build/word-clamp
cp src/reconstructed/word_clamp.c build/word-clamp/
cp local/word_clamp_harness.c build/word-clamp/
msvc=$(pwd)/local/msvc-src
runner=$(pwd)/local/wibo
INCLUDE=$("$runner" path -w "$msvc/include")
LIB=$("$runner" path -w "$msvc/lib")
PATH="$msvc/bin:$PATH"
export INCLUDE LIB PATH
"$runner" -C build/word-clamp "$msvc/bin/CL.EXE" /nologo /c /O2 /MT \
  /Foword_clamp.obj word_clamp.c
"$runner" -C build/word-clamp "$msvc/bin/CL.EXE" /nologo /c /O2 /MT \
  /Foword_clamp_harness.obj word_clamp_harness.c
"$runner" -C build/word-clamp "$msvc/bin/LINK.EXE" /nologo /subsystem:console \
  /incremental:no /nodefaultlib /entry:main /map:word_clamp.map \
  /out:word_clamp.exe word_clamp.obj word_clamp_harness.obj
```

The linked map places `_ClampWordNonnegative` at candidate RVA `0x00001000`. The [range manifest](word-clamp-ranges.json) maps all 18 bytes. The strict command was:

```sh
python3 -m tools.compare_image_ranges original/D3DPopTB.exe \
  --candidate build/word-clamp/word_clamp.exe \
  --ranges research/word-clamp-ranges.json --require-exact \
  > research/word-clamp-byteexact-report.json
```

The [raw report](word-clamp-byteexact-report.json) records:

- source SHA-256: `b93c2dd28b4c432efe58c0fb1f9457617eb265d73141356e6998a47ab0b5ed08`
- candidate SHA-256: `90145edeb93d6a1b3aa7ec6d9ac351c53e9e8e98e075c22aff3f341501b50c50`
- reference range: RVA `0x000e96d0`, 18 bytes
- candidate range: RVA `0x00001000`, 18 bytes
- result: `exact`, 18 matched, 0 unmatched reference, 0 unmatched candidate

This establishes function-byte equality only. The complete object layout, original names, source spelling, translation-unit membership, and final whole-image link order remain unverified, so `splits.csv` is unchanged.

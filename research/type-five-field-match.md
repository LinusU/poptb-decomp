# Type-five field predicate (`0x000de7b0`)

Status: **raw byte-exact**, 59/59 bytes. `TypeFiveFieldMatches` is a descriptive name; no historical symbol or translation-unit boundary is claimed.

## Reference evidence

The pinned GOG Direct3D image contains this 59-byte predicate at RVA `0x000de7b0`:

```text
mov eax, [esp+4]
cmp byte [eax+0x2b], 5
jne 0x000de7e8
mov cl, [eax+0xb2]
test cl, 0x3f
je 0x000de7d5
movsx ecx, byte [eax+0x2f]
cmp ecx, [esp+8]
jne 0x000de7e8
mov eax, 1
ret
0x000de7d5:
shr cl, 6
xor edx, edx
mov dl, cl
cmp edx, [esp+8]
jne 0x000de7e8
mov eax, 1
ret
0x000de7e8:
xor eax, eax
ret
```

The range is `[0x000de7b0, 0x000de7eb)`. Under the observed cdecl ABI the arguments are an object pointer and a `long` value. The function returns 1 only when:

- the byte at `+0x2b` is 5; and
- if any of the low six bits of `+0xb2` are set, the signed byte at `+0x2f` equals `value`; otherwise the high two bits of `+0xb2` equal `value`.

The adjacent routine at RVA `0x000de7f0` loads the `+0x2f` byte, shifts it left six, and stores it to `+0xb2`, independently supporting the packed-field relationship. A full direct-call scan found 37 callers.

## Reconstruction

The source is [`src/reconstructed/type_five_field_matches.c`](../src/reconstructed/type_five_field_matches.c):

```c
int TypeFiveFieldMatches(long object, long value)
{
    unsigned char *bytes = (unsigned char *)object;
    long field;

    if (bytes[0x2b] == 5) {
        if (bytes[0xb2] & 0x3f) {
            field = (signed char)bytes[0x2f];
            if (field == value)
                return 1;
        } else {
            field = bytes[0xb2] >> 6;
            if (field == value)
                return 1;
        }
    }
    return 0;
}
```

The positive outer guard is required for the shared zero-return tail. The `long field` temporaries prevent MSVC from turning the equalities into the branchless `sub/cmp/sbb/neg` sequence and preserve the reference's direct `cmp/jne` tests. The signed cast on `+0x2f` produces `movsx`. No assembly or synthetic callees are used.

## Build and raw comparison

The reference was verified first:

```sh
python3 tools/project.py verify-reference original/D3DPopTB.exe
# GOG102D3D: reference verified (815ba8a550f571c38b602cf3386f65aab942667a4a2d9c7096b3660deac2eacd)
```

The candidate used the pinned MSVC 4.2 `/O2 /MT` through Wibo 1.2.0. The ignored harness checks the packed-high-bit path, signed-byte path, and wrong-type path:

```sh
mkdir -p build/type-five-field-matches
cp src/reconstructed/type_five_field_matches.c build/type-five-field-matches/
cp local/type_five_field_matches_harness.c build/type-five-field-matches/
msvc=$(pwd)/local/msvc-src
runner=$(pwd)/local/wibo
INCLUDE=$("$runner" path -w "$msvc/include")
LIB=$("$runner" path -w "$msvc/lib")
PATH="$msvc/bin:$PATH"
export INCLUDE LIB PATH
"$runner" -C build/type-five-field-matches "$msvc/bin/CL.EXE" /nologo /c /O2 /MT \
  /Fotype_five_field_matches.obj type_five_field_matches.c
"$runner" -C build/type-five-field-matches "$msvc/bin/CL.EXE" /nologo /c /O2 /MT \
  /Fotype_five_field_matches_harness.obj type_five_field_matches_harness.c
"$runner" -C build/type-five-field-matches "$msvc/bin/LINK.EXE" /nologo /subsystem:console \
  /incremental:no /nodefaultlib /entry:main /map:type_five_field_matches.map \
  /out:type_five_field_matches.exe type_five_field_matches.obj type_five_field_matches_harness.obj
```

The linked map places `_TypeFiveFieldMatches` at candidate RVA `0x00001000`. The [range manifest](type-five-field-match-ranges.json) maps all 59 bytes. The strict command was:

```sh
python3 -m tools.compare_image_ranges original/D3DPopTB.exe \
  --candidate build/type-five-field-matches/type_five_field_matches.exe \
  --ranges research/type-five-field-match-ranges.json --require-exact \
  > research/type-five-field-match-byteexact-report.json
```

The [raw report](type-five-field-match-byteexact-report.json) records:

- source SHA-256: `57d47b3c6f7442c50e79e84d7ce5b39a0e7c0558c070275831ebe303d032a2ad`
- candidate SHA-256: `7f42dd3046849c44fd4fd8e4e1511929de4a302e7da5ff92525a763fdfedabe3`
- reference range: RVA `0x000de7b0`, 59 bytes
- candidate range: RVA `0x00001000`, 59 bytes
- result: `exact`, 59 matched, 0 unmatched reference, 0 unmatched candidate

This establishes function-byte equality only. The complete object layout, original names, source spelling, translation-unit membership, and final whole-image link order remain unverified, so `splits.csv` is unchanged.

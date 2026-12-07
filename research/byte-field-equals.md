# Byte-field equality predicate (`0x000f2460`)

Status: **raw byte-exact**, 24/24 bytes. `ByteFieldEquals` is a descriptive name; no historical symbol or translation-unit boundary is claimed.

## Reference evidence

The pinned GOG Direct3D image contains this 24-byte leaf at RVA `0x000f2460`:

```text
xor ecx, ecx
mov eax, [esp+4]
mov cl, [eax+0xaf]
sub ecx, [esp+8]
cmp ecx, 1
sbb eax, eax
neg eax
ret
```

The range is `[0x000f2460, 0x000f2478)`. Under the observed cdecl ABI, the first argument is an object pointer and the second is a `long` value. The function returns 1 exactly when the zero-extended byte at `+0xaf` equals that value, otherwise 0. The subtraction followed by `cmp ecx,1; sbb eax,eax; neg eax` is the compiler's unsigned-zero-test form.

The adjacent routines provide independent width evidence: RVA `0x000f2430` returns the byte at `+0xaf` in `al`, RVA `0x000f2440` stores the low byte of its second argument at `+0xaf`, and RVA `0x000f2480` is another getter for the same field. A full direct-call scan found 30 callers of the equality predicate.

## Reconstruction

The source is [`src/reconstructed/byte_field_equals.c`](../src/reconstructed/byte_field_equals.c):

```c
int ByteFieldEquals(long object, long value)
{
    return ((unsigned char *)object)[0xaf] == value;
}
```

The `unsigned char` view is required: it produces the zero-extending byte load into `cl` before the 32-bit subtraction. No assembly, globals, or callee stubs are used.

## Build and raw comparison

The reference was verified first:

```sh
python3 tools/project.py verify-reference original/D3DPopTB.exe
# GOG102D3D: reference verified (815ba8a550f571c38b602cf3386f65aab942667a4a2d9c7096b3660deac2eacd)
```

The candidate used the pinned MSVC 4.2 `/O2 /MT` through Wibo 1.2.0. The ignored harness keeps the function reachable and checks both equality outcomes:

```sh
mkdir -p build/byte-field-equals
cp src/reconstructed/byte_field_equals.c build/byte-field-equals/
cp local/byte_field_equals_harness.c build/byte-field-equals/
msvc=$(pwd)/local/msvc-src
runner=$(pwd)/local/wibo
INCLUDE=$("$runner" path -w "$msvc/include")
LIB=$("$runner" path -w "$msvc/lib")
PATH="$msvc/bin:$PATH"
export INCLUDE LIB PATH
"$runner" -C build/byte-field-equals "$msvc/bin/CL.EXE" /nologo /c /O2 /MT \
  /Fobyte_field_equals.obj byte_field_equals.c
"$runner" -C build/byte-field-equals "$msvc/bin/CL.EXE" /nologo /c /O2 /MT \
  /Fobyte_field_equals_harness.obj byte_field_equals_harness.c
"$runner" -C build/byte-field-equals "$msvc/bin/LINK.EXE" /nologo /subsystem:console \
  /incremental:no /nodefaultlib /entry:main /map:byte_field_equals.map \
  /out:byte_field_equals.exe byte_field_equals.obj byte_field_equals_harness.obj
```

The linked map places `_ByteFieldEquals` at candidate RVA `0x00001000`. The [range manifest](byte-field-equals-ranges.json) maps the full 24-byte interval. The strict command was:

```sh
python3 -m tools.compare_image_ranges original/D3DPopTB.exe \
  --candidate build/byte-field-equals/byte_field_equals.exe \
  --ranges research/byte-field-equals-ranges.json --require-exact \
  > research/byte-field-equals-byteexact-report.json
```

The [raw report](byte-field-equals-byteexact-report.json) records:

- source SHA-256: `9d770fa13562cd9effcd9d3ccac1c632521aeb04ca9d71a9b0e1e0acf911aa2b`
- candidate SHA-256: `ad4863684286160ef9eefbacd753d30527bd258200f17eaf9cc9437571c0a1a4`
- reference range: RVA `0x000f2460`, 24 bytes
- candidate range: RVA `0x00001000`, 24 bytes
- result: `exact`, 24 matched, 0 unmatched reference, 0 unmatched candidate

This establishes function-byte equality only. The containing object type, original names, source spelling, translation-unit membership, and final whole-image link order remain unverified, so `splits.csv` is unchanged.

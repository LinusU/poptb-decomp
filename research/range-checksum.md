# Range checksum (`0x0009afb0`)

Status: **raw byte-exact**, 48/48 bytes. `ChecksumRange` is a descriptive name; no historical symbol or translation-unit boundary is claimed.

## Reference evidence

The pinned GOG Direct3D image contains this 48-byte loop at RVA `0x0009afb0`:

```text
push ebx
xor eax, eax
mov edx, [esp+8]
mov ecx, [esp+0x0c]
cmp edx, ecx
jae 0x0009afde
0x0009afbf:
add eax, [edx]
add edx, 4
cmp edx, ecx
jb 0x0009afbf
cmp edx, ecx
jbe 0x0009afde
sub edx, 4
cmp edx, ecx
jae 0x0009afde
0x0009afd3:
xor ebx, ebx
mov bl, [edx]
inc edx
add eax, ebx
cmp edx, ecx
jb 0x0009afd3
0x0009afde:
pop ebx
ret
```

The range is `[0x0009afb0, 0x0009afe0)`. Under the observed cdecl ABI the arguments are `start` and `end` pointers. The function accumulates little-endian dwords while `start < end`. If that loop advances past `end`, it rewinds four bytes and adds the remaining bytes individually.

The tail behavior is intentionally preserved. With fewer than four bytes left, the first loop still reads a dword beyond `end`, then the tail rewinds and adds the remaining bytes again. This is not a bounds-safe conventional checksum, but changing it would change the original behavior and bytes.

A full direct-call scan found callers at RVAs `0x00042fd5`, `0x00042fe9`, `0x00042ffd`, and `0x00043011`. The callers pass fixed memory ranges and add the returned values into a larger aggregate, supporting the checksum interpretation.

## Reconstruction

The source is [`src/reconstructed/range_checksum.c`](../src/reconstructed/range_checksum.c):

```c
long ChecksumRange(const unsigned char *start, const unsigned char *end)
{
    long sum = 0;
    const unsigned char *limit = end;
    const unsigned char *p = start;

    while ((unsigned long)p < (unsigned long)limit) {
        sum += *(const long *)p;
        p += 4;
    }
    if ((unsigned long)p > (unsigned long)limit) {
        p -= 4;
        while ((unsigned long)p < (unsigned long)limit) {
            sum += *p++;
        }
    }
    return sum;
}
```

The explicit `unsigned long` comparisons are required for the reference's `cmp edx, ecx` operand order and `jae`/`jb` polarity. Pointer-only comparisons compile to the opposite operand order. Declaring `limit` before `p` also preserves the reference register assignment. No assembly or synthetic callees are used.

## Build and raw comparison

The reference was verified first:

```sh
python3 tools/project.py verify-reference original/D3DPopTB.exe
# GOG102D3D: reference verified (815ba8a550f571c38b602cf3386f65aab942667a4a2d9c7096b3660deac2eacd)
```

The candidate used the pinned MSVC 4.2 `/O2 /MT` through Wibo 1.2.0. The ignored harness checks a 12-byte range against the three expected little-endian dword sums:

```sh
mkdir -p build/range-checksum
cp src/reconstructed/range_checksum.c build/range-checksum/
cp local/range_checksum_harness.c build/range-checksum/
msvc=$(pwd)/local/msvc-src
runner=$(pwd)/local/wibo
INCLUDE=$("$runner" path -w "$msvc/include")
LIB=$("$runner" path -w "$msvc/lib")
PATH="$msvc/bin:$PATH"
export INCLUDE LIB PATH
"$runner" -C build/range-checksum "$msvc/bin/CL.EXE" /nologo /c /O2 /MT \
  /Forange_checksum.obj range_checksum.c
"$runner" -C build/range-checksum "$msvc/bin/CL.EXE" /nologo /c /O2 /MT \
  /Forange_checksum_harness.obj range_checksum_harness.c
"$runner" -C build/range-checksum "$msvc/bin/LINK.EXE" /nologo /subsystem:console \
  /incremental:no /nodefaultlib /entry:main /map:range_checksum.map \
  /out:range_checksum.exe range_checksum.obj range_checksum_harness.obj
```

The linked map places `_ChecksumRange` at candidate RVA `0x00001000`. The [range manifest](range-checksum-ranges.json) maps all 48 bytes. The strict command was:

```sh
python3 -m tools.compare_image_ranges original/D3DPopTB.exe \
  --candidate build/range-checksum/range_checksum.exe \
  --ranges research/range-checksum-ranges.json --require-exact \
  > research/range-checksum-byteexact-report.json
```

The [raw report](range-checksum-byteexact-report.json) records:

- source SHA-256: `e2e8a5b0cc7075d97768175b931cc6226e250ac8984e3cc40ea0b6c5f9d53d4b`
- candidate SHA-256: `fb14fbf4c2a7f1e15dc514628b34c463350a9208422078420ad738522cea7b76`
- reference range: RVA `0x0009afb0`, 48 bytes
- candidate range: RVA `0x00001000`, 48 bytes
- result: `exact`, 48 matched, 0 unmatched reference, 0 unmatched candidate

This establishes function-byte equality only. The original name, source spelling, translation-unit membership, and final whole-image link order remain unverified, so `splits.csv` is unchanged.

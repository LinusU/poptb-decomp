# Byte range predicate (`0x000f5050`)

Status: **raw byte-exact**, 21/21 bytes. `ByteInRange` is a descriptive name; no historical symbol or translation-unit boundary is claimed.

## Reference evidence

The pinned GOG Direct3D image contains this 21-byte leaf at RVA `0x000f5050`:

```text
xor eax, eax
mov ecx, [esp+4]
mov al, [ecx]
cmp eax, 2
jl 0x000f5062
cmp eax, 0x11
jle 0x000f5064
0x000f5062:
xor eax, eax
0x000f5064:
ret
```

The range is `[0x000f5050, 0x000f5065)`. Under the observed cdecl ABI it takes one object pointer, zero-extends the byte at offset 0, and returns that value when it is in the inclusive range `[2, 0x11]`; otherwise it returns 0. The full `eax` zeroing identifies an `int` result rather than an `unsigned char` result.

A full direct-call scan found callers at RVAs `0x000cb94c`, `0x000cc807`, and `0x000cc845`.

## Reconstruction

The source is [`src/reconstructed/byte_in_range.c`](../src/reconstructed/byte_in_range.c):

```c
int ByteInRange(long object)
{
    int value = ((unsigned char *)object)[0];
    if (value >= 2 && value <= 0x11)
        return value;
    return 0;
}
```

The `int` temporary is required for the 32-bit `cmp eax` instructions. The positive combined guard produces the two forward branches to the shared zero return. An `unsigned char` return was rejected because it changed the final zeroing instruction to `xor al, al`, leaving one unmatched byte. No assembly or synthetic callees are used.

## Build and raw comparison

The reference was verified first:

```sh
python3 tools/project.py verify-reference original/D3DPopTB.exe
# GOG102D3D: reference verified (815ba8a550f571c38b602cf3386f65aab942667a4a2d9c7096b3660deac2eacd)
```

The candidate used the pinned MSVC 4.2 `/O2 /MT` through Wibo 1.2.0. The ignored harness checks below-range, both inclusive endpoints, and above-range inputs:

```sh
mkdir -p build/byte-in-range
cp src/reconstructed/byte_in_range.c build/byte-in-range/
cp local/byte_in_range_harness.c build/byte-in-range/
msvc=$(pwd)/local/msvc-src
runner=$(pwd)/local/wibo
INCLUDE=$("$runner" path -w "$msvc/include")
LIB=$("$runner" path -w "$msvc/lib")
PATH="$msvc/bin:$PATH"
export INCLUDE LIB PATH
"$runner" -C build/byte-in-range "$msvc/bin/CL.EXE" /nologo /c /O2 /MT \
  /Fobyte_in_range.obj byte_in_range.c
"$runner" -C build/byte-in-range "$msvc/bin/CL.EXE" /nologo /c /O2 /MT \
  /Fobyte_in_range_harness.obj byte_in_range_harness.c
"$runner" -C build/byte-in-range "$msvc/bin/LINK.EXE" /nologo /subsystem:console \
  /incremental:no /nodefaultlib /entry:main /map:byte_in_range.map \
  /out:byte_in_range.exe byte_in_range.obj byte_in_range_harness.obj
```

The linked map places `_ByteInRange` at candidate RVA `0x00001000`. The [range manifest](byte-range-ranges.json) maps all 21 bytes. The strict command was:

```sh
python3 -m tools.compare_image_ranges original/D3DPopTB.exe \
  --candidate build/byte-in-range/byte_in_range.exe \
  --ranges research/byte-range-ranges.json --require-exact \
  > research/byte-range-byteexact-report.json
```

The [raw report](byte-range-byteexact-report.json) records:

- source SHA-256: `e5c3d27a1b98d87290f1c8af2ff5a5236383f51cc21123efbba2f9674eee5c41`
- candidate SHA-256: `08d598e06886e8dbe20de601763326a1ec2bb57e423a04ecef58e89f0d3affc7`
- reference range: RVA `0x000f5050`, 21 bytes
- candidate range: RVA `0x00001000`, 21 bytes
- result: `exact`, 21 matched, 0 unmatched reference, 0 unmatched candidate

This establishes function-byte equality only. The original name, source spelling, translation-unit membership, and final whole-image link order remain unverified, so `splits.csv` is unchanged.

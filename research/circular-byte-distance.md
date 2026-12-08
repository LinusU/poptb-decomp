# Circular byte distance (`0x00061d40`)

Status: **raw byte-exact**, 35/35 bytes. `CircularByteDistance` is a descriptive name; no historical symbol or translation-unit boundary is claimed.

## Reference evidence

The pinned GOG Direct3D image contains this 35-byte leaf at RVA `0x00061d40`:

```text
mov edx, [esp+8]
mov ecx, [esp+4]
mov eax, edx
sub eax, ecx
jns 0x00061d52
sub ecx, edx
mov eax, ecx
0x00061d52:
cmp eax, 0x80
jle 0x00061d62
mov ecx, 0x100
sub ecx, eax
mov eax, ecx
0x00061d62:
ret
```

The range is `[0x00061d40,0x00061d63)`, followed by thirteen `int3` bytes before `0x00061d70`. Under the observed cdecl ABI both arguments are dword integers. The function forms their absolute difference and, if that difference exceeds `0x80`, subtracts it from `0x100`. For byte-valued circular coordinates this is the shorter wrapped distance; the function itself does not mask the inputs.

The pinned export records two references, both adjacent in the caller at `0x00061705` and `0x0006171b`. The caller zero-extends byte values before pushing them, discards eight bytes after each call, squares both results, and compares their sum with another value. This supports the circular byte-distance interpretation and confirms the two-argument cdecl form.

## Reconstruction

[`src/reconstructed/circular_byte_distance.c`](../src/reconstructed/circular_byte_distance.c) contains:

```c
long CircularByteDistance(long first, long second)
{
    long distance;

    distance = second - first;
    if (distance < 0)
        distance = first - second;
    if (distance > 0x80)
        distance = 0x100 - distance;
    return distance;
}
```

No assembly, globals, or callee stubs are used.

## Build and raw comparison

The candidate used pinned MSVC 4.2 `/O2 /MT` through Wibo 1.2.0. The ignored harness checks equal inputs, both subtraction orders, the exact half-circle boundary, and wraparound distances. The linked map places `_CircularByteDistance` at candidate RVA `0x00001000`. The strict command was:

```sh
python3 -m tools.compare_image_ranges original/D3DPopTB.exe \
  --candidate build/circular-byte-distance/circular_byte_distance.exe \
  --ranges research/circular-byte-distance-ranges.json --require-exact \
  > research/circular-byte-distance-byteexact-report.json
```

The [raw report](circular-byte-distance-byteexact-report.json) records source SHA-256 `8b5f97276d15bcc6d2feebb31e76ecc604cefb3af84cefc6547aa88ac76f19b3`, candidate SHA-256 `153b41557769c8c0e75c5c15e5adf537d2e5a1e7f9892c07e1d02ed1f4fa422c`, and an exact 35/35-byte result with zero unmatched bytes.

This establishes function-byte equality only. Exact input domains, original name, source spelling, translation-unit membership, and final whole-image link order remain unverified, so `splits.csv` is unchanged.

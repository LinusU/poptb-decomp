# Wide string length scan (`0x0015b680`)

Status: **raw byte-exact**, 24/24 bytes. `WideStringLength` is a descriptive name; no historical symbol or translation-unit boundary is claimed.

## Reference evidence

The pinned GOG Direct3D image contains this 24-byte leaf at RVA `0x0015b680`:

```text
mov ecx, [esp+4]
mov eax, ecx
0x0015b686:
mov edx, eax
add eax, 2
cmp word [edx], 0
jne 0x0015b686
sub eax, ecx
sar eax, 1
dec eax
ret
```

The range is `[0x0015b680,0x0015b698)`, followed by eight `int3` padding bytes before `0x0015b6a0`. Under the observed cdecl ABI the sole argument is a pointer to zero-terminated 16-bit elements. The loop post-increments the byte cursor by two while testing the previous word. The final byte difference is arithmetic-shifted by one and decremented, yielding the number of 16-bit elements before the terminator.

The pinned export records 22 references. A scan found the same 22 direct-call sites. At `0x0000faf2`, the caller passes a stack string, uses `add esp,4`, and computes `2*eax+8` from the result. At `0x0004a3f2`, the caller passes a constant string and adds 6 to the returned length. These uses confirm the one-argument cdecl form and integer length result.

## Reconstruction

[`src/reconstructed/wide_string_length.c`](../src/reconstructed/wide_string_length.c) contains:

```c
int WideStringLength(const unsigned short *text)
{
    const unsigned short *cursor;

    cursor = text;
    while (*cursor++)
        ;
    return cursor - text - 1;
}
```

The empty-loop post-increment is essential: it reproduces the reference's old/new pointer registers and final `-1` adjustment. No assembly, globals, or callee stubs are used.

## Build and raw comparison

The candidate used pinned MSVC 4.2 `/O2 /MT` through Wibo 1.2.0. The ignored harness checks empty, one-element, and three-element strings. The linked map places `_WideStringLength` at candidate RVA `0x00001000`. The strict command was:

```sh
python3 -m tools.compare_image_ranges original/D3DPopTB.exe \
  --candidate build/wide-string-length/wide_string_length.exe \
  --ranges research/wide-string-length-ranges.json --require-exact \
  > research/wide-string-length-byteexact-report.json
```

The [raw report](wide-string-length-byteexact-report.json) records source SHA-256 `132cf1027ed4e42113a55fc85ab7af2d364b0d96d4f5f3c220376c9b9b65193a`, candidate SHA-256 `6a8c7fafdbf6fdb2fd2f127da0d40dee65d8b9b1eb869dbaed4c4532ff11fb45`, and an exact 24/24-byte result with zero unmatched bytes.

This establishes function-byte equality only. The original name, exact element type, source spelling, translation-unit membership, and final whole-image link order remain unverified, so `splits.csv` is unchanged.

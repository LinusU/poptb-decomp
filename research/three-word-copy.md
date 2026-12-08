# Three-word copy (`0x00166f70`)

Status: **raw byte-exact**, 29/29 bytes. `CopyThreeWords` is a descriptive name; no historical symbol or translation-unit boundary is claimed.

## Reference evidence

The pinned GOG Direct3D image contains this 29-byte leaf at RVA `0x00166f70`:

```text
mov eax, [esp+8]
push esi
mov ecx, [esp+8]
mov edx, 3
0x00166f7e:
mov esi, [eax]
add eax, 4
mov [ecx], esi
add ecx, 4
dec edx
jne 0x00166f7e
pop esi
ret
```

The range is `[0x00166f70,0x00166f8d)`, followed by three `int3` bytes before `0x00166f90`. Under the observed cdecl ABI the first argument is a destination pointer and the second is a source pointer. The loop copies three dword elements forward. `esi` is only a temporary; it is restored before return.

The pinned export records two references. A scan found direct-call sites at `0x00167100` and `0x00167157`. Both pass the addresses of adjacent stack triples, invoke the function, and discard eight bytes with `add esp,8`, confirming the two-pointer cdecl form.

## Reconstruction

[`src/reconstructed/three_word_copy.c`](../src/reconstructed/three_word_copy.c) contains:

```c
void CopyThreeWords(unsigned long *destination, const unsigned long *source)
{
    const unsigned long *in = source;
    unsigned long *out = destination;
    int remaining = 3;

    do {
        *out++ = *in++;
    } while (--remaining);
}
```

The local pointer copy order and countdown loop are significant. Simpler `for` forms compiled to the same copy semantics but different argument/register ordering. No assembly, globals, or callee stubs are used.

## Build and raw comparison

The candidate used pinned MSVC 4.2 `/O2 /MT` through Wibo 1.2.0. The ignored harness verifies all three copied dwords. The linked map places `_CopyThreeWords` at candidate RVA `0x00001000`. The strict command was:

```sh
python3 -m tools.compare_image_ranges original/D3DPopTB.exe \
  --candidate build/three-word-copy/three_word_copy.exe \
  --ranges research/three-word-copy-ranges.json --require-exact \
  > research/three-word-copy-byteexact-report.json
```

The [raw report](three-word-copy-byteexact-report.json) records source SHA-256 `c70e58ec1886d766a69c1411a3ccd705befd3528b812326ae176a2d81f647a27`, candidate SHA-256 `ebcd65a6ede308d6053f46f6b11c55a73c1419ca5030d54c487f5dce048c3e4e`, and an exact 29/29-byte result with zero unmatched bytes.

This establishes function-byte equality only. The pointed-to object types, original name, source spelling, translation-unit membership, and final whole-image link order remain unverified, so `splits.csv` is unchanged.

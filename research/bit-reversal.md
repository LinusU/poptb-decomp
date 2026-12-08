# Width-limited bit reversal (`0x00150120`)

Status: **raw byte-exact**, 33/33 bytes. `ReverseBits` is a descriptive name; no historical symbol or translation-unit boundary is claimed.

## Reference evidence

The pinned GOG Direct3D image contains this 33-byte leaf at RVA `0x00150120`:

```text
push esi
xor eax, eax
mov ecx, [esp+8]
mov edx, [esp+0xc]
0x0015012b:
mov esi, ecx
dec edx
shr ecx, 1
and esi, 1
or eax, esi
add eax, eax
test edx, edx
jg 0x0015012b
shr eax, 1
pop esi
ret
```

The range is `[0x00150120,0x00150141)`, followed by fifteen `int3` bytes before `0x00150150`. Under the observed cdecl ABI the first argument is the input value and the second is a positive width. Each iteration takes the current low input bit before shifting the input right, inserts it into the accumulating result, doubles the result, and counts down the width. The final right shift removes the extra trailing shift. For positive widths this reverses the low `width` bits. A nonpositive width enters the loop once because the reference has no initial guard; callers are expected to provide a positive width.

The pinned export records one reference. A scan found the same direct-call site at `0x0014f2eb`. The caller pushes two dword arguments, invokes the function, stores the low 16 bits of the result, and discards eight bytes with `add esp,8`. This confirms the two-argument cdecl form.

## Reconstruction

[`src/reconstructed/bit_reversal.c`](../src/reconstructed/bit_reversal.c) contains:

```c
unsigned long ReverseBits(unsigned long value, long width)
{
    unsigned long result;
    unsigned long bit;

    result = 0;
    do {
        bit = value & 1;
        --width;
        value >>= 1;
        result |= bit;
        result += result;
    } while (width > 0);
    return result >> 1;
}
```

The explicit `bit` temporary and do-while shape are significant: they reproduce the reference's instruction ordering and lack of an initial width test. No assembly, globals, or callee stubs are used.

## Build and raw comparison

The candidate used pinned MSVC 4.2 `/O2 /MT` through Wibo 1.2.0. The ignored harness checks widths 1, 4, and 8, including a wider input whose low byte is reversed. The linked map places `_ReverseBits` at candidate RVA `0x00001000`. The strict command was:

```sh
python3 -m tools.compare_image_ranges original/D3DPopTB.exe \
  --candidate build/bit-reversal/bit_reversal.exe \
  --ranges research/bit-reversal-ranges.json --require-exact \
  > research/bit-reversal-byteexact-report.json
```

The [raw report](bit-reversal-byteexact-report.json) records source SHA-256 `6f21c35fd80de805e6cfddf3c54a95433901461f0fdd4d5f360ed406aa7ea562`, candidate SHA-256 `5978f8f5d4acdbfdb234e53aced28fc61da655994605be5f453cb71ae1c64570`, and an exact 33/33-byte result with zero unmatched bytes.

This establishes function-byte equality only. The exact argument semantics, original name, source spelling, translation-unit membership, and final whole-image link order remain unverified, so `splits.csv` is unchanged.

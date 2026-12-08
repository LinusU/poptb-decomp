# Low-zero bit count (`0x0017bb20`)

Status: **raw byte-exact**, 16/16 bytes. `CountLowZeroBits` is a descriptive name; no historical symbol or translation-unit boundary is claimed.

## Reference evidence

The pinned GOG Direct3D image contains this 16-byte leaf at RVA `0x0017bb20`:

```text
xor eax, eax
test cl, 1
jne 0x0017bb2f
0x0017bb27:
sar ecx, 1
inc eax
test cl, 1
je 0x0017bb27
0x0017bb2f:
ret
```

The range is `[0x0017bb20, 0x0017bb30)`. The next export entry begins immediately at `0x0017bb30`; there is no padding. The entry does not read a stack argument. Instead `ecx` is both input and shifted state, while `eax` is the count/result. For a nonzero input this counts low zero bits before the first set bit using an arithmetic signed shift. Input zero does not terminate because zero remains zero after the shift.

The pinned export records three references. A scan of executable sections for direct `call rel32` instructions targeting the entry found the same three sites, all in the immediately preceding routine. At `0x0017baaf`, `0x0017babb`, and `0x0017bac7`, the caller loads a dword directly into `ecx`, calls the leaf without pushing or later discarding an argument, and stores each `eax` result in consecutive output fields. This is direct register-argument evidence consistent with the MSVC `__fastcall` one-integer-argument convention.

## Toolchain flag evidence

The pinned MSVC 4.2 compiler produced two one-byte encoding variants:

- `/O2` emitted `sar ecx, 0x1` as bytes `c1 f9 01`, producing a 17-byte non-match.
- `/O1` emitted the reference's shorter `sar ecx` encoding `d1 f9`, producing the exact 16-byte function.

The repository's build documentation treats production optimization flags as hypotheses rather than a fixed `/O2` rule. The `/O1` result is therefore recorded as function-specific compile-flag evidence. No other part of the byte comparison is normalized.

## Reconstruction

The source is [`src/reconstructed/low_zero_bit_count.c`](../src/reconstructed/low_zero_bit_count.c):

```c
int __fastcall CountLowZeroBits(int value)
{
    int count;

    count = 0;
    while (!(value & 1)) {
        value >>= 1;
        ++count;
    }
    return count;
}
```

No assembly, globals, or callee stubs are used. Signedness is explicit because an unsigned right shift would require a logical-shift instruction. The arithmetic shift also means negative nonzero inputs terminate once sign propagation reaches a low set bit.

## Build and raw comparison

The candidate used pinned MSVC 4.2 `/O1 /MT` through Wibo 1.2.0. The ignored harness checks counts for low bits 0, 1, 3, and 30, the minimum signed integer, and a negative power of two:

```sh
mkdir -p build/low-zero-bit-count
cp src/reconstructed/low_zero_bit_count.c build/low-zero-bit-count/
cp local/low_zero_bit_count_harness.c build/low-zero-bit-count/
msvc=$(pwd)/local/msvc-src
runner=$(pwd)/local/wibo
INCLUDE=$("$runner" path -w "$msvc/include")
LIB=$("$runner" path -w "$msvc/lib")
PATH="$msvc/bin:$PATH"
export INCLUDE LIB PATH
"$runner" -C build/low-zero-bit-count "$msvc/bin/CL.EXE" /nologo /c /O1 /MT \
  /Folow_zero_bit_count.obj low_zero_bit_count.c
"$runner" -C build/low-zero-bit-count "$msvc/bin/CL.EXE" /nologo /c /O1 /MT \
  /Folow_zero_bit_count_harness.obj low_zero_bit_count_harness.c
"$runner" -C build/low-zero-bit-count "$msvc/bin/LINK.EXE" /nologo /subsystem:console \
  /incremental:no /nodefaultlib /entry:main /map:low_zero_bit_count.map \
  /out:low_zero_bit_count.exe low_zero_bit_count.obj low_zero_bit_count_harness.obj
```

The linked map places `@CountLowZeroBits@4` at candidate RVA `0x00001000`. The strict command was:

```sh
python3 -m tools.compare_image_ranges original/D3DPopTB.exe \
  --candidate build/low-zero-bit-count/low_zero_bit_count.exe \
  --ranges research/low-zero-bit-count-ranges.json --require-exact \
  > research/low-zero-bit-count-byteexact-report.json
```

The [raw report](low-zero-bit-count-byteexact-report.json) records source SHA-256 `4934b0c57a9087d32ea3de7551a3fad8bbccca011f087f5dfeafdbfef95995f7`, candidate SHA-256 `fdd1b294549f84803bb631889ece952e6d40f2117b9cc8b0e8aa3dab0289fabf`, and an exact 16/16-byte result with zero unmatched bytes.

This establishes function-byte equality only. The original name, exact production flag set beyond this diagnostic distinction, source spelling, translation-unit membership, and final whole-image link order remain unverified, so `splits.csv` is unchanged.

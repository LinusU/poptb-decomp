# `+0xa2` byte-field equality predicate (`0x000f24a0`)

Status: **raw byte-exact**, 24/24 bytes. `ByteFieldEqualsA2` is a descriptive name; no historical symbol or translation-unit boundary is claimed.

## Reference evidence

The pinned GOG Direct3D image contains a 24-byte leaf at RVA `0x000f24a0`:

```text
xor ecx, ecx
mov eax, [esp+4]
mov cl, [eax+0xa2]
sub ecx, [esp+8]
cmp ecx, 1
sbb eax, eax
neg eax
ret
```

The range is `[0x000f24a0, 0x000f24b8)`. Under the observed cdecl ABI it returns 1 exactly when the zero-extended byte at `+0xa2` equals its `long` second argument. This is the same operation stream as the `+0xaf` predicate at RVA `0x000f2460`, with only the field displacement changed.

The adjacent getter at RVA `0x000f2490` returns the `+0xa2` byte in `al`, and the setter at RVA `0x000f24c0` stores the low byte of its second argument there. A full direct-call scan found eight callers.

## Reconstruction

The source is [`src/reconstructed/byte_field_equals_a2.c`](../src/reconstructed/byte_field_equals_a2.c):

```c
int ByteFieldEqualsA2(long object, long value)
{
    return ((unsigned char *)object)[0xa2] == value;
}
```

The unsigned-byte view preserves the reference's zero-extending byte load before the 32-bit subtraction. No assembly, globals, or callee stubs are used.

## Build and raw comparison

The reference was verified with `python3 tools/project.py verify-reference original/D3DPopTB.exe`, producing the pinned SHA-256 `815ba8a550f571c38b602cf3386f65aab942667a4a2d9c7096b3660deac2eacd`.

The candidate used the pinned MSVC 4.2 `/O2 /MT` through Wibo 1.2.0. Build commands mirror the [first byte-field predicate](byte-field-equals.md), using `build/byte-field-equals-a2`, `byte_field_equals_a2.obj`, and `byte_field_equals_a2.exe`. The ignored harness checks both equality outcomes.

The linked map places `_ByteFieldEqualsA2` at candidate RVA `0x00001000`. The [range manifest](byte-field-equals-a2-ranges.json) maps all 24 bytes. The strict command was:

```sh
python3 -m tools.compare_image_ranges original/D3DPopTB.exe \
  --candidate build/byte-field-equals-a2/byte_field_equals_a2.exe \
  --ranges research/byte-field-equals-a2-ranges.json --require-exact \
  > research/byte-field-equals-a2-byteexact-report.json
```

The [raw report](byte-field-equals-a2-byteexact-report.json) records:

- source SHA-256: `cc0110927bce36b2662517e3c9cef28634503ad863754810d8d36711a71b8553`
- candidate SHA-256: `aeebdb9b9db298c1edc415e129f9e0f5bfeeef04ed29c6da5dd4fc5a9a7a7648`
- reference range: RVA `0x000f24a0`, 24 bytes
- candidate range: RVA `0x00001000`, 24 bytes
- result: `exact`, 24 matched, 0 unmatched reference, 0 unmatched candidate

This establishes function-byte equality only. The containing object type, original names, source spelling, translation-unit membership, and final whole-image link order remain unverified, so `splits.csv` is unchanged.

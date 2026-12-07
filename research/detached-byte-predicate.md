# Nested byte-field predicate (`0x000baaf0`)

Status: **raw byte-exact**, 27/27 bytes. `DetachedWithDifferentByte` is a descriptive name; no historical symbol or translation-unit boundary is claimed.

## Reference evidence

The pinned GOG Direct3D image contains this 27-byte leaf at RVA `0x000baaf0`:

```text
xor al, al
mov ecx, [esp+4]
cmp byte [ecx+0x9e], 4
jne 0x000bab0a
mov dl, [esp+8]
cmp byte [ecx+0x2f], dl
je 0x000bab0a
mov al, 1
ret
```

The range is `[0x000baaf0, 0x000bab0b)`. Under the observed cdecl ABI the arguments are an object pointer and a byte value. The unsigned-char result is 1 exactly when `byte[+0x9e] == 4` and `byte[+0x2f] != value`; both failing conditions branch to the same zero-result return.

A full direct-call scan found callers at RVAs `0x0004ef67` and `0x0004f2ad`.

## Reconstruction

The source is [`src/reconstructed/detached_byte_predicate.c`](../src/reconstructed/detached_byte_predicate.c):

```c
unsigned char DetachedWithDifferentByte(long object, unsigned char value)
{
    unsigned char result = 0;
    unsigned char *bytes = (unsigned char *)object;

    if (bytes[0x9e] == 4) {
        if (bytes[0x2f] != value)
            result = 1;
    }
    return result;
}
```

Two formulation details are required. The shared `result` variable produces the single zero-return tail instead of separate early returns. Declaring `result` before `bytes` makes MSVC emit the reference's initial `xor al, al` before loading the object pointer; reversing the declarations swaps those first two instructions. No assembly or synthetic callees are used.

## Build and raw comparison

The reference was verified first:

```sh
python3 tools/project.py verify-reference original/D3DPopTB.exe
# GOG102D3D: reference verified (815ba8a550f571c38b602cf3386f65aab942667a4a2d9c7096b3660deac2eacd)
```

The candidate used the pinned MSVC 4.2 `/O2 /MT` through Wibo 1.2.0. The ignored harness checks all three outcomes: equal byte, different byte, and wrong `+0x9e` value:

```sh
mkdir -p build/detached-byte-predicate
cp src/reconstructed/detached_byte_predicate.c build/detached-byte-predicate/
cp local/detached_byte_predicate_harness.c build/detached-byte-predicate/
msvc=$(pwd)/local/msvc-src
runner=$(pwd)/local/wibo
INCLUDE=$("$runner" path -w "$msvc/include")
LIB=$("$runner" path -w "$msvc/lib")
PATH="$msvc/bin:$PATH"
export INCLUDE LIB PATH
"$runner" -C build/detached-byte-predicate "$msvc/bin/CL.EXE" /nologo /c /O2 /MT \
  /Fodetached_byte_predicate.obj detached_byte_predicate.c
"$runner" -C build/detached-byte-predicate "$msvc/bin/CL.EXE" /nologo /c /O2 /MT \
  /Fodetached_byte_predicate_harness.obj detached_byte_predicate_harness.c
"$runner" -C build/detached-byte-predicate "$msvc/bin/LINK.EXE" /nologo /subsystem:console \
  /incremental:no /nodefaultlib /entry:main /map:detached_byte_predicate.map \
  /out:detached_byte_predicate.exe detached_byte_predicate.obj detached_byte_predicate_harness.obj
```

The linked map places `_DetachedWithDifferentByte` at candidate RVA `0x00001000`. The [range manifest](detached-byte-predicate-ranges.json) maps all 27 bytes. The strict command was:

```sh
python3 -m tools.compare_image_ranges original/D3DPopTB.exe \
  --candidate build/detached-byte-predicate/detached_byte_predicate.exe \
  --ranges research/detached-byte-predicate-ranges.json --require-exact \
  > research/detached-byte-predicate-byteexact-report.json
```

The [raw report](detached-byte-predicate-byteexact-report.json) records:

- source SHA-256: `40678d82ebe4b418f868e5b049e72c17b3e0a49b03539513bb19d7605d03bd17`
- candidate SHA-256: `8eeda23f4070ca8b5e0d10112eef7095b332c30e5fb7648e657b49e51bb6d499`
- reference range: RVA `0x000baaf0`, 27 bytes
- candidate range: RVA `0x00001000`, 27 bytes
- result: `exact`, 27 matched, 0 unmatched reference, 0 unmatched candidate

This establishes function-byte equality only. The complete object layout, original names, source spelling, translation-unit membership, and final whole-image link order remain unverified, so `splits.csv` is unchanged.

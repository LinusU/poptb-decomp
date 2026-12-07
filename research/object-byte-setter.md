# Object byte setter (`0x000f2220`)

Status: **raw byte-exact**, 59/59 bytes. `SetObjectBytes`, `ObjectBytes`, and `BytePair` are descriptive names; no historical symbol or translation-unit boundary is claimed.

## Reference evidence

The pinned GOG Direct3D image contains this 59-byte routine at RVA `0x000f2220`:

```text
mov al, [esp+8]
mov ecx, [esp+4]
mov dl, [esp+0x0c]
sub esp, 4
mov [ecx+0x5bb], al
mov [ecx+0x5bc], dl
mov eax, [esp+0x14]
mov dl, [esp+0x18]
mov [esp+2], al
mov [esp+3], dl
mov ax, [esp+2]
mov [ecx+0x5ae], ax
add esp, 4
ret
```

The range is `[0x000f2220, 0x000f225b)`. Under the observed cdecl ABI the arguments are an object pointer, two byte values, and two `long` values whose low bytes are used. The routine:

1. stores the first byte at `+0x5bb`;
2. stores the second byte at `+0x5bc`;
3. writes the low byte of the fourth argument and the low byte of the fifth argument into a two-byte stack temporary;
4. reloads that temporary as a word and stores it at `+0x5ae`.

A full direct-call scan found one caller at RVA `0x00091557`.

## Reconstruction

The source is [`src/reconstructed/object_bytes.c`](../src/reconstructed/object_bytes.c):

```c
union BytePair {
    struct { unsigned char lo; unsigned char hi; } bytes;
    unsigned short word;
};

void SetObjectBytes(ObjectBytes *object, unsigned char a, unsigned char b,
                    long c, long d)
{
    union BytePair pair;

    object->byte_5bb = a;
    object->byte_5bc = b;
    pair.bytes.lo = (unsigned char)c;
    pair.bytes.hi = (unsigned char)d;
    object->word_5ae = pair.word;
}
```

The union is required to reproduce the stack temporary and word reload. A direct shift/or expression compiles to a different register-only sequence. The object structure models only the observed fields, not the complete object. No assembly or synthetic callees are used.

## Build and raw comparison

The reference was verified first:

```sh
python3 tools/project.py verify-reference original/D3DPopTB.exe
# GOG102D3D: reference verified (815ba8a550f571c38b602cf3386f65aab942667a4a2d9c7096b3660deac2eacd)
```

The candidate used the pinned MSVC 4.2 `/O2 /MT` through Wibo 1.2.0. The ignored harness checks both byte stores and the packed word:

```sh
mkdir -p build/object-bytes
cp src/reconstructed/object_bytes.c build/object-bytes/
cp local/object_bytes_harness.c build/object-bytes/
msvc=$(pwd)/local/msvc-src
runner=$(pwd)/local/wibo
INCLUDE=$("$runner" path -w "$msvc/include")
LIB=$("$runner" path -w "$msvc/lib")
PATH="$msvc/bin:$PATH"
export INCLUDE LIB PATH
"$runner" -C build/object-bytes "$msvc/bin/CL.EXE" /nologo /c /O2 /MT \
  /Foobject_bytes.obj object_bytes.c
"$runner" -C build/object-bytes "$msvc/bin/CL.EXE" /nologo /c /O2 /MT \
  /Foobject_bytes_harness.obj object_bytes_harness.c
"$runner" -C build/object-bytes "$msvc/bin/LINK.EXE" /nologo /subsystem:console \
  /incremental:no /nodefaultlib /entry:main /map:object_bytes.map \
  /out:object_bytes.exe object_bytes.obj object_bytes_harness.obj
```

The linked map places `_SetObjectBytes` at candidate RVA `0x00001000`. The [range manifest](object-byte-setter-ranges.json) maps all 59 bytes. The strict command was:

```sh
python3 -m tools.compare_image_ranges original/D3DPopTB.exe \
  --candidate build/object-bytes/object_bytes.exe \
  --ranges research/object-byte-setter-ranges.json --require-exact \
  > research/object-byte-setter-byteexact-report.json
```

The [raw report](object-byte-setter-byteexact-report.json) records:

- source SHA-256: `853c5e497afde1dcaea14edc765bc46e3a3ab984c208f1105e6b8cb170922d54`
- candidate SHA-256: `ca2942ddc3851cadaa382303d357fb08d213eaa64ca0fa421229fbfdc0c3b712`
- reference range: RVA `0x000f2220`, 59 bytes
- candidate range: RVA `0x00001000`, 59 bytes
- result: `exact`, 59 matched, 0 unmatched reference, 0 unmatched candidate

This establishes function-byte equality only. The complete object layout, original names, source spelling, translation-unit membership, and final whole-image link order remain unverified, so `splits.csv` is unchanged.

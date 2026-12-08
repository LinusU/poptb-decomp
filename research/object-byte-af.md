# Conditional +0xaf byte setter (`0x00008d00`)

Status: **raw byte-exact**, 20/20 bytes. `SetObjectByteAf` and `ObjectWithByteAf` are descriptive names; no historical symbol or translation-unit boundary is claimed.

## Reference evidence

The pinned GOG Direct3D image contains this 20-byte leaf at RVA `0x00008d00`:

```text
mov cl, [esp+8]
cmp cl, 0xff
je 0x00008d13
mov eax, [esp+4]
mov [eax+0xaf], cl
0x00008d13:
ret
```

The range is `[0x00008d00, 0x00008d14)`. The next export entry is RVA `0x00008d20`; twelve `int3` padding bytes separate the two entries. Under the observed cdecl ABI the arguments are an object pointer and a byte value. The byte value `0xff` is a sentinel that suppresses the store. Any other value is written to the unsigned-byte field at object offset `+0xaf`. The object pointer is only dereferenced after the sentinel branch.

The adjacent routine at RVA `0x00008cb0` has an independent copy of the same tail logic: it loads its second byte argument, compares it with `0xff`, and conditionally stores it at `[esi+0xaf]`. That neighboring evidence supports the field width and sentinel interpretation without establishing a shared historical source file.

The pinned export records three references to `0x00008d00`. A scan of executable sections for direct `call rel32` instructions targeting the entry found exactly these three sites, each confirmed in context:

- `0x0004f4f3`: `push ebx; push ebp; call 0x00008d00`, followed by `add esp,8`
- `0x000ba4d9`: loads `al` from `[esi+0xa0]`, then `push eax; push edi; call 0x00008d00`, followed by `add esp,8`
- `0x0010f8a5`: loads `al` from `[esi+0x2f]`, then `push eax; push ebp; call 0x00008d00`, followed by `add esp,8`

Because C calls push arguments right to left, the second push is the object pointer and the first push is the byte-value argument in each case.

## Reconstruction

The source is [`src/reconstructed/object_byte_af.c`](../src/reconstructed/object_byte_af.c):

```c
void SetObjectByteAf(ObjectWithByteAf *object, unsigned char value)
{
    if (value != 0xff)
        object->byte_af = value;
}
```

The packed structure contains only the observed prefix through `+0xaf`; it is not a claim about the complete object layout. The unsigned-char parameter is required to produce the byte load from the stack and the byte comparison. No assembly, globals, or callee stubs are used.

## Build and raw comparison

The reference was verified first:

```sh
python3 tools/project.py verify-reference original/D3DPopTB.exe
# GOG102D3D: reference verified (815ba8a550f571c38b602cf3386f65aab942667a4a2d9c7096b3660deac2eacd)
```

The candidate used the pinned MSVC 4.2 `/O2 /MT` through Wibo 1.2.0. The ignored harness keeps the function reachable and checks the sentinel, storing, and post-sentinel cases:

```sh
mkdir -p build/object-byte-af
cp src/reconstructed/object_byte_af.c build/object-byte-af/
cp local/object_byte_af_harness.c build/object-byte-af/
msvc=$(pwd)/local/msvc-src
runner=$(pwd)/local/wibo
INCLUDE=$("$runner" path -w "$msvc/include")
LIB=$("$runner" path -w "$msvc/lib")
PATH="$msvc/bin:$PATH"
export INCLUDE LIB PATH
"$runner" -C build/object-byte-af "$msvc/bin/CL.EXE" /nologo /c /O2 /MT \
  /Foobject_byte_af.obj object_byte_af.c
"$runner" -C build/object-byte-af "$msvc/bin/CL.EXE" /nologo /c /O2 /MT \
  /Foobject_byte_af_harness.obj object_byte_af_harness.c
"$runner" -C build/object-byte-af "$msvc/bin/LINK.EXE" /nologo /subsystem:console \
  /incremental:no /nodefaultlib /entry:main /map:object_byte_af.map \
  /out:object_byte_af.exe object_byte_af.obj object_byte_af_harness.obj
```

The linked map places `_SetObjectByteAf` at candidate RVA `0x00001000`. The [range manifest](object-byte-af-ranges.json) maps the full 20-byte interval. The strict command was:

```sh
python3 -m tools.compare_image_ranges original/D3DPopTB.exe \
  --candidate build/object-byte-af/object_byte_af.exe \
  --ranges research/object-byte-af-ranges.json --require-exact \
  > research/object-byte-af-byteexact-report.json
```

The [raw report](object-byte-af-byteexact-report.json) records:

- source SHA-256: `aca85ba4d9875152d4763f2d4e30aba2e8f1825b9090c613a0ba74fa914889ff`
- candidate SHA-256: `51073c620f62081ebc8229458089f556c3b472162c7b9a65a68fd35a4dd177dd`
- reference range: RVA `0x00008d00`, 20 bytes
- candidate range: RVA `0x00001000`, 20 bytes
- result: `exact`, 20 matched, 0 unmatched reference, 0 unmatched candidate

This establishes function-byte equality only. The complete object layout, original names, source spelling, translation-unit membership, and final whole-image link order remain unverified, so `splits.csv` is unchanged.

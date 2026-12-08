# Guarded object byte write at +0xa0 (`0x000ba5b0`)

Status: **raw byte-exact**, 20/20 bytes. `SetObjectByteA0` and `ObjectWithByteA0` are descriptive names; no historical symbol or translation-unit boundary is claimed.

## Reference evidence

The pinned GOG Direct3D image contains this 20-byte leaf at RVA `0x000ba5b0`:

```text
mov cl, [esp+8]
cmp cl, 0xff
je 0x000ba5c3
mov eax, [esp+4]
mov [eax+0xa0], cl
0x000ba5c3:
ret
```

The range is `[0x000ba5b0, 0x000ba5c4)`. The next export entry is RVA `0x000ba5d0`; twelve `int3` padding bytes separate the entries. Under the observed cdecl ABI the first argument is an object pointer and the second is a byte value. The value is written to byte `+0xa0` only when it is not `0xff`; `0xff` acts as a no-change sentinel.

The pinned export records three references. A scan of executable sections for direct `call rel32` instructions targeting the entry found the same three sites. At `0x00008c30`, a caller loads byte `+0xaf` from `ebx` into `al`, pushes it as the value, pushes object `esi`, invokes this function, and discards both arguments with `add esp,8`. At `0x0000941c`, the same `+0xaf`-to-`+0xa0` propagation pattern occurs with a different object pointer. At `0x0010f8e3`, byte `+0x2f` from `esi` is passed for object `edi`. These sites confirm the two-argument cdecl form and show that the sentinel behavior is meaningful when copying state between objects.

## Reconstruction

The source is [`src/reconstructed/object_byte_a0.c`](../src/reconstructed/object_byte_a0.c):

```c
void SetObjectByteA0(ObjectWithByteA0 *object, unsigned char value)
{
    if (value != 0xff)
        object->byte_a0 = value;
}
```

The packed structure models only the observed byte prefix, not the complete object layout. This is the same source shape as the verified sibling setter for byte `+0xaf` at RVA `0x00008d00`; the different field offset is explicit evidence here. No assembly, globals, or callee stubs are used.

## Build and raw comparison

The candidate used pinned MSVC 4.2 `/O2 /MT` through Wibo 1.2.0. The ignored harness checks the `0xff` no-change case, zero, positive high-bit-clear data, and high-bit-set data:

```sh
mkdir -p build/object-byte-a0
cp src/reconstructed/object_byte_a0.c build/object-byte-a0/
cp local/object_byte_a0_harness.c build/object-byte-a0/
msvc=$(pwd)/local/msvc-src
runner=$(pwd)/local/wibo
INCLUDE=$("$runner" path -w "$msvc/include")
LIB=$("$runner" path -w "$msvc/lib")
PATH="$msvc/bin:$PATH"
export INCLUDE LIB PATH
"$runner" -C build/object-byte-a0 "$msvc/bin/CL.EXE" /nologo /c /O2 /MT \
  /Foobject_byte_a0.obj object_byte_a0.c
"$runner" -C build/object-byte-a0 "$msvc/bin/CL.EXE" /nologo /c /O2 /MT \
  /Foobject_byte_a0_harness.obj object_byte_a0_harness.c
"$runner" -C build/object-byte-a0 "$msvc/bin/LINK.EXE" /nologo /subsystem:console \
  /incremental:no /nodefaultlib /entry:main /map:object_byte_a0.map \
  /out:object_byte_a0.exe object_byte_a0.obj object_byte_a0_harness.obj
```

The linked map places `_SetObjectByteA0` at candidate RVA `0x00001000`. The strict command was:

```sh
python3 -m tools.compare_image_ranges original/D3DPopTB.exe \
  --candidate build/object-byte-a0/object_byte_a0.exe \
  --ranges research/object-byte-a0-ranges.json --require-exact \
  > research/object-byte-a0-byteexact-report.json
```

The [raw report](object-byte-a0-byteexact-report.json) records source SHA-256 `604c4fbb0eb4e1b67def1b1994b510abe10a52d7e9c8f09b95a395c908bdac0e`, candidate SHA-256 `3b764340bcfe7bfbe1e16477c6c64a1eedf34407f6c97dd074964a8ee404ea3b`, and an exact 20/20-byte result with zero unmatched bytes.

This establishes function-byte equality only. The complete object layout, original name, source spelling, translation-unit membership, and final whole-image link order remain unverified, so `splits.csv` is unchanged.

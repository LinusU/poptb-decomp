# Object byte/flag setter (`0x000f2440`)

Status: **raw byte-exact**, 30/30 bytes. `SetObjectByteAfFlags` and `ObjectWithByteAfFlags` are descriptive names; no historical symbol or translation-unit boundary is claimed.

## Reference evidence

The pinned GOG Direct3D image contains this 30-byte leaf at RVA `0x000f2440`:

```text
mov ecx, [esp+8]
mov eax, [esp+4]
and byte [eax+0x7f], 0xfe
mov [eax+0xaf], cl
test ecx, ecx
jne 0x000f245d
and dword [eax+0x14], 0xffffdfff
0x000f245d:
ret
```

The range is `[0x000f2440, 0x000f245e)`. The next export entry is the byte-field equality predicate at RVA `0x000f2460`; two `int3` padding bytes separate the entries. Under the observed cdecl ABI the arguments are an object pointer and a full 32-bit `long` value. The function clears bit 0 of the byte at `+0x7f` and stores the low byte of the value at `+0xaf`. The zero test uses the full 32-bit value, not the truncated byte. Only when the full value is zero does it clear bit `0x2000` in the dword at `+0x14` by applying mask `0xffffdfff`.

The neighboring routines give independent context for the same object field. RVA `0x000f2430` returns the byte at `+0xaf`; RVA `0x000f2460` is the reconstructed equality predicate for that field; RVA `0x000f2480` is another byte getter. Those associations support field-width interpretation but do not establish historical translation-unit membership.

The pinned export records 29 references to `0x000f2440`. A scan of executable sections for direct `call rel32` instructions targeting the entry also found 29 sites. Representative confirmed call sites include:

- `0x000c619c`: pushes a dword local value, then object `esi`, and follows the call with `add esp,8`
- `0x000c6455`: pushes immediate zero, then object `edi`, and follows the call with `add esp,8`
- `0x000c966d`: pushes `ebp`, then object `edi`, and follows the call with `add esp,8`

Because C calls push arguments right to left, the second push is the object pointer and the first push is the 32-bit value argument.

## Reconstruction

The source is [`src/reconstructed/object_byte_af_flags.c`](../src/reconstructed/object_byte_af_flags.c):

```c
void SetObjectByteAfFlags(ObjectWithByteAfFlags *object, long value)
{
    object->byte_af = (unsigned char)value;
    object->byte_7f &= 0xfe;
    if (value == 0)
        object->flags_14 &= 0xffffdfff;
}
```

The packed structure contains only the observed fields through `+0xaf`; it is not a claim about the complete object layout. The `long` parameter is required for the full-dword load and zero test, while the explicit unsigned-char conversion produces the byte store. Writing the byte store before the independent bit clear is the formulation that reproduces MSVC's reference load order; the compiler still emits the bit clear before the store, as in the reference. No assembly, globals, or callee stubs are used.

## Build and raw comparison

The reference was verified first:

```sh
python3 tools/project.py verify-reference original/D3DPopTB.exe
# GOG102D3D: reference verified (815ba8a550f571c38b602cf3386f65aab942667a4a2d9c7096b3660deac2eacd)
```

The candidate used the pinned MSVC 4.2 `/O2 /MT` through Wibo 1.2.0. The ignored harness keeps the function reachable and checks a nonzero value, exact zero, and a nonzero value whose low byte is zero:

```sh
mkdir -p build/object-byte-af-flags
cp src/reconstructed/object_byte_af_flags.c build/object-byte-af-flags/
cp local/object_byte_af_flags_harness.c build/object-byte-af-flags/
msvc=$(pwd)/local/msvc-src
runner=$(pwd)/local/wibo
INCLUDE=$("$runner" path -w "$msvc/include")
LIB=$("$runner" path -w "$msvc/lib")
PATH="$msvc/bin:$PATH"
export INCLUDE LIB PATH
"$runner" -C build/object-byte-af-flags "$msvc/bin/CL.EXE" /nologo /c /O2 /MT \
  /Foobject_byte_af_flags.obj object_byte_af_flags.c
"$runner" -C build/object-byte-af-flags "$msvc/bin/CL.EXE" /nologo /c /O2 /MT \
  /Foobject_byte_af_flags_harness.obj object_byte_af_flags_harness.c
"$runner" -C build/object-byte-af-flags "$msvc/bin/LINK.EXE" /nologo /subsystem:console \
  /incremental:no /nodefaultlib /entry:main /map:object_byte_af_flags.map \
  /out:object_byte_af_flags.exe object_byte_af_flags.obj object_byte_af_flags_harness.obj
```

The linked map places `_SetObjectByteAfFlags` at candidate RVA `0x00001000`. The [range manifest](object-byte-af-flags-ranges.json) maps the full 30-byte interval. The strict command was:

```sh
python3 -m tools.compare_image_ranges original/D3DPopTB.exe \
  --candidate build/object-byte-af-flags/object_byte_af_flags.exe \
  --ranges research/object-byte-af-flags-ranges.json --require-exact \
  > research/object-byte-af-flags-byteexact-report.json
```

The [raw report](object-byte-af-flags-byteexact-report.json) records:

- source SHA-256: `26147f403664528f87781881f8e5c405d926dcd0ed0ff40a3149f0aacba0c477`
- candidate SHA-256: `41511e020d7f410f69adda5954aecdd715d67c8698e1e36bf14884844545a1c8`
- reference range: RVA `0x000f2440`, 30 bytes
- candidate range: RVA `0x00001000`, 30 bytes
- result: `exact`, 30 matched, 0 unmatched reference, 0 unmatched candidate

This establishes function-byte equality only. The complete object layout, original names, source spelling, translation-unit membership, and final whole-image link order remain unverified, so `splits.csv` is unchanged.

# Guarded +0xb0 byte setter (`0x000da0d0`)

Status: **raw byte-exact**, 26/26 bytes. `SetObjectByteB0` and `ObjectWithByteB0` are descriptive names; no historical symbol or translation-unit boundary is claimed.

## Reference evidence

The pinned GOG Direct3D image contains this 26-byte leaf at RVA `0x000da0d0`:

```text
mov eax, [esp+4]
cmp byte [eax+0x2f], 0xff
je 0x000da0e9
mov cl, [esp+8]
cmp cl, 0xff
je 0x000da0e9
mov [eax+0xb0], cl
0x000da0e9:
ret
```

The range is `[0x000da0d0, 0x000da0ea)`. The next export entry is RVA `0x000da0f0`; six `int3` padding bytes separate the two entries. Under the observed cdecl ABI the arguments are an object pointer and a byte value. The store is suppressed when the object's unsigned-byte field at `+0x2f` is `0xff` or when the value argument is `0xff`. Otherwise the value is written to the unsigned-byte field at `+0xb0`.

The preceding routine at RVA `0x000da080` contains the same guard-and-store tail after its earlier arithmetic: it tests `[eax+0x2f]` against `0xff`, tests its byte argument against `0xff`, and conditionally writes `[eax+0xb0]`. That adjacent copy independently supports the field widths and branch structure without establishing a shared historical source file.

The pinned export records five references to `0x000da0d0`. A scan of executable sections for direct `call rel32` instructions targeting the entry found exactly these five sites, each confirmed in context:

- `0x0004f3e0`: `push ebx; push ebp; call 0x000da0d0`, followed by `add esp,8`
- `0x0010e5dc`: loads `al` from `[esi+0x2f]`, then `push eax; push edi; call 0x000da0d0`, followed by `add esp,8`
- `0x001115a9`: loads `al` from `[esi+0x2f]`, then `push eax; push ebx; call 0x000da0d0`, followed by `add esp,8`
- `0x001120c3`: loads `al` from `[esi+0x2f]`, then `push eax; push edi; call 0x000da0d0`, followed by `add esp,8`
- `0x00112199`: loads `al` from `[esi+0x2f]` for the value argument, computes a table object pointer in `eax`, then `push eax; call 0x000da0d0`, followed by `add esp,8`

Because C calls push arguments right to left, the second push is the object pointer and the first push is the byte-value argument in each case.

## Reconstruction

The source is [`src/reconstructed/object_byte_b0.c`](../src/reconstructed/object_byte_b0.c):

```c
void SetObjectByteB0(ObjectWithByteB0 *object, unsigned char value)
{
    if (object->byte_2f != 0xff && value != 0xff)
        object->byte_b0 = value;
}
```

The packed structure contains only the observed prefix through `+0xb0`; it is not a claim about the complete object layout. The unsigned-char parameter is required to produce the byte load from the stack and the byte comparison. The short-circuit `&&` preserves the reference's guard order. No assembly, globals, or callee stubs are used.

## Build and raw comparison

The reference was verified first:

```sh
python3 tools/project.py verify-reference original/D3DPopTB.exe
# GOG102D3D: reference verified (815ba8a550f571c38b602cf3386f65aab942667a4a2d9c7096b3660deac2eacd)
```

The candidate used the pinned MSVC 4.2 `/O2 /MT` through Wibo 1.2.0. The ignored harness keeps the function reachable and checks the object guard, value guard, storing, and post-guard cases:

```sh
mkdir -p build/object-byte-b0
cp src/reconstructed/object_byte_b0.c build/object-byte-b0/
cp local/object_byte_b0_harness.c build/object-byte-b0/
msvc=$(pwd)/local/msvc-src
runner=$(pwd)/local/wibo
INCLUDE=$("$runner" path -w "$msvc/include")
LIB=$("$runner" path -w "$msvc/lib")
PATH="$msvc/bin:$PATH"
export INCLUDE LIB PATH
"$runner" -C build/object-byte-b0 "$msvc/bin/CL.EXE" /nologo /c /O2 /MT \
  /Foobject_byte_b0.obj object_byte_b0.c
"$runner" -C build/object-byte-b0 "$msvc/bin/CL.EXE" /nologo /c /O2 /MT \
  /Foobject_byte_b0_harness.obj object_byte_b0_harness.c
"$runner" -C build/object-byte-b0 "$msvc/bin/LINK.EXE" /nologo /subsystem:console \
  /incremental:no /nodefaultlib /entry:main /map:object_byte_b0.map \
  /out:object_byte_b0.exe object_byte_b0.obj object_byte_b0_harness.obj
```

The linked map places `_SetObjectByteB0` at candidate RVA `0x00001000`. The [range manifest](object-byte-b0-ranges.json) maps the full 26-byte interval. The strict command was:

```sh
python3 -m tools.compare_image_ranges original/D3DPopTB.exe \
  --candidate build/object-byte-b0/object_byte_b0.exe \
  --ranges research/object-byte-b0-ranges.json --require-exact \
  > research/object-byte-b0-byteexact-report.json
```

The [raw report](object-byte-b0-byteexact-report.json) records:

- source SHA-256: `e8241dd4aada5348b54298ee8d33cd860fed4ec64557299319a8b6ffb31fb51c`
- candidate SHA-256: `f1bc3bd56bd060859605c35e08bb7a42c3cdbe3860c2525097a3bacda33a8df5`
- reference range: RVA `0x000da0d0`, 26 bytes
- candidate range: RVA `0x00001000`, 26 bytes
- result: `exact`, 26 matched, 0 unmatched reference, 0 unmatched candidate

This establishes function-byte equality only. The complete object layout, original names, source spelling, translation-unit membership, and final whole-image link order remain unverified, so `splits.csv` is unchanged.

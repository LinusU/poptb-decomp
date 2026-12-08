# Paired object flag clear (`0x00062770`)

Status: **raw byte-exact**, 20/20 bytes. `ClearObjectFlags` and `ObjectWithFlags` are descriptive names; no historical symbol or translation-unit boundary is claimed.

## Reference evidence

The pinned GOG Direct3D image contains this 20-byte leaf at RVA `0x00062770`:

```text
mov ecx, [esp+4]
mov eax, [ecx+0x3e]
and eax, 0xfffffffe
mov [ecx+0x3e], eax
and eax, 0xfffffffd
mov [ecx+0x3e], eax
ret
```

The range is `[0x00062770, 0x00062784)`. The next export entry is RVA `0x00062790`; twelve `int3` padding bytes separate the entries. Under the observed cdecl ABI the sole argument is an object pointer. The function clears bit 0 and bit 1 in dword `+0x3e`, storing the intermediate value after the first clear and the final value after the second. Because `eax` is the value register and no final reload occurs, the final masked dword is also the observed return value. That return type is a compiler-allocation inference; representative callers discard it.

The pinned export records 43 references. A scan of executable sections for direct `call rel32` instructions targeting the entry found the same 43 sites. At `0x000c5e20`, the caller pushes object `ebx`, invokes the function, discards the argument with `add esp,4`, and then reloads a different object field. At `0x000c6628`, the caller pushes `ebp`, invokes the function, discards the argument, and immediately returns. At `0x000d0481`, the caller passes a value reloaded after another operation and likewise ignores `eax`. These sites confirm the one-argument cdecl form but do not independently prove use of the return value.

## Reconstruction

The source is [`src/reconstructed/clear_object_flags.c`](../src/reconstructed/clear_object_flags.c):

```c
unsigned long ClearObjectFlags(ObjectWithFlags *object)
{
    object->flags_3e &= ~1;
    object->flags_3e &= ~2;
    return object->flags_3e;
}
```

The packed structure models only the observed dword prefix, not the complete object layout. A `void` formulation compiled to the same operation order but allocated the object to `eax` and the value to `ecx`, producing different bytes. Returning the final field value reproduces the reference's `ecx` object pointer and `eax` value/result register without assembly or callee stubs.

## Build and raw comparison

The candidate used pinned MSVC 4.2 `/O2 /MT` through Wibo 1.2.0. The ignored harness checks all bits set, unrelated high bits, and an already-clear dword:

```sh
mkdir -p build/clear-object-flags
cp src/reconstructed/clear_object_flags.c build/clear-object-flags/
cp local/clear_object_flags_harness.c build/clear-object-flags/
msvc=$(pwd)/local/msvc-src
runner=$(pwd)/local/wibo
INCLUDE=$("$runner" path -w "$msvc/include")
LIB=$("$runner" path -w "$msvc/lib")
PATH="$msvc/bin:$PATH"
export INCLUDE LIB PATH
"$runner" -C build/clear-object-flags "$msvc/bin/CL.EXE" /nologo /c /O2 /MT \
  /Foclear_object_flags.obj clear_object_flags.c
"$runner" -C build/clear-object-flags "$msvc/bin/CL.EXE" /nologo /c /O2 /MT \
  /Foclear_object_flags_harness.obj clear_object_flags_harness.c
"$runner" -C build/clear-object-flags "$msvc/bin/LINK.EXE" /nologo /subsystem:console \
  /incremental:no /nodefaultlib /entry:main /map:clear_object_flags.map \
  /out:clear_object_flags.exe clear_object_flags.obj clear_object_flags_harness.obj
```

The linked map places `_ClearObjectFlags` at candidate RVA `0x00001000`. The strict command was:

```sh
python3 -m tools.compare_image_ranges original/D3DPopTB.exe \
  --candidate build/clear-object-flags/clear_object_flags.exe \
  --ranges research/clear-object-flags-ranges.json --require-exact \
  > research/clear-object-flags-byteexact-report.json
```

The [raw report](clear-object-flags-byteexact-report.json) records source SHA-256 `ad85a8ecffc0c4bef67c1bf279abf001f3e0775bb2f141c857645c56d4260f65`, candidate SHA-256 `d8deb7d1e4d1abe9ecfd890e9870ac98a8ac303c6837e91108ddbc2eda2dddfb`, and an exact 20/20-byte result with zero unmatched bytes.

This establishes function-byte equality only. The complete object layout, signedness, original name, source spelling, translation-unit membership, and final whole-image link order remain unverified, so `splits.csv` is unchanged.

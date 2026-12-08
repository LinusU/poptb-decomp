# Guarded object counter decrement (`0x00177310`)

Status: **raw byte-exact**, 18/18 bytes. `DecrementObjectCounter` and `ObjectWithCounter` are descriptive names; no historical symbol or translation-unit boundary is claimed.

## Reference evidence

The pinned GOG Direct3D image contains this 18-byte leaf at RVA `0x00177310`:

```text
mov eax, [ecx+0x2c]
cmp eax, 0x270f
je 0x0017731e
dec eax
mov [ecx+0x2c], eax
0x0017731e:
mov eax, [ecx+0x2c]
ret
```

The range is `[0x00177310, 0x00177322)`. The next export entry is RVA `0x00177330`; fourteen `int3` padding bytes separate the entries. The entry does not read a stack argument. `ecx` is the object pointer, consistent with the MSVC `__fastcall` one-integer-argument convention. The function decrements dword `+0x2c` unless it equals decimal 9999 (`0x270f`), then reloads and returns the field. The 9999 value is therefore a no-decrement sentinel.

The pinned export records two references. A scan of executable sections for direct `call rel32` instructions targeting the entry found the same two sites. At `0x001772bb`, the caller copies object `ebp` into `ecx`, calls the leaf without stack argument setup, tests `eax`, and branches when the returned counter is zero. At `0x00177402`, the caller copies object `esi` into `ecx`, calls the leaf, likewise tests the returned value, and sets a completion flag when it is zero. These sites confirm the register argument, integer result, and zero-completion use.

## Reconstruction

The source is [`src/reconstructed/object_counter_decrement.c`](../src/reconstructed/object_counter_decrement.c):

```c
long __fastcall DecrementObjectCounter(ObjectWithCounter *object)
{
    if (object->counter_2c != 9999)
        --object->counter_2c;
    return object->counter_2c;
}
```

The packed structure models only the observed dword prefix, not the complete object layout. Returning the field after the conditional mutation reproduces both the in-place update and final reload. No assembly, globals, or callee stubs are used.

## Build and raw comparison

The candidate used pinned MSVC 4.2 `/O2 /MT` through Wibo 1.2.0. The ignored harness checks normal decrementing, reaching zero, sentinel preservation, and negative values:

```sh
mkdir -p build/object-counter-decrement
cp src/reconstructed/object_counter_decrement.c build/object-counter-decrement/
cp local/object_counter_decrement_harness.c build/object-counter-decrement/
msvc=$(pwd)/local/msvc-src
runner=$(pwd)/local/wibo
INCLUDE=$("$runner" path -w "$msvc/include")
LIB=$("$runner" path -w "$msvc/lib")
PATH="$msvc/bin:$PATH"
export INCLUDE LIB PATH
"$runner" -C build/object-counter-decrement "$msvc/bin/CL.EXE" /nologo /c /O2 /MT \
  /Foobject_counter_decrement.obj object_counter_decrement.c
"$runner" -C build/object-counter-decrement "$msvc/bin/CL.EXE" /nologo /c /O2 /MT \
  /Foobject_counter_decrement_harness.obj object_counter_decrement_harness.c
"$runner" -C build/object-counter-decrement "$msvc/bin/LINK.EXE" /nologo /subsystem:console \
  /incremental:no /nodefaultlib /entry:main /map:object_counter_decrement.map \
  /out:object_counter_decrement.exe object_counter_decrement.obj object_counter_decrement_harness.obj
```

The linked map places `@DecrementObjectCounter@4` at candidate RVA `0x00001000`. The strict command was:

```sh
python3 -m tools.compare_image_ranges original/D3DPopTB.exe \
  --candidate build/object-counter-decrement/object_counter_decrement.exe \
  --ranges research/object-counter-decrement-ranges.json --require-exact \
  > research/object-counter-decrement-byteexact-report.json
```

The [raw report](object-counter-decrement-byteexact-report.json) records source SHA-256 `85956462f2f10ce4cf0c97ec0f8214a97a5c949f2010491f479ee93d44d3436b`, candidate SHA-256 `5f5c8d61a60ccdf08f5e897597699cdaa96b7f48e0ce62425d7fbc66015aae50`, and an exact 18/18-byte result with zero unmatched bytes.

This establishes function-byte equality only. The complete object layout, counter signedness beyond ordinary two's-complement arithmetic, original name, source spelling, translation-unit membership, and final whole-image link order remain unverified, so `splits.csv` is unchanged.

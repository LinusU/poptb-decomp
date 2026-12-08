# Object-list byte reset (`0x000f2520`)

Status: **raw byte-exact**, 56/56 bytes. `ResetObjectListBytes`, `ObjectWithByteListHead`, and `ObjectListByteNode` are descriptive names; no historical symbol or translation-unit boundary is claimed.

## Reference evidence

The pinned GOG Direct3D image contains this 56-byte leaf at RVA `0x000f2520`:

```text
mov eax, [esp+4]
mov ecx, [eax+0x881]
test ecx, ecx
je 0x000f2557
mov eax, [esp+8]
0x000f2532:
xor edx, edx
mov dl, [ecx+0xaf]
cmp edx, eax
jne 0x000f2550
mov byte [ecx+0xaf], 0
and byte [ecx+0x7f], 0xfe
and dword [ecx+0x14], 0xffffdfff
0x000f2550:
mov ecx, [ecx+8]
test ecx, ecx
jne 0x000f2532
0x000f2557:
ret
```

The range is `[0x000f2520, 0x000f2558)`. The next export entry is RVA `0x000f2560`; eight `int3` padding bytes separate the entries. Under the observed cdecl ABI the arguments are an object pointer and a 32-bit value. The object has an unaligned dword node pointer at `+0x881`. Each node has a dword link at `+0x08`, a flags dword at `+0x14`, a byte at `+0x7f`, and a byte at `+0xaf`.

For every reachable node, the function zero-extends the byte at `+0xaf` and compares it with the full 32-bit value. Values outside the byte range therefore cannot match. On a match it stores zero at `+0xaf`, clears bit 0 at `+0x7f`, and clears bit `0x2000` in the dword at `+0x14` with mask `0xffffdfff`. Nonmatching nodes are unchanged.

The pinned export records eight references to `0x000f2520`. A scan of executable sections for direct `call rel32` instructions targeting the entry found the same eight sites. Representative confirmed call sites include:

- `0x0008d463`: pushes immediate `0x63`, then object `edi`, and follows the call with `add esp,8`
- `0x000c660e`: increments a dword value in `eax`, pushes it, then pushes object `ecx`, and follows the call with `add esp,8`
- `0x000ca9f5`: pushes `ebp`, then object `esi`, and follows the call with `add esp,8`

Because C calls push arguments right to left, the second push is the object pointer and the first push is the 32-bit value argument.

## Reconstruction

The source is [`src/reconstructed/object_list_byte_reset.c`](../src/reconstructed/object_list_byte_reset.c):

```c
void ResetObjectListBytes(ObjectWithByteListHead *object, long value)
{
    ObjectListByteNode *node;

    for (node = object->node_881; node; node = node->next_08) {
        if (node->byte_af == value) {
            node->byte_af = 0;
            node->byte_7f &= 0xfe;
            node->flags_14 &= 0xffffdfff;
        }
    }
}
```

The packed structures contain only the observed object and node fields; they are not claims about complete layouts. The unsigned-char field is promoted with zero extension before comparison with the `long` argument, matching the `xor edx,edx; mov dl` sequence. The natural `for` loop directly reproduces the reference's entry test and in-loop control flow. No assembly, globals, or callee stubs are used.

## Build and raw comparison

The reference was verified first:

```sh
python3 tools/project.py verify-reference original/D3DPopTB.exe
# GOG102D3D: reference verified (815ba8a550f571c38b602cf3386f65aab942667a4a2d9c7096b3660deac2eacd)
```

The candidate used the pinned MSVC 4.2 `/O2 /MT` through Wibo 1.2.0. The ignored harness keeps the function reachable and checks a matching node, a nonmatching node, an out-of-byte-range value, and a second match:

```sh
mkdir -p build/object-list-byte-reset
cp src/reconstructed/object_list_byte_reset.c build/object-list-byte-reset/
cp local/object_list_byte_reset_harness.c build/object-list-byte-reset/
msvc=$(pwd)/local/msvc-src
runner=$(pwd)/local/wibo
INCLUDE=$("$runner" path -w "$msvc/include")
LIB=$("$runner" path -w "$msvc/lib")
PATH="$msvc/bin:$PATH"
export INCLUDE LIB PATH
"$runner" -C build/object-list-byte-reset "$msvc/bin/CL.EXE" /nologo /c /O2 /MT \
  /Foobject_list_byte_reset.obj object_list_byte_reset.c
"$runner" -C build/object-list-byte-reset "$msvc/bin/CL.EXE" /nologo /c /O2 /MT \
  /Foobject_list_byte_reset_harness.obj object_list_byte_reset_harness.c
"$runner" -C build/object-list-byte-reset "$msvc/bin/LINK.EXE" /nologo /subsystem:console \
  /incremental:no /nodefaultlib /entry:main /map:object_list_byte_reset.map \
  /out:object_list_byte_reset.exe object_list_byte_reset.obj object_list_byte_reset_harness.obj
```

The linked map places `_ResetObjectListBytes` at candidate RVA `0x00001000`. The [range manifest](object-list-byte-reset-ranges.json) maps the full 56-byte interval. The strict command was:

```sh
python3 -m tools.compare_image_ranges original/D3DPopTB.exe \
  --candidate build/object-list-byte-reset/object_list_byte_reset.exe \
  --ranges research/object-list-byte-reset-ranges.json --require-exact \
  > research/object-list-byte-reset-byteexact-report.json
```

The [raw report](object-list-byte-reset-byteexact-report.json) records:

- source SHA-256: `7db9c0a6d4f003d3e4736359815fa6736f10f231718b9120aa8b990875acd77b`
- candidate SHA-256: `6eea732a440292b672439f5a573252dd2c05922a328c37d247198c0efa6c0d83`
- reference range: RVA `0x000f2520`, 56 bytes
- candidate range: RVA `0x00001000`, 56 bytes
- result: `exact`, 56 matched, 0 unmatched reference, 0 unmatched candidate

This establishes function-byte equality only. The complete object and node layouts, original names, source spelling, translation-unit membership, and final whole-image link order remain unverified, so `splits.csv` is unchanged.

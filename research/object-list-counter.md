# Object-list byte counter (`0x000f21f0`)

Status: **raw byte-exact**, 35/35 bytes. `CountObjectListBytes`, `ObjectWithListHead`, and `ObjectListNode` are descriptive names; no historical symbol or translation-unit boundary is claimed.

## Reference evidence

The pinned GOG Direct3D image contains this 35-byte leaf at RVA `0x000f21f0`:

```text
xor eax, eax
mov ecx, [esp+4]
mov ecx, [ecx+0x881]
cmp ecx, eax
je 0x000f2212
mov edx, 0x17
0x000f2205:
cmp byte [ecx+0x2c], dl
jne 0x000f220b
inc eax
0x000f220b:
mov ecx, [ecx+8]
test ecx, ecx
jne 0x000f2205
0x000f2212:
ret
```

The range is `[0x000f21f0, 0x000f2213)`. The next export entry is the reconstructed object byte setter at RVA `0x000f2220`; thirteen `int3` padding bytes separate the entries. Under the observed cdecl ABI the sole argument is an object pointer. The object has an unaligned dword node pointer at `+0x881`. Each node has a dword link at `+0x08` and a byte at `+0x2c`. The function returns the number of reachable nodes whose byte is `0x17`.

The initial `cmp ecx,eax` is a null test against the zeroed count register. Inside the loop the compiler uses the more direct `test ecx,ecx`. This distinction is a codegen clue rather than a semantic difference.

The pinned export records one reference to `0x000f21f0`. A scan of executable sections for direct `call rel32` instructions targeting the entry found the same single site at `0x00091471`. The caller computes an object pointer in `ecx`, pushes it, calls the function, follows the call with `add esp,4`, and consumes the returned count. This confirms the one-argument cdecl form.

## Reconstruction

The source is [`src/reconstructed/object_list_counter.c`](../src/reconstructed/object_list_counter.c):

```c
int CountObjectListBytes(ObjectWithListHead *object)
{
    int count = 0;
    ObjectListNode *node;

    for (node = object->node_881; node; node = node->next_08) {
        if (node->byte_2c == 0x17)
            ++count;
    }
    return count;
}
```

The packed structures contain only the observed object and node fields; they are not claims about complete layouts. A semantically equivalent `while` loop, an early-null `do`/`while` form, and a `goto` exit all emitted `test ecx,ecx` for the initial null check in the isolated MSVC probe. The natural `for` loop is the formulation that reproduces the reference's initial `cmp ecx,eax` while leaving the in-loop `test ecx,ecx` unchanged. No assembly, globals, or callee stubs are used.

## Build and raw comparison

The reference was verified first:

```sh
python3 tools/project.py verify-reference original/D3DPopTB.exe
# GOG102D3D: reference verified (815ba8a550f571c38b602cf3386f65aab942667a4a2d9c7096b3660deac2eacd)
```

The candidate used the pinned MSVC 4.2 `/O2 /MT` through Wibo 1.2.0. The ignored harness keeps the function reachable and checks an empty list, two matching nodes, one matching node, and no matching nodes:

```sh
mkdir -p build/object-list-counter
cp src/reconstructed/object_list_counter.c build/object-list-counter/
cp local/object_list_counter_harness.c build/object-list-counter/
msvc=$(pwd)/local/msvc-src
runner=$(pwd)/local/wibo
INCLUDE=$("$runner" path -w "$msvc/include")
LIB=$("$runner" path -w "$msvc/lib")
PATH="$msvc/bin:$PATH"
export INCLUDE LIB PATH
"$runner" -C build/object-list-counter "$msvc/bin/CL.EXE" /nologo /c /O2 /MT \
  /Foobject_list_counter.obj object_list_counter.c
"$runner" -C build/object-list-counter "$msvc/bin/CL.EXE" /nologo /c /O2 /MT \
  /Foobject_list_counter_harness.obj object_list_counter_harness.c
"$runner" -C build/object-list-counter "$msvc/bin/LINK.EXE" /nologo /subsystem:console \
  /incremental:no /nodefaultlib /entry:main /map:object_list_counter.map \
  /out:object_list_counter.exe object_list_counter.obj object_list_counter_harness.obj
```

The linked map places `_CountObjectListBytes` at candidate RVA `0x00001000`. The [range manifest](object-list-counter-ranges.json) maps the full 35-byte interval. The strict command was:

```sh
python3 -m tools.compare_image_ranges original/D3DPopTB.exe \
  --candidate build/object-list-counter/object_list_counter.exe \
  --ranges research/object-list-counter-ranges.json --require-exact \
  > research/object-list-counter-byteexact-report.json
```

The [raw report](object-list-counter-byteexact-report.json) records:

- source SHA-256: `97be2b8e4f285079fce195e6c917c1ef1dd76979f81828c3fa290a4f69c38ef5`
- candidate SHA-256: `d462fabb3dfc9b8cfc640a8573d741237081b8c34d8271477e62bfbd4305fbce`
- reference range: RVA `0x000f21f0`, 35 bytes
- candidate range: RVA `0x00001000`, 35 bytes
- result: `exact`, 35 matched, 0 unmatched reference, 0 unmatched candidate

This establishes function-byte equality only. The complete object and node layouts, original names, source spelling, translation-unit membership, and final whole-image link order remain unverified, so `splits.csv` is unchanged.

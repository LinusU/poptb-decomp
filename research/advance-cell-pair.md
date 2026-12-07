# Cell-pair advance (`0x00005090`)

Status: **raw byte-exact**, 35/35 bytes. `AdvanceCellPair` and `CellPair` are descriptive names; no historical symbol or translation-unit boundary is claimed.

## Reference evidence

The pinned GOG Direct3D image contains a 35-byte leaf at RVA `0x00005090`:

```text
mov ecx, [esp+4]
mov ax, [ecx]
and ax, 0xfe00
add ax, 0x100
mov [ecx], ax
mov ax, [ecx+2]
and ax, 0xfe00
add ax, 0x100
mov [ecx+2], ax
ret
```

The function range is `[0x00005090, 0x000050b3)`. It takes one pointer argument under the observed cdecl ABI, reads two 16-bit words at offsets 0 and 2, and writes each back as `(value & 0xfe00) + 0x100` with 16-bit wraparound. It has no calls, branches, global accesses, or callee-saved registers.

A full direct-call scan found 12 call sites. For example, the caller at RVA `0x0000500d` copies a coordinate dword to an object field at `+0x68` immediately before the call. Other callers repeat the same copy-then-advance pattern. This supports the four-byte, two-word layout without establishing the containing object's historical type.

## Reconstruction

The source is [`src/reconstructed/advance_cell_pair.c`](../src/reconstructed/advance_cell_pair.c):

```c
typedef struct CellPair {
    unsigned short x;
    unsigned short y;
} CellPair;

void AdvanceCellPair(CellPair *cell)
{
    cell->x = (unsigned short)((cell->x & 0xfe00u) + 0x100u);
    cell->y = (unsigned short)((cell->y & 0xfe00u) + 0x100u);
}
```

No assembly, synthetic globals, or callee stubs are used.

## Build and raw comparison

The reference was verified first:

```sh
python3 tools/project.py verify-reference original/D3DPopTB.exe
# GOG102D3D: reference verified (815ba8a550f571c38b602cf3386f65aab942667a4a2d9c7096b3660deac2eacd)
```

The candidate was compiled with the pinned MSVC 4.2 `/O2 /MT` through Wibo 1.2.0 and linked without the CRT. The ignored harness only keeps the function reachable:

```sh
mkdir -p build/advance-cell-pair
cp src/reconstructed/advance_cell_pair.c build/advance-cell-pair/
cp local/advance_cell_pair_harness.c build/advance-cell-pair/
msvc=$(pwd)/local/msvc-src
runner=$(pwd)/local/wibo
INCLUDE=$("$runner" path -w "$msvc/include")
LIB=$("$runner" path -w "$msvc/lib")
PATH="$msvc/bin:$PATH"
export INCLUDE LIB PATH
"$runner" -C build/advance-cell-pair "$msvc/bin/CL.EXE" /nologo /c /O2 /MT \
  /Foadvance_cell_pair.obj advance_cell_pair.c
"$runner" -C build/advance-cell-pair "$msvc/bin/CL.EXE" /nologo /c /O2 /MT \
  /Foadvance_cell_pair_harness.obj advance_cell_pair_harness.c
"$runner" -C build/advance-cell-pair "$msvc/bin/LINK.EXE" /nologo /subsystem:console \
  /incremental:no /nodefaultlib /entry:main /map:advance_cell_pair.map \
  /out:advance_cell_pair.exe advance_cell_pair.obj advance_cell_pair_harness.obj
```

The linked map places `_AdvanceCellPair` at candidate RVA `0x00001000`. The [range manifest](advance-cell-pair-ranges.json) maps the full 35-byte interval, and the [raw report](advance-cell-pair-byteexact-report.json) was produced with:

```sh
python3 -m tools.compare_image_ranges original/D3DPopTB.exe \
  --candidate build/advance-cell-pair/advance_cell_pair.exe \
  --ranges research/advance-cell-pair-ranges.json --require-exact \
  > research/advance-cell-pair-byteexact-report.json
```

Recorded identities and result:

- source SHA-256: `c16b8e12380e35b3be9b6eede95ee5cf6607c376bd474ddc75d6b9650460c288`
- candidate SHA-256: `7c0a104b5c8eac33e5d4690450d33bb474b661213f90b1b6a667492b7e4ea355`
- reference range: RVA `0x00005090`, 35 bytes
- candidate range: RVA `0x00001000`, 35 bytes
- result: `exact`, 35 matched, 0 unmatched reference, 0 unmatched candidate

This establishes function-byte equality only. The containing object layout, original names, source spelling, translation-unit membership, and final whole-image link order remain unverified, so `splits.csv` is unchanged.

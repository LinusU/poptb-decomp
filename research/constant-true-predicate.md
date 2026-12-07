# Constant-true startup predicate (`0x00002e20`)

Status: **raw byte-exact**, 3/3 bytes. The descriptive name `ConstantTruePredicate` is provisional; no historical symbol or translation-unit boundary is claimed.

## Reference evidence

The pinned GOG Direct3D image has the following three-byte leaf at RVA `0x00002e20`:

```text
b0 01    mov al, 1
c3       ret
```

The range is `[0x00002e20, 0x00002e23)`. It is followed by `int3` alignment through RVA `0x00002e2f`; the next exported entry is at RVA `0x00002e30`.

A full `objdump -d -Mintel` pass found one direct call, at RVA `0x000a515b`. The surrounding startup sequence calls several initialization routines, invokes this leaf, and immediately continues without testing `al`. The function therefore takes no stack arguments and its only observed result is `AL = 1`; the caller discards it. An `unsigned char` return type reproduces the AL-only store without initializing the upper bits of `eax`.

## Reconstruction

The human-readable source is [`src/reconstructed/constant_true_predicate.c`](../src/reconstructed/constant_true_predicate.c):

```c
unsigned char ConstantTruePredicate(void)
{
    return 1;
}
```

There are no calls, globals, synthetic callees, data-layout assumptions, or assembly blocks in the reconstruction.

## Reproducible build and comparison

The reference was verified before comparison:

```sh
python3 tools/project.py verify-reference original/D3DPopTB.exe
# GOG102D3D: reference verified (815ba8a550f571c38b602cf3386f65aab942667a4a2d9c7096b3660deac2eacd)
```

The pinned MSVC 4.2 compiler and Wibo 1.2.0 were used with `/O2 /MT`. The ignored local harness only references the function so the linker retains it:

```c
extern unsigned char ConstantTruePredicate(void);

int main(void)
{
    return ConstantTruePredicate() != 1;
}
```

Build commands run from the repository root:

```sh
mkdir -p build/constant-true
cp src/reconstructed/constant_true_predicate.c build/constant-true/
cp local/constant_true_harness.c build/constant-true/
msvc=$(pwd)/local/msvc-src
runner=$(pwd)/local/wibo
INCLUDE=$("$runner" path -w "$msvc/include")
LIB=$("$runner" path -w "$msvc/lib")
PATH="$msvc/bin:$PATH"
export INCLUDE LIB PATH
"$runner" -C build/constant-true "$msvc/bin/CL.EXE" /nologo /c /O2 /MT \
  /Foconstant_true_predicate.obj constant_true_predicate.c
"$runner" -C build/constant-true "$msvc/bin/CL.EXE" /nologo /c /O2 /MT \
  /Foconstant_true_harness.obj constant_true_harness.c
"$runner" -C build/constant-true "$msvc/bin/LINK.EXE" /nologo /subsystem:console \
  /incremental:no /nodefaultlib /entry:main /map:constant_true.map \
  /out:constant_true.exe constant_true_predicate.obj constant_true_harness.obj
```

The linked map places `_ConstantTruePredicate` at candidate RVA `0x00001000`. The range manifest is [`constant-true-predicate-ranges.json`](constant-true-predicate-ranges.json), and the strict command is:

```sh
python3 -m tools.compare_image_ranges original/D3DPopTB.exe \
  --candidate build/constant-true/constant_true.exe \
  --ranges research/constant-true-predicate-ranges.json --require-exact \
  > research/constant-true-predicate-byteexact-report.json
```

The [raw report](constant-true-predicate-byteexact-report.json) records:

- reference SHA-256: `815ba8a550f571c38b602cf3386f65aab942667a4a2d9c7096b3660deac2eacd`
- source SHA-256: `5e8925b9657522827a09638427089692b2a4da9af08defd3b7583c29daf7d8a4`
- candidate SHA-256: `a651c323d9a7a22ac8f0e4bb009c696a60463695a86574ac7cefdd30869b7661`
- reference range: RVA `0x00002e20`, 3 bytes
- candidate range: RVA `0x00001000`, 3 bytes
- result: `exact`, 3 matched, 0 unmatched reference, 0 unmatched candidate

This proves equality only for the stated function interval. The original name, source spelling, translation-unit membership, and final whole-image link order remain unverified, so `splits.csv` is unchanged.

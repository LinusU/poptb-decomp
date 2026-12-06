# FUNC-0009A2F0 · BeginCellRing reference check

The GOG Direct3D target passed the full executable SHA-256 and PE identity checks. Capstone followed fallthrough and all 11 direct branches from RVA `0x0009a2f0`. The 76 reachable instructions account for every byte in the half-open interval `[0x0009a2f0, 0x0009a3e4)` exactly once. There are no calls or indirect branches. LLVM objdump independently shows the return at VA `0x0049a3e3`, followed by twelve `INT3` padding bytes up to the next function. The [pilot notes](pilot-001.md) record the caller and observed argument widths.

| Reference property | Value |
|---|---|
| Code size | 244 bytes |
| Raw range SHA-256 | `8844a152401ba49e9a7381bc732ad30e73247b3aea5d75d8d509753f40af99ae` |
| PE HIGHLOW operand RVAs | `0x0009a2fe`, `0x0009a398`, `0x0009a3a2`, `0x0009a3ad`, `0x0009a3ca` |

The five address operands are inside the raw comparison interval. A candidate linked with different target addresses can differ at those operands even if its instruction selection agrees. Keep those bytes in the strict check.

## Comparison status

Running `tools.compare_image_ranges` in strict mode with the `BeginCellRing` row from the pilot manifest returned exit code **2**, status `not_compared`, and **244 unresolved reference bytes**. This checkout has no independently built candidate for the routine. Once a candidate PE and its linked function extent are available, follow the [function workflow](../docs/functions.md) to compare the complete intervals.

## MSVC 4.2 reconstruction probe

A local independent C probe was compiled with the pinned MSVC 4.2 `/O2 /MT` toolchain through wibo. The probe is not yet a verified implementation, but it resolves several source-level facts that are visible in the reference instructions:

- The return type behaves as a byte result. With a byte return type and the expression `found ? handle : 0`, MSVC produces the reference's branchless tail exactly: compare the byte local with one, clear `AL`, interleave `ADC AL,-1` with the register pops, and mask with the handle in `CL`. An `int` return type instead produced branchy or widened forms.
- The slot scan's exact shape is a loop that tests `slot->active` first, exits through a local byte `found` flag when inactive, otherwise increments a byte handle and the 12-byte slot pointer, and stops at handle 16. This reproduces instructions 0-16 exactly, apart from the unresolved external base displacement in the object file.
- The first argument is copied before the scan in the best-matching probe. This copy does not create instructions, but it changes MSVC 4.2 allocation enough to keep the active/type stores before the radius clamping. Without it the compiler interleaves the first clamp load before the two stores.
- Radius clamping uses byte comparisons in the order: lower bound capped at 31, upper bound raised to the lower bound, then upper bound capped at 31.
- Type dispatch is a two-case `switch`. The type byte is reloaded and zero-extended for the comparisons with 1 and 2 rather than reused from the earlier byte store.
- Type 1 stores current radius at slot bytes +4 and +2, maximum at +3, position word +6 as zero, and side byte +5 as three.
- Type 2 stores radius byte +2, maximum byte +3, masked angle word +4, position word +6 as zero, then derives end word +8 and step word +10 from a pair of signed 16-bit table values at stride four. The best match reloads the radius once into a local index, reloads the angle from the slot for the multiplication, and uses signed division by 2048. The multiply/divide/add instruction sequence matches the reference exactly.
- The table is best represented as an array of two-`short` structures, not as a flat `short` pointer. Direct structure indexing leaves the table base as a relocation on each memory reference, matching the reference. A flat pointer causes MSVC to fold the table base into the index calculation, which would produce different linked bytes.
- Reordering the position store after the radius reload reproduces the reference reload/store ordering in the type-2 case.

The best local probe object has the same normalized instruction count as the reference: **76 instructions**. In a synthetic preceding-function context, all instruction mnemonics, register operands, stack offsets, immediate constants, branch structure and memory-operand shapes match the reference. The only differences reported by the normalized instruction comparison are unresolved object-file displacements for `_rings` and `_ringtab`; relocation inspection shows those references at the same instruction positions and operand shapes as the reference. This is strong evidence for the operation-level reconstruction, but it is **not** a strict function match: the register allocation depends on preceding translation-unit context, and the context used for the probe is synthetic filler rather than reconstructed original code. In isolated or different contexts, the same source can instead swap the upper-radius/type registers or reverse the upper-bound comparison operands. The probe therefore corroborates the translation-unit sensitivity documented in [compiler-probe.md](compiler-probe.md) and must not be promoted to a verified implementation until the real translation-unit context is reconstructed.

The strict comparison remains `not_compared`: the probe has not been linked into a candidate PE with a mapped 244-byte function extent.

## Diagnostic byte-exact candidate

A diagnostic independently written probe is preserved in [begin-cell-ring-diagnostic.c](begin-cell-ring-diagnostic.c). It uses synthetic predecessor functions to reproduce MSVC 4.2 translation-unit register allocation and a contiguous diagnostic byte area to place the ring state/table operands at the reference absolute addresses. Those are harness devices, not final source-layout claims. No assembly is used.

Build and comparison inputs from the local probe:

```sh
wibo local/MSVC420/bin/CL.EXE /nologo /c /O2 /MT linkbegin_byteexact.c
wibo local/MSVC420/bin/LINK.EXE /nologo /subsystem:console /incremental:no   /nodefaultlib /entry:BeginCellRing /map:linkbegin_byteexact.map   /out:linkbegin_byteexact.exe linkbegin_byteexact.obj
python3 -m tools.compare_image_ranges original/D3DPopTB.exe   --candidate build/revtest/linkbegin_byteexact.exe   --ranges build/revtest/begin-candidate-ranges.json --require-exact
```

The comparison report is preserved in [begin-cell-ring-byteexact-report.json](begin-cell-ring-byteexact-report.json). It reports status `exact` for all **244/244 bytes** in `[0x0009a2f0, 0x0009a3e4)`, with zero unmatched reference or candidate bytes. The full candidate SHA-256 was `4729c58813a7980c4395f813e4efb391f62abc261b4d1e77bfb10aa65cd480c9`; the diagnostic source SHA-256 was `9c218b5d578d183dbcc518d6225d10cd27a393b6b70b05f95512bb0d1e5ab251`.

This establishes that the reconstructed operation stream can produce the reference bytes exactly under a suitable MSVC 4.2 translation-unit context and memory layout. It does not yet complete the implementation claim: the synthetic predecessor functions, artificial type-copy influence, and diagnostic data padding must be replaced by reviewed translation-unit and data-layout reconstruction before the result counts toward final source coverage.

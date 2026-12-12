# BUILD-002 · Integrated comparison

The [build procedure](../docs/build.md#integrated-comparison-image) compiles 564 C and C++ sources with the pinned MSVC 4.2 toolchain through Wibo 1.2.0. The comparison image contains contributions from 555 sources. Nine alternative or semantic probes compile separately and have no placement. These include the two open terrain reconstructions. The [filename map](../src/filenames.md) records the historical leads.

## Result on 2026-12-12

The strict raw comparison passed for 1,516 mapped intervals. The range sum is 40,240 bytes. Fourteen nested tails share 85 bytes, leaving **40,155 unique file-backed code bytes**. This measures interval equality, including stub-shaped methods, repeated implementations, compiler helpers and diagnostic address models. It gives no independent gameplay or historical ownership result.

| Input or output | SHA-256 |
|---|---|
| GOG Direct3D reference | `815ba8a550f571c38b602cf3386f65aab942667a4a2d9c7096b3660deac2eacd` |
| Wibo 1.2.0 for macOS | `2b3000ef6a7a490c24ccd71967735ae0005e218922e51806cca1b8d77fd3cf7c` |
| Partial PE32 comparison image | `a478394503e1af2637f9593070be019917857b156bb7c28fb9325cd37f789f3f` |
| Generated ranges | `49f94f219244aa00592ed3e57d2a4090b2292870c094f6a2e408e95f8a64eca8` |
| Raw JSON report | `ce6492ee325df0c492e4f0919efb9ba5908ccc5733a90f58d6ef751cada64c82` |

The first integrated run used separately tuned objects. A fresh compilation with seven new or edited sources recompiled after the batch started reproduced the same image. All source and object mappings use [layout.csv](../config/gog-1.02-d3d/layout.csv). The symbol and report columns retain probe labels and provenance. The COFF column selects the current decorated symbol. Older reports sometimes cover shorter ranges, include padding or describe different candidate files. The current size column and integrated comparison take precedence for this build.

The linker takes whole MSVC function COMDATs, including attached exception handlers. It places each at the specified PC RVA and applies absolute and relative i386 relocations. The [address map](../config/gog-1.02-d3d/externals.csv) supplies target VAs. The operand column identifies the PC reference operand used to infer each address. These are original layout constraints, so a matching call displacement does not establish a reconstructed callee. The local test checks the operand using either a PE relocation or a direct call or jump. Model entries supply known data bases, FS offset zero, the single-packet entry and the [lock operations](invoke-locked-operation.md). The caller RVA prefix disambiguates reused probe names and local compiler labels. The linker reads no game bytes. It rejects conflicting overlaps and leaves missing mappings visible to the strict comparison.

## New source groups

All addresses below are PC RVAs unless marked VA. The [PS1 evidence](ps1-crosscheck.md) supports provisional grouping only. No reviewed PC split follows from a shared asset string.

| Task | Half-open range | Evidence and result |
|---|---|---|
| FUNC-0003E890 | `[0x0003e890,0x0003e8d6)` | [IO.cpp](../src/provisional/IO.cpp) matches [70 bytes](turn-packets-byteexact-report.json). Four direct calls include `0x000a5604`. Flag bit 4 at VA `0x98f746` skips the loop. Each of four players has stride `0xc65` and a test at `+0xc20`. Its packet has stride 15 and opcode at `+12`. The two cdecl arguments at `0x0003e8bd` lead to the single-packet dispatcher. Both paths share a return and ten padding bytes follow. |
| FUNC-00086350 | `[0x00086350,0x0008644b)` | [LEVEL.cpp](../src/provisional/LEVEL.cpp) matches [251 bytes](level-loaders-byteexact-report.json). Caller `0x0002a581`, path push `0x00086375`, destination VA `0x89a00d`. |
| FUNC-00086450 | `[0x00086450,0x0008654b)` | The paired objective loader matches [251 bytes](level-loaders-byteexact-report.json). Caller `0x0002a586`, path push `0x00086475`, destination VA `0x89917b`. Both loaders use a `0x224` stack frame, retry with a second path on nonzero results and pass `0x1a` after two failures. Each shares one return and has five trailing padding bytes. |
| FUNC-0009A5F0 | `[0x0009a5f0,0x0009a62c)` | [WSEARCH.cpp](../src/provisional/WSEARCH.cpp) matches [60 bytes](wood-search-byteexact-report.json). Caller `0x000a5160`, path push `0x0009a5fd`, destination VA `0x8929cd`, limit `0x2080`. One return precedes four padding bytes. |

The three loaders share calls to RVAs `0x000a3200`, `0x000a3d20`, `0x001001b0` and `0x00125f80`. Stack cleanup supports two and four arguments for the last two. The four new entries consume no stack arguments and use plain returns. Return types, field meanings, directory buffer boundaries and original names remain provisional.

## Corrections and gaps

- Four overwritten source files and five sets of comparison records were recovered from earlier commits. Duplicate definitions in the indexed record probe prevented compilation. The repeated body was removed.
- The [dispatch chain](dispatch-chain-operations.md) now passes 43/43 after correcting the bit test and branch targets. The old report matched 11 bytes.
- [Player tables](../src/reconstructed/player_tables.cpp), [mode updates](../src/reconstructed/mode_updates.cpp) and [table operations](../src/reconstructed/table_operations.cpp) cover 49 intervals totaling 1,796 bytes previously assigned to the global memory probe. Forty-three mappings were missing and six selected different operations. The two request entries at `0x0009cc10` and `0x0009cc30` use the same compiled body. Unaligned loads and pointer widths rely on the target x86 ABI.
- Sixty old intervals ended at the opcode of a three-byte stack-cleaning return. The integrated sizes include its immediate. Other corrections include the second branch at `0x0001b518`, the complete string copy at `0x0016e730`, padding after several virtual methods and the next function starting at `0x001724c0`. Attached exception handlers and unwind helpers are included in the COMDAT comparison.
- A uniform C++ build changed register allocation or disabled intrinsics in several C probes. The per-file switches restore C linkage, frame pointers, size optimization or exception handling as needed. Loop counter declaration order affected eight constructor loops. Moving the packed scan and virtual operation ahead of their sibling functions fixed the remaining compare direction and register allocation differences with the same optimization flags.
- The complete reference is 2,275,840 bytes. Startup, the bulk of game code, dependencies, imports, original data, resources, relocations and final PE layout remain open. The next suggested claim is the single-packet handler at `0x0003e8e0`. Separate its switch tables from executable blocks before comparing any implementation.

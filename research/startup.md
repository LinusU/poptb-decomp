# BUILD-003 · Startup and runtime integration

The [build commands](../docs/build.md#integrated-comparison-image) place the process entry, its call to WinMain and the startup state reset. The result remains a comparison image. The PE header has no executable startup path, imports, original global data or resources.

## Startup chain

| PC RVA interval | Origin | Evidence |
|---|---|---|
| `[0x0015d6c0,0x0015d867)` | `wincrt0.obj` section 2 | The target entry RVA and the pinned library symbol `_WinMainCRTStartup` coincide. All 423 bytes match after 37 COFF relocations, including the exception paths. |
| `[0x00183ef0,0x00183f15)` | [winmain.cpp](../src/reconstructed/winmain.cpp), FUNC-00183EF0 | The REL32 operand at RVA `0x0015d81a` names `_WinMain@16` in the library. The caller pushes four arguments. The callee forwards its first argument to RVA `0x0012a6f0`, then calls RVA `0x0007fe90` with the dwords from VAs `0x005e23f0` and `0x005e23f4`. Its sole return preserves EAX and removes 16 stack bytes. Padding starts at `0x00183f15`. |
| `[0x00029ff0,0x0002a063)` | [startup_state.cpp](../src/reconstructed/startup_state.cpp), FUNC-00029FF0 | Call at `0x0007fe9f`. Five zero fills use dword counts `0x385c`, `0x34659`, `0x4c9f8`, `0x8c` and `0xc`, with 3, 0, 3, 2 and 0 trailing bytes respectively. Word stores set 640, 480 and 8. Two dword stores set `0x023cece7`. The no-argument routine restores EDI and returns at `0x0002a062`. |

The [focused comparison](startup-byteexact-report.json) checks the three [complete intervals](startup-ranges.json) without masking. The two game functions add 152 source bytes. File names and C++ declarations remain provisional.

## Library provenance

The linker checks the [pinned LIBCMT.LIB digest](../config/gog-1.02-d3d/inputs.json) and reads 246 complete code sections from 151 members. [runtime.csv](../config/gog-1.02-d3d/runtime.csv) specifies each archive member, one-based COFF section number, placement, size and label. A member and section label identifies a contribution without an asserted function name. Multiple functions, local labels and table bytes can occur together. For example, `exsup3.obj` starts at RVA `0x0016586c`, eight bytes before the exception handler.

Candidate discovery used non-relocated runs of library bytes, PC entry leads, relocation sites and direct references from already matched symbols. The ambiguous RTTI candidates at RVA `0x000304e0` were excluded. Existing source placements take precedence. Cross-references between library contributions and to WinMain use mapped definitions. [runtime-targets.csv](../config/gog-1.02-d3d/runtime-targets.csv) supplies unresolved symbol VAs and the reference operand RVA used to infer each binding, accounting for the COFF addend. A member name scopes local or reused symbols. These constraints establish addresses only. The linker takes code from compiled objects and the pinned archive, with no reference executable as a build input.

## Raw verification

The run used the existing pinned MSVC build with the two new sources compiled using `/MT /Gy /TP /O2`. The [earlier integration record](source-integration.md) describes the source address model and earlier corrections.

| Component | Ranges | Unique bytes |
|---|---:|---:|
| Compiled source probes | 1,518 | 40,307 |
| Pinned runtime sections | 246 | 61,871 |
| Total | 1,764 | 102,178 |

The strict raw report sums 102,263 bytes, with zero unmatched bytes in either direction. Fourteen shared tails account for 85 repeated bytes. The target has 1,679,792 file-backed executable-section bytes, including embedded data and padding. All mapped intervals lie in `.text`. The two `CSEG` sections remain outside coverage. These counts do not measure gameplay completeness.

| Local artifact | SHA-256 |
|---|---|
| Partial image | `4b8c65f604d6b68c65fc0bb208fa17c4eb838a6f66f4995bd20be56a0dc01e00` |
| Ranges | `9522ac0fe95547d35e5a934d36aa67d5e8d23a1ecba5095b9d04f84181ca8e21` |
| Strict report | `ffb6f4092c7846daec1edb397892ebb0fccbc503bbd19ee93a83480d2b6593ad` |

## Remaining startup work

The call at RVA `0x0007febd` reaches the unmapped routine at `0x000a4450`. A linear disassembly of its 1,236-byte export lead shows 77 direct calls to 71 distinct targets. Of these, 52 lack a mapped entry. Indirect calls require separate investigation. The next suggested claim is RVA `0x000a42a0`, called at `0x000a4471`. The complete 2,275,840-byte GOG image and original runtime behavior remain unverified for the reconstruction.

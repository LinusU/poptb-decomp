# PILOT-001 · Function boundaries and comparison baseline

This pass uses the pinned GOG executable identified in the target manifest. Names below are descriptive. All listed code intervals are half-open preferred virtual addresses. The configuration stores image-relative addresses (RVAs) for the comparison tool.

| Symbol | Code VA interval | Bytes | Reachable instructions | In-range PE HIGHLOW sites |
|---|---|---:|---:|---:|
| `SampleTerrainHeight` | `[0x0044e940, 0x0044eb3d)` | 509 | 168 | 4 |
| `BeginCellRing` | `[0x0049a2f0, 0x0049a3e4)` | 244 | 76 | 5 |
| `NextCellInRing` | `[0x0049a3f0, 0x0049a5be)` | 462 | 135 | 10 |

A Capstone x86-32 walk followed fallthrough and direct branch destinations from each entry, with returns treated as terminal. The walker followed the four PE jump-table values for the single indirect branch described below. Each reachable instruction ended within its range and every byte in each listed interval was accounted for once. No external calls were found in the three walks. LLVM disassembly independently confirmed the exit instructions and following alignment or data. The resulting byte counts agree with the OpenPopTB body counts for these entries.

- **Terrain height** returns at VAs `0x0044ea99`, `0x0044eac6`, `0x0044eafa`, `0x0044eb0d`, and `0x0044eb3c`. Three `INT3` padding bytes follow the last return.
- **Ring initialization** returns at `0x0049a3e3`. Twelve `INT3` padding bytes separate that return from the next entry.
- **Ring iteration** returns through `0x0049a449`. The branch at `0x0049a454` dispatches through four relocated pointers at `[0x0049a5c0, 0x0049a5d0)`, targeting `0x0049a45b`, `0x0049a468`, `0x0049a477`, and `0x0049a488`. Those destinations all lie within the code interval. The final direct branch is at `0x0049a5b9`. Two alignment bytes precede the table. Both the padding and the table are outside the 462-byte comparison range.

These are proposed function boundaries. Translation-unit ownership and independent review remain open.

## ABI evidence

Observed x86 call sites and plain returns are consistent with caller-cleanup stack conventions. Stack offsets in this table are relative to the entry stack pointer. Widths describe what the callee reads or callers consume. They do not establish original source typedefs.

| Symbol | Observed input and output | Caller and callee evidence |
|---|---|---|
| `SampleTerrainHeight` | Two 4-byte stack slots at `+4` and `+8`. The function reads the low 16-bit coordinate from each. The result is consumed through `AX` as a 16-bit height. | Caller `0x00401653` restores 8 bytes at `0x00401658`. Caller `0x0040305c` stores `AX` at `0x00403061`. Entrypoint `0x0044e940` reads argument 1 before saving registers. The read at `0x0044e95a` resolves to argument 2 after adjusting for the 24-byte prologue. |
| `BeginCellRing` | Four 4-byte stack slots. The observed read widths are 8, 16, 8, and 8 bits in argument order. Callers consume the return through `AL`. | Call `0x0040b7a1`; caller restores 16 bytes at `0x0040b7a6` and reads `AL`. The callee reads at `0x0049a323`, `0x0049a348`, `0x0049a32d`, and `0x0049a337` identify the four arguments. |
| `NextCellInRing` | Three 4-byte stack slots. The first is a handle read through its low byte. The other two are pointers receiving 32-bit writes on the success path. The result is consumed through `AL`. | Call `0x0043a66f` passes the handle and two stack addresses. The caller restores 12 bytes and tests `AL`. The callee reads the first argument at `0x0049a3f5` and writes through the output pointers at `0x0049a436` and `0x0049a43c`. |

## Raw comparison baseline

```sh
mkdir -p reports
python -m tools.compare_image_ranges /path/to/D3DPopTB.exe > reports/pilot-baseline.json
```

The current report accounts for **1,215 reference bytes** with status `not_compared`, **0 matched bytes**, and **1,215 unmatched reference bytes**. There is no rebuilt game candidate for any of the three ranges. The 19 relocation sites within the code intervals remain part of the raw comparison. No operands are normalized or ignored.

To compare a candidate, copy the range manifest to a local working file and add its linked `candidate_rva` and `candidate_size` to each mapped entry. Pass that file via `--ranges` and the rebuilt PE via `--candidate`. The report aligns the ranges by their explicit start RVAs and lists contiguous unequal byte spans and one-sided tails with image-relative addresses. It performs a raw byte comparison. Exit status zero means a report was generated. The report's `status` and unmatched counts carry the comparison result.

The tooling was exercised with two controls built from the independent MSVC 4.2 probe. An equivalent build matched **28/28** bytes at RVA `0x00001000`. Changing its initializer from 42 to 43 matched **27/28**, with one differing byte at RVA `0x00001007`. A separate test checks that matching ranges at different RVAs align correctly, and another checks that a missing candidate leaves every reference byte unresolved.

**Review gate:** compare the three callers and the ring jump table against the pinned PE, then reproduce both control outcomes or the equivalent tool tests. The pilot makes no source or byte-match claim for the game routines.

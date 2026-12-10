# Negative result: five-byte tail-jump fragments are not functions

Status: **rejected candidate family**. Do not reconstruct the 5-byte `jmp rel32` sequences catalogued in `build/tailgen/specs-tails-mega.json` as standalone functions, even though a harness can reproduce all such bytes exactly.

## What was tested

A scan found 182 uncovered five-byte `jmp rel32` sequences at padding-free, mostly unaligned positions. A generated harness reproduced every tested displacement byte-exactly (890/890 bytes in `build/tailgen/batch-mega/report.json` before pruning), so byte reproduction is trivially possible. That reproduction is not evidence of function structure, and the batch was rejected before commit.

## Evidence against functionhood

- None of the 176 pruned entries is 16-aligned; none is preceded by `int3` padding; only 2 are preceded by `ret`.
- No direct callers exist for any entry.
- No embedded little-endian pointers to any entry address exist anywhere in the reference image (scanned all sections), ruling out initializer tables, vtables, and EH data references by absolute VA.
- Linear disassembly context shows the true structure in every sampled case:
  - `0x0012e66c` and `0x001743b4`: the bytes before the jump are `mov ecx, [ebp-0x10]` immediately after SEH epilogues (`mov fs:[0], ecx` restore chains ending in `ret 4`). These are **C++ EH cleanup action thunks inside larger functions**: the exception machinery transfers control into these fragments to run a destructor (`jmp destructor` with `ecx` = object). They are part of their enclosing function's emitted code, not separate source-level functions.
  - `0x000c4e2f`: reached by a `je` falling out of `cmp dword ptr [eax+0x30], 0` inside the preceding function — a **shared tail inside one function**, entered by an intra-function conditional branch.
  - `0x0000fdbc`: the jump is the tail of a larger CRT flag-store thunk beginning at `0x0000fdb5` (`mov byte ptr [0x89bc60], 0xa; jmp 0x667f`); the byte-store belongs with the jump as one unit.

## Consequences

1. Treat unaligned `jmp rel32` sequences in `.text` that follow `mov ecx, [ebp-0x10]`, `mov eax, imm32`, or intra-function branches as **fragments of enclosing functions**. They will be covered when those functions are reconstructed; claiming them separately would double-count future coverage.
2. MSVC 4.2 C++ exception handling emits per-cleanup fragments of the forms `mov ecx, [ebp-0x10]; jmp dtor` and `mov eax, imm32; jmp target` clustered after SEH epilogues. The 418-candidate `mov eax, imm32; jmp rel32` scan overlaps this machinery and must be triaged with disassembly context, not byte shape. Many `mov eax, imm32` immediates observed here are `.text` addresses (e.g. `0x596360`), not data pointers.
3. Genuinely standalone small thunks have at least one of: 16-alignment, preceding `int3` padding, a direct caller, or an embedded pointer reference. The previously committed batches (near tail calls, forward tail calls, static-object thunks, push-call wrappers, flag thunks) satisfied one or more of these; this mega batch satisfies none.
4. The generator pipeline itself (`build/tailgen/gen2.py`, section-alignment patching, direct filler object generation) is validated and remains useful for well-evidenced families.

## What remains viable

- The 3 store-and-jmp thunks at `0x0000fdb5`/`0x0000fdb6`-adjacent units (full 12-byte store+jump units like the committed flagjmp family — note `0xfdb5` may already be covered; check before claiming), `0x000c4c82`, `0x000c4d06`.
- The 32 push-call wrapper candidates (`build/tailgen/specs-push-mega.json`), which still need the same entry-evidence screening applied here before any commit.
- EH cleanup reconstruction as part of enclosing-function work, once exception-dispatching functions are claimed.

# Tiny-function scanner and the spanning-array data technique

## Scanner

`build/full-disasm.txt` is a cached full llvm-objdump disassembly of the
reference. The scanner (see session history, script in `build/tinyfuncs.json`
+ `build/trivial-picks.pkl`) finds int3-padded function entries of 4-30 bytes
ending in `ret` — 457 candidates — and filters to trivially-encodable bodies
(no calls/jumps/pushes) — 230 functions. These are getters, setters, flag
operations and small fixed-point helpers scattered across the game code.

## Spanning-array data technique (major harness simplification)

All data padding arithmetic can be eliminated: declare ONE byte array covering
the entire target span (`BYTE dta_58f150[N]`, base 8-aligned, footprint rounds
to mod 8) and reference every target through constant byte offsets
(`*(LONG *)(dta_58f150 + (0xTARGET - 0x58f150))`). MSVC folds the constant
offset into the displacement, producing byte-identical instructions regardless
of target alignment — odd, mod-2 and mod-4 targets all work, including dword
stores to unaligned addresses. Only ONE placement unknown remains (the array
base), adjusted with a single leading LONG pad. Converges in 1-2 iterations
with zero oscillation. This replaces the per-symbol padding feedback that
oscillated in earlier sessions.

Alignment rules measured: arrays of size <= 4 align/round to 4, larger arrays
align/round to 8; LONG arrays have exact 4n footprints at small sizes but the
spanning-array idiom makes footprint arithmetic irrelevant.

## Harness facts

- The MSVC 4.2 linker silently omits unreferenced functions even from
  explicitly-listed object files — every probe function must be referenced
  (the harness `frefs` array).
- Map-regex symbol lookup must use whitespace delimiters: `_value` matches
  inside `_pad_value` otherwise (caused a multi-hour feedback anomaly).
- Memory-RMW forms (`or/and dword [mem], imm`) reproduce in TU context once a
  predecessor function in the same TU uses memory-RMW — the probe file's
  `predecc` covers the whole flag-accessor family.
- 16.16 fixed-point idioms reproduce directly: `(short)w * v / 0x10000` gives
  the cdq/and/add/sar sign-correction sequence; `(v << 16) / w` gives
  shl/cdq/idiv.

## Byte-exact in the setters harness (43 functions, 528 bytes)

Ranges in `research/global-setters-ranges.json`, report in
`research/global-setters-byteexact-report.json`. Notable families:

- the `0x499920`-`0x499aa0` bitflag accessors on the display-state dword at
  `0x895da8` (set/clear/test per bit, memory-RMW forms)
- fixed-point helpers `0x44a1f0`/`0x44a240`/`0x44a260` (the `0x89c6cf`/
  `0x89c6d1` words are a fixed-point screen-size pair)
- misc scalar getters/setters/zero-init routines across the game code

## Negative results

- `0x47ac10` (zero-init through a constantecx-loaded pointer) resists:
  MSVC folds constant base pointers into absolute addressing in simple probes;
  the reference's register-indirect form likely comes from a non-constant
  original source (e.g. a real struct pointer).
- `thiscall` functions (ecx=this, e.g. `0x460880`, `0x487360`) are not
  encodable in plain C probe bodies.

## Remaining vein

~180 more trivially-encodable functions in `build/trivial-picks.pkl`,
including stride-indexed array operations (`0x430e40`, `0x431b90`,
`0x451330`-`0x451370` — stride-45/stride-12 struct array flag operations) and
many in the CRT region `0x10xxxx`+.


## Medium-tier scan (update)

Extending the scanner to 31-100 byte functions found 609 candidates, of which
81 have no calls and no jumps (`build/medium-picks.pkl`). Hit rate is lower
than the tiny tier — multi-operation sequences hit register-allocation and
scheduling noise more often — but pure store sequences (`ZeroSix000410bd0`,
`OrSix000418de0`, `InitMembers00042a070`) match first-try. Notable idioms:

- the `cmp x,1; sbb eax,eax; neg eax` boolean-invert pattern is exactly
  `!(x & mask)` in C (and `sbb/inc` is `!= 0`) — cracked a whole family
- byte-wise `sub al,k; cmp al,1` comparisons resist — MSVC promotes byte
  comparisons to int form in simple probes
- `rep stosd` memset intrinsics and thiscall (ecx=this) methods are the next
  untested idioms in the medium tier
- the linker does not int3-pad the final function in .text — section-end
  probes need a trailing dummy function for size measurement
- the memset intrinsic works: `memset(dst, 0, constant)` with
  `/I local/MSVC420/include` generates exactly `push edi; xor eax,eax;
  mov edi,imm; mov ecx,count; rep stosd` — multiple memzero routines match
- the stride-multiply idiom: MSVC strength-reduces `idx * CONSTANT` with a
  deterministic lea chain per constant — `idx * 3173` reproduces exactly
  `5x, 11x, 99x, 793x` chain form. Struct-array indexing decodes directly to
  a constant multiply once the chain is measured (e.g. the `0x89d1c8` object
  array has stride 3173, the `0x683b92` array stride 45, `0x5a219c` stride 30)
- IMPORTANT: ranges.json candidate addresses go stale whenever probes are
  edited — always regenerate candidate_rva from the final lk.map before
  comparing (a stale-address diff can look like a total mismatch even when
  bytes are identical)

## `_fltused` perturbs whole-TU codegen

Defining the CRT floating-point marker `int _fltused = 1;` inside the probe
translation unit changes register allocation in unrelated integer functions
(functions that were byte-exact regressed to a mirrored load order when the
symbol was added, and recovered when it was moved out). The symbol is required
for linking whenever any probe uses `float`/`double`, because the harness
links `/nodefaultlib`. Solution: define `_fltused` in `harness.c` (a separate
object) instead — float probes link fine and integer codegen is unaffected.
Corollary evidence that MSVC 4.2 codegen is sensitive to whole-TU state, not
just per-function input: probes must be iterated as a fixpoint of the final
file, and additions anywhere in the TU can shift existing functions.

## Trailing-measurement dummy

`zztrail` must remain the final function in `.text` for size measurement of
the last probe. When appending new probes after it, add a fresh trailing
dummy (`zztrail2`) rather than moving the original — moving it changes the
preceding context of intervening probes and can perturb their codegen.

## Byte-subtraction equality idiom

`sub al,k; cmp al,1; sbb eax,eax; neg eax` — previously a documented wall —
is exactly `!(unsigned char)(x - k)` in C. MSVC emits the byte-wide
subtraction for the `unsigned char` cast, then the `< 1` unsigned carry test
becomes the zero test. The `sbb/inc` variant is `!=` in the same width.
Three display-state mode predicates (0x4ff080/0x4ff0e0/0x4ff3c0) match with
this formulation.

## Full-function disassembly cache

`tools/x86len.py` (instruction-length decoder) and `tools/x86dis.py` (minimal
Intel-syntax disassembler for the MSVC 4.2 /O2 integer subset) decode every
int3-delimited function in `.text`: 3,132 functions ending in `ret`, cached
with sizes and mnemonic sequences in `build/disasm-cache.pkl` (regenerate
with the inline script pattern from the git history). Inventory: 827 small
(<100 byte) functions with no calls, 329 small one-call functions, 345 large
no-call. The remaining undecoded opcodes are almost entirely x87 and rare
CRT instructions inside large functions; the small-function space is fully
covered.

## Unpadded adjacent functions corrupt size measurement

Not all functions in the original `.text` are int3-padded: some run
back-to-back (e.g. the member-test family at 0x4f20d0/0x4f2260, where the
`ret` is immediately followed by the next function's prologue). The
scan-to-int3 size measurement then overruns into the neighbor and the byte
comparison fails past the real end even when the encoding is correct. Fix:
measure the size at the first `ret` when the scan shows one mid-sequence,
and record the size explicitly in ranges.json. The zero-extended word read
idiom (`xor eax,eax; mov ax,[mem]; and eax,k`) is `(unsigned short)x & k`
with int promotion — MSVC emits the manual zeroing rather than movzx here.

## Width-mixed zero-init sequences

Multi-store zero-init sequences reveal member widths through the operand-size
prefix: `66 a3` (word store) vs `a3` (dword store). Getting widths wrong
does not just change prefix bytes — MSVC reorders the stores because the
scheduling is width-sensitive. The variable-zero idiom (`long z = 0;` then
assignments) forces the xor-then-reuse pattern; `(short)z` for word members.
The pixel-format descriptor initializers at 0x529650-0x52a8a0 are RGB
mask/shift/bpp records (e.g. 0xff0000/0xff00/0xff shift 24bpp,
0x7c00/0x3e0/0x1f shift 16bpp — 15/16/24/32-bit pixel format descriptions).

## Call-masked normalized comparison — the call-containing frontier

`compare_image_ranges.py --mask-calls` treats the four rel32 bytes of
coincident `e8`/`e9` instructions as matched, making call-containing
functions verifiable without reproducing the callee layout: all non-call
bytes (including push-immediate data addresses and store displacements)
still compare raw. This is a NORMALIZED result class per the project rules
and is recorded separately (`ranges-callers.json` /
`global-callers-byteexact-report.json`); the call target identity is
verified separately through the reconstruction call graph when the callee
itself is recovered. First four thunk wrappers (0x40c910/0x40eae0/0x40ebb0/
0x40d590 — push constant or data address, one callee call, add esp,4, ret)
match first-try with plain C function-pointer calls to harness-local callee
stubs. The raw comparison is always run alongside to confirm the only diffs
are call-target bytes.

## Caller batch state (as of 48 normalized-exact)

The trivially-filterable one-call vein is nearly exhausted (~30 remain, mostly
complex: sub-esp locals, member-indirect calls, mixed-width args). Two-call
sequential pairs (0x459ce0, 0x42cea0) encode directly in statement order.
Dropped/unencoded negatives: fastcall-ish ecx-implicit-parameter float thunks
(0x509b90 family), push-code-address functions (0x526980/0x52be70 — need
function-address constants in the harness), and various scheduling-noise cases
listed in sprobe.c.

## Push-code-address masking

`--mask-calls` now also masks the imm32 of coincident `push imm32` instructions
when both immediates lie inside their respective image's `.text` section. This
normalizes function-pointer arguments (atexit-style registration thunks such as
0x526980/0x52be70); the target identity is verified separately through the
reconstruction call graph. First two atexit thunks matched immediately.

## Conditional and loop idioms cracked

Forward-branch conditionals encode directly: `if (global & bit) member = 1; else
member = 0;` reproduces test/je/store/store exactly (0x40fc60 family, three
bit variants). `return cond ? 4 : 0` via explicit `long r = 0; if (...) r = 4;`
reproduces xor/zero-init + branch (0x40abc0). The first byte-exact LOOP:
0x42c150 is a do-while — MSVC emits no initial test, body first, `cmp` against
an immediate end address with backward `jb` at the tail. Key formulation:
`do { *p = (char)i; p += stride; i++; } while ((unsigned long)p < (unsigned long)END);`
with both bounds as compile-time constant expressions. While-loop form produces
a different structure (preloaded end register, upfront test) and does not match.

## Loop idioms (first byte-exact loops)

- Linked-list walk: `while (p) { member &= mask; p = *(LONG*)((BYTE*)p + off); }`
  reproduces test/je-forward + jne-backward exactly (0x4f27a0).
- Byte scan with early exit: `while (i < n) { if (byte == c) { byte = 0; break; } i++; }`
  reproduces the compare/je-forward-to-store + count-check backward-jl structure
  (0x4f4ff0). Post-loop `if (i < n)` formulation does NOT match — the original
  sinks the store into the loop body with break.
- Countdown do-while with `i--` / `while (i >= 0)` emits dec/jns (0x410b80).

## Declaration order controls callee-saved register assignment

MSVC 4.2 assigns callee-saved registers to local variables in DECLARATION
order: the first-declared loop cursor variable gets esi, the next edi, then
ebx. ScanObjects00041a550 failed with a pure role swap (cursor in edi, counter
in esi) when `long n` was declared before `BYTE *p`; swapping the declarations
made it byte-exact. This cracks the systematic part of the register-permutation
noise class for functions with multiple callee-saved locals. Nested do-while
loops with stride cursors encode directly (0x416db0: outer dec/jne countdown
around inner cmp/jl counted loop, both with the call inside).

## Declaration order controls scratch register allocation too

The declaration-order rule extends beyond callee-saved registers: in
CountedMatch000462d40 the countdown counter wanted edx and the cursor esi;
declaring `long n` before `BYTE *sp` reproduced the exact allocation, while
the reverse order swapped the roles. When a loop probe fails with a pure
register role swap, reorder the local declarations to match the reference's
initialization order. This makes most permutation-noise failures fixable in
one iteration.

## Loop-condition globals are not hoisted

MSVC 4.2 re-evaluates a global memory load inside a loop condition every
iteration. ScanStrideC000563cc0/000564fd0 only matched when the table-end
expression `a2 + 12 * LV(count)` was written inline in the do-while condition
rather than in a loop-invariant local; the hoisted form emits the load once
before the loop and fails structurally. When a reference loop reloads a global
each iteration, write the bound expression directly in the condition.

## The cmp-1-sbb-and found-or-null idiom

`sub eax,key; cmp eax,1; sbb eax,eax; and eax,ptr` is exactly
`return (found - key) == 0 ? ptr : 0;` — the sbb produces -1 only when the
difference is zero, and the and selects the pointer. Seen in the CRT
stride-table lookup pair 0x563cc0/0x564fd0.

## The while-countdown call loop idiom

`mov eax,edi; dec edi; test eax,eax; jle out` at a loop head is exactly
`while (n-- > 0)`. CrtCounted00055fc60 matched first-try with the body
`callee(a1, a3, a4); if (*a4 == -1) break;` — a CRT counted loop with an
early-exit sentinel test after each call. The word-width twin 0x561700 and
the string-copy variant 0x561740 resist: narrow-width arguments perturb the
callee-saved allocation badly enough to land in the noise class.

## Whole-TU allocation lottery can regress exact functions

CountFlag000462750 was byte-exact in one harness state and regressed to a
pure edx/ecx permutation (1+1 bytes) after unrelated probes were added to the
probe translation unit, with no formulation change. Neither declaration order
restored it. This confirms the allocation noise is a whole-TU lottery: a
correctly-formulated function can flip in and out of exactness as neighbors
change. When a previously-exact function regresses by 1-2 permutation bytes
after a batch addition, prefer dropping the noisy newcomers or moving on
rather than re-litigating the formulation.

## New exact loop idioms

- ZeroByteTable00042c130: counted byte-zero fill, stride 0x10 over 0x4000
  entries (the same object table whose word fields 0x498370 initializes).
- CountDual00041b5e0: dual-condition countdown counter (byte nonzero at
  +0xc20 and dword zero at +0x949), 4 entries stride 0xc65.
- ScanClear000462730: scan for first entry with a flag bit CLEAR, returning
  the index or -1 — encode as `if (!(*sp & 1)) return i;` inside a do-while
  with `return -1` after the loop.

## The byte-swap countdown loop and conditional list-clear walk

ByteSwap00055ce40 (CRT reverse-copy byte swapper) and ListWalkClear0004f2520
(list walk clearing a byte and two flag masks when a byte member matches)
both matched first-try. The swap loop is `while (n-- != 0)` with the
interleaving `t = *a; *a = *b; a++; *b = t; b++` — encode the increments
between the stores exactly as the reference schedules them. The list-clear
walk is a plain while form; byte member comparisons use a zero-extended load
`(long)(unsigned char)member == v`.

## Pointer-array flag loops with straight-line mask tails

MaskObjects00040eb00 (98 bytes) matched after one declaration-order flip: a
counted loop OR-ing flags through a pointer array (stride 8, member +4) with
the count global reloaded in the do-while condition, followed by four
straight-line and-mask operations that reload the base global each statement
plus a conditional fifth. Key points: write the base reload literally per
statement (no caching local — the reference reloads because memory may
alias), and declare the cursor before the counter when the reference loads
the base into eax first.

## Session inventory and noise-class status

After the loop-idiom batches: 270 raw byte-exact plus 60 normalized callers.
The dominant remaining blocker for small functions is the edx/ecx scratch
permutation lottery — a large fraction of otherwise-correct formulations land
at exactly 1+1 unmatched bytes with no formulation-level fix; declaration
order sometimes controls it (CountedMatch000462d40, MaskObjects00040eb00)
and sometimes does not (CountFlag000462750, ZeroMembers0004d1420,
GlobalTriple000419a60). The allocation is whole-TU context sensitive, so
previously-exact functions can regress when probes are added; treat 1+1
permutation diffs as correct-formulation noise and move on rather than
iterating.

Negative results: ScanWord00055c560 (word scan with branchless epilogue —
the ternary produced branches instead of sbb/and), CrtTableInit00055ac30,
WordCopy00055b420 (the redundant mov edi,edx per iteration is an MSVC quirk
the natural encoding does not reproduce), IndirectThunk0004998a0 (calls
through memory operands `call [imm]` do not fall out of function-pointer
casts — needs a memory-resident pointer formulation), 0x425200 family
(thiscall ecx-implicit), stosd/stosb memset sequences (0x454ea0, 0x4b26c0 —
need intrinsic memset experiments).

## Lottery regression traded for a larger win

MultiCall000416db0 (previously exact) regressed to 4+3 noise bytes when
WrapStore000445c20 and CopyTriple0004b2200 joined the probe TU; probe order
swaps did not restore it. Since the newcomers contribute 82 exact bytes
against MultiCall's smaller range, MultiCall was dropped to the noise
backlog — its formulation was proven correct in an earlier TU state, so this
is pure allocation lottery. Revisit when the harness supports multiple probe
TUs, which should decouple the lottery entirely.

New exact: WrapStore000445c20 (call with two word members, store word
result, then flag mask — natural encoding) and CopyTriple0004b2200 (zero a
global, call for a pointer, copy the result triple through the out arg).

## The single-TU harness has hit its scaling wall — next infrastructure task

The probe translation unit now contains ~330 functions, and whole-TU register
allocation noise has become systemic: adding two new exact probes
(WrapStore000445c20, CopyTriple0004b2200) regressed three previously-exact
functions (ByteScan0004f4ff0, ListFind00054de60, MultiCall000416db0), and
removing the newcomers did NOT restore them — the lottery state does not
revert. All three regressed functions were proven byte-exact in earlier TU
states, so their formulations are correct; they are dropped to the noise
backlog purely because the current TU allocates differently.

The fix for the next session: split probes into per-function translation
units with incremental object caching. Design:

1. Generate one .c file per probe function, each containing the shared
   prelude (typedefs, dta_58f150 extern, LV/WV/BV macros, callee externs)
   plus exactly one probe function.
2. Compile each probe TU separately; cache the .obj by content hash so
   proven functions never recompile. Only new or changed probes pay the
   wine/cl cost (~2-3 s each).
3. Link all objects into lk.exe as today; placement tuning is unaffected
   because the linker layout is already symbol-driven.
4. Each function's codegen becomes independent of every other function —
   the lottery is eliminated entirely and exactness becomes a stable
   property of the formulation alone.

Until then, expect batches to be zero-sum or worse once the TU grows; prefer
small batches and verify net byte gains when regressions appear.

## Session state

268 raw byte-exact (5,194 bytes) + 59 normalized-exact callers (1,360
bytes), both --require-exact exit 0. Remaining inventory <=100 bytes:
183 nocall linear, 196 nocall forward-branch, 115 onecall linear, 133
onecall forward-branch, 87 nocall loop, 34 onecall loop, 165 multi
forward-branch, 63 multi linear, 33 multi loop. The biggest untapped veins
are the forward-branch conditional classes and the onecall linear wrappers.

## Per-probe-TU build implementation started

`build/revtest/setters/splitbuild.py` now splits `sprobe.c` into a shared
`prelude.h` (typedefs, externs, and all macros collected file-wide — note LV2
and friends are defined mid-file, not at the top) plus one `.c` file per
probe function under `ptu/`, compiling incrementally with content-hash
object caching. First full compile takes minutes; subsequent iterations only
recompile changed probes. Remaining wiring for next session: link all
`ptu/*.obj` files instead of `sprobe.obj` in `tune.py` (watch linker
command-line length — may need a response file), then re-tune placement and
verify the existing exact set survives the transition. Once verified, retry
the lottery noise backlog — ByteScan0004f4ff0, ListFind00054de60,
MultiCall000416db0, CountFlag000462750, WordCount000502060,
ListWalkCountByte0004f21f0, ScanLen00055b680, ZeroMembers0004d1420,
MemberTransfer0004e9e50, GlobalTriple000419a60, CountdownCall trio
(0x4283b0/0x47e2a0/0x47e2d0), SearchGlobal000412930, SearchIdx00040d5e0
family, WrapStore000445c20, CopyTriple0004b2200 — all of which were byte- or
near-exact in some TU state and should become stably exact once allocation
is decoupled.

## Per-probe-TU harness is live — the lottery is over

`splitbuild.py` now splits `sprobe.c` into one translation unit per probe
function under `ptu/` (shared `prelude.h` with all file-wide macros and
prototypes — watch for single-line function bodies and BYTE/float return
types, both initially missed), compiles incrementally by content hash, and
`tune.py` links all objects through a linker response file `@lk.rsp`. The
first full compile takes minutes; after that only changed probes recompile
and an iteration cycle takes seconds. Cross-function allocation regressions
are impossible: exactness is now a stable per-function property.

Transition results: 59/59 callers survived exactly; 8 of 268 raw ranges
regressed, meaning their single-TU exactness had been partly lottery luck.
Two backlog functions immediately became exact (ScanLen00055b680,
CrtCounted000561700). Net stable baseline: 261 raw + 60 callers.

IMPORTANT reframe: register-permutation noise in per-TU mode is NOT random
lottery anymore. A persistent 1+1 diff now means the original function's
allocation was influenced by its ORIGINAL translation-unit neighbors, which
islands compilation cannot reproduce. Declaration-order flips are too blunt
to fix these (they restructure wholesale). The long-term fix is reconstructing
original compilation-unit groupings. For harvesting new functions this does
not matter: most small functions allocate simply enough to match regardless.

Iteration economics have changed completely: formulation experiments cost
seconds and never regress neighbors, so iterating on near-misses is now
cheap and safe.

### Forward-branch conditional batch (268 exact)

Four more forward-branch no-call functions byte-exact in the per-probe-TU harness:

- `CondClearPtr00040d7d0` (43 bytes): guarded double-zero clear (`cmp mem,eax; je skip` where eax was just zeroed), then `index*0x80 + table_base` stored through a parameter -- the scaled-add falls out of `idx * 0x80 + (long)(dta_58f150 + off)` naturally.
- `ModeStore00040fd10` (68 bytes): a three-way mode store. Key idiom: when the reference compares a value against several constants with `je` jumping *forward* to store-blocks laid out at the end (each `mov [mem],imm; ret`), the original source is a **switch statement**, not an if/else chain -- the if/else form compiles to inverted `jne`-skip-over-inline-stores.
- `ClampSpeed000417470` (59 bytes): signed `x*3/4` division (lea 3x, cdq, and edx,3, add, sar 2 -- the classic signed-divide-by-4-with-truncation sequence MSVC emits for `/ 4`), low-bit-and byte store, then signed-byte clamps `[8,0x20]`, returning `movsx` of the clamped byte. Note the function-size scan truncated it mid-function: the `movsx eax, byte[mem]; ret` tail was initially misread as padding garbage, and the identical twin function immediately follows.
- `FlagPair00040cc10` (27 bytes): nested positive bit tests. Two encoding facts: (1) `if (w & 0x400) { if (!(w & 0x800)) return 1; } return 0;` produces the shared-zero-return-at-end layout, while the logically equivalent negative-guard form (`if (!(w & 0x400)) return 0; ...`) produces inline return-0 blocks -- tail merging only happens when the zero return is a single shared statement. (2) The reference partially reloads `ax` over the pointer held in `eax` **without zero-extending** (`mov ax, [eax+0x35]` after `mov eax, [esp+4]`), which a plain `short` type reproduces; an `(unsigned short)` cast instead forces the xor-zero-then-16-bit-load sequence in a different register.

### Conditional batch two (272 exact)

- `ModeReset000417c00`: another partial-register witness -- the reference loads the word argument with `mov ax, [esp+4]` (upper eax never zeroed), stores it with a 16-bit `mov [mem], ax`, and tests with `test ax, ax`. Both the `short` parameter type and the `WV` word-width store were required; `unsigned short` or a dword store each changed the instruction selection structurally. Combined with FlagPair00040cc10 this confirms: MSVC 4.2 emits partial-width loads/stores whenever the type system proves the upper bits dead, so width precision in the C source is non-negotiable.
- `TableProbe0004194b0`: five-`lea` multiplication chain for `x * 3173` falls out of plain `x * 3173` in C -- MSVC's strength reduction picks the exact same lea factorization (5x, 11x, 99x, 793x, 3173x). Multiple `return 0` statements merge to a single tail when written as nested positive conditions; the function returns `char` (al-width moves, not eax).
- `ModeFlag00041fad0`: early-return guard on a word mode global, then a read-modify-write byte whose set/clear branch is selected by a second byte global -- written as a single if/else updating a local then storing once.
- `Accum00041b550`: `table[12*a + b] += c` with a signed char index (`movsx`), the `0xff` sentinel encoded as `a == -1`. The scaled-index-add `[ecx*4 + base]` reproduces directly.
- splitbuild.py now recognizes `char`/`unsigned` return types when splitting probes (TableProbe was silently dropped, breaking the link with an unresolved external -- the empty-map failure mode is now documented here: when lk.map is zero bytes, run the LINK step manually to see the error).

### Conditional batch three (275 exact)

- `WordTableStore0004236d0`: `word_table[3*a + c] = b` with all three args `short` -- negative-index guard `if (a < 0) return` (`test ax,ax; jl`), movsx sign extension of the indexes, scaled word store `[ecx*2 + base]`.
- `ModeCopy000442a60` (70 bytes): conditional byte-copy cascade. MSVC hoists `cmp byte[mem],2` *before* an intervening byte copy because `mov` doesn't clobber flags, deferring the `jne` until after -- the C source needs no special ordering, the compiler reproduces the layout from the natural `if (x == 2)` form.
- `CondWordUpdate000442480`: comparing two zero-extended words as a 32-bit `cmp eax, ecx` requires the values to be promoted to `long` temporaries in the C source. Writing `unsigned short` variables and comparing them directly lets MSVC narrow the compare to a 16-bit memory form (`cmp ax, word[mem]`), which is a structural mismatch. Rule: when the reference shows xor-zero + partial-width load + 32-bit compare, the original variables were int-width.

### Conditional batch four (281 exact)

- `RingDist000461d40`: circular distance on a byte ring -- `v = b - a; if (v < 0) v = a - b; if (v > 0x80) v = 0x100 - v` matches first-try, MSVC keeping the exact subtraction forms written (no abs idiom folding).
- `InitOrClear00047ac30`: `memset(ptr, 0, 0x3c)` compiles to `xor eax,eax; mov ecx,0xf; rep stosd` inline -- the first confirmed small-constant-memset expansion, with a `push edi`/`pop edi` bracket MSVC adds because stosd uses edi.
- `CondSubWord000466f00`: a 16-bit subtraction whose subtrahend arrives as a full dword argument load (`mov ecx,[esp+0xc]`) then narrows to cx in `sub word[mem],cx` -- parameter type must be `long`, the width narrowing comes from the short member type.
- `ModeStore000451b40`: else-if chain comparing one value against three globals with byte stores 0x10/0x18/0xc -- straightforward match.
- `WordCmp000451b80`: unsigned-word three-way compare. The `sbb eax,eax; and eax,-2; inc eax` branchless sign result after the equality branch is exactly what `return x < y ? -1 : 1` generates -- the CF surviving the intervening `jne` because conditional jumps don't clobber flags.
- Negative: `BitPack000448cd0` -- MSVC 4.2 algebraically reassociates `(x>>1)<<4` shift chains regardless of source formulation (`<<`, `*16`), folding the final shift into the addressing scale. The reference's explicit shr/shl sequence implies a formulation the algebraizer doesn't recognize, possibly through a temporary the original used twice. Dropped to the noise backlog.

### Bit-flag family near miss (283 exact)

- `TableGet00048c680`: five-lea multiplication chain for `1569*x` (`x*4, *3, +x=49x, *4=196x, *8+x=1569x`) then `table[n + 2*1569x]` dword fetch -- plain C multiply reproduces the whole chain.
- Negative: the nine-member `0x48eb10`-`0x48ed10` bit-flag family (or/and mask selected by a byte argument on a 45-byte-stride record indexed by a sign-extended global byte) reduced to a consistent 1+1-byte diff: the reference keeps the `i*5` lea result in **ecx** while the harness allocator reuses eax. Three formulations (pointer temp, inline index, two-step multiplication) all normalize to the same eax choice; the multi-step forms are algebraically re-associated back. The lever that would crack it is whatever liveness subtlety kept eax occupied in the original -- possibly the record index being used in a second expression. Preserved in the probe file, dropped from ranges; nine functions await one allocation insight.
- Encoding notes that did prove out in the family: `== 0xff` unsigned sentinel test compiles to memory-direct `cmp byte[mem],imm` while the signed index reload becomes `movsx eax, byte[mem]` only when the index variable is declared `long` (a signed char variable instead produces byte-load + register-extend); the complex `[ecx+8*ecx+disp32]` or/and addressing requires the index expression inline in the access, not through a pointer temporary.

### Conditional batch five (288 exact)

- `SelectGlobal0004afeb0`: movsx byte-arg three-way selector over globals, encoded as a switch with fall-through default -- matches first-try, confirming the switch-layout idiom generalizes beyond store chains.
- `ModeBit0004b36b0`: two sentinel values (0 and 0x100) sharing a merged and-mask epilogue; written as `if (v != 0 && v != 0x100) {or; store} else {and}`.
- `CondByteStore0004ba5b0`: byte member store guarded by the `0xff`/`== -1` sentinel.
- Negative: `RangeTest000493210`/`RangeBitTest000499970` compare-chain layout noise (MSVC chose memory-direct compares where the reference loads once into a register); `LazyClamp0004a2530` -- MSVC eliminates the unconditionally-overwritten inner store, so the original must have a formulation that keeps it live (perhaps a structure where the overwritten-store deduction does not apply). All three preserved in probe form.

### Conditional member vein (297 exact)

Nine first-try matches from the `0x4c50f0`-`0x4de720` band: mode-selected member stores (test-bit and cmp-byte-zero variants in both polarities), double-sentinel byte store, sar-9 clamped byte store, or/and member flag propagation, the bitfield-extract-or-signextended-member select. Two lessons:

- The disassembly cache conflates adjacent small functions -- `0x4c4cb0`+0x20 and `0x4c5110`+0x20 turned out to be *separate* functions; correct boundary detection requires counting the actual instruction bytes to the first ret rather than trusting the scan size. Encoding with the true boundary fixed a phantom mismatch immediately.
- Negative: `BitTestRet0004c31e0` -- the reference uses a branchy `test dword[mem], edx` after precomputing `1<<v` in edx, but MSVC compiles the C form branchless (and/sbb booleanization) in both the direct and temp formulations. The original likely differs in a way that defeats the booleanization -- perhaps the return values or the test form. Noise backlog.

### Conditional batch six (304 exact ranges)

Nine more probes from the `0x4e9b70`-`0x4f6020` band, all raw-exact. The
setters harness now compares 304 ranges / 6316 bytes with zero unmatched
bytes (`research/global-setters-ranges.json`,
`research/global-setters-byteexact-report.json`):

- `RingDist20004e9b70` (33 bytes): the `RingDist` idiom with a `0x800` ring and `0x400` half. `long v = (long)a - b; if (v < 0) v = -v; if (v > 0x400) v = 0x800 - v;` keeps the absolute-value subtraction and `mov ecx,0x800; sub ecx,eax` tail exactly as written.
- `MemberOps0004f2440` (26 bytes): byte bit-clear at `+0x7f`, byte store of the low arg byte at `+0xaf`, then a dword `and [p+0x14], ~0x2000` guarded by `v == 0`. The guard tests the retained dword argument after the byte store -- `mov` does not clobber flags, so the natural statement order is the reference order.
- `IndexedBitTest0004f25b0` (37 bytes): `long i = (unsigned char)p[0x2c]` reproduces `xor ecx,ecx; mov cl,[eax+0x2c]`; the stride-5 bit table is addressed as `test byte [ecx + 4*ecx + 0x5a6f79], 8`, which the spanning-array idiom reproduces from inline `BV(base + i*5) & 8`. Positive nested guard on `p[0xaf] == 0` merges both zero returns into one `xor eax,eax; ret`.
- `NestedByteTest0004f39f0` (40 bytes): `p[0x2c] == 0x21` gate, then a kept-in-`cl` `p[0x2d]` tested for 3, then 2 with `p[0xa8] <= 4`. Plain nested positive conditions give the reference `cmp 3 / je +1; cmp 2 / jne -1; cmp [p+0xa8],4 / jbe -1` layout and shared one-return.
- `LazyInit0004fcf90` (30 bytes): one-shot initializer guard on dword global `0x5d5730`; the zero path stores 1 and copies dword `0xa68fd0` into `0x5d572c`. No idiom surprises.
- `FlagPairTest0004feed0` (27 bytes): nested positive bit test (`[0x87cabc] & 1`, then `[0x89c6e7] == 0`) reproduces the shared-one-return shape already seen in `FlagPair00040cc10`.
- `TripleCond0004feef0` (45 bytes): three-level positive guard (`[0x89d17c] & 0x20`, `[0x87cac0] & 1`, then `[0x89c6e7] == 0 || == 0xd`) also merges to a single one-return epilogue.
- `WordSelect0004f6020` (29 bytes): word selected from `p+0x5a2` or `p+0x36a` by `p[0x5b4]`. Two separate `mov ax,[...]; ret` tails confirm the `short` return type; the upper `eax` is never zeroed.
- `MemberTest0004f4f40` (27 bytes): `if (v == 0 || v == 6 || v == 0x13) return 0; return 1;` matches the three branch-to-zero tests and final inline zero return.

The last one was initially filed as an allocation mismatch: the first probe
used the negative-guard formulation `if (v != 0 && v != 6 && v != 0x13)
return 0; return 1;`, which is the logical inverse of the reference and
produces the opposite branch polarity. Compare the probe's return values
against the reference before diagnosing register allocation -- a wrong
predicate can look like layout noise at the instruction level.

### Medium tier batch seven (314 exact ranges)

Ten more functions from the `0x8e30`-`0x16a800` medium picks were harvested
through the per-probe-TU harness. The setters harness now compares **314
ranges / 6655 bytes** with zero unmatched bytes
(`research/global-setters-ranges.json`,
`research/global-setters-byteexact-report.json`):

- `BitSetStride70000408e30` (32 bytes): `table[idx].flags |= 1 << bit` over a
  56-byte stride. The `lea edx,[8*eax]; sub edx,eax` pair is MSVC's
  strength reduction for `idx * 7`; the address scale of 8 then completes
  `idx * 56`. The bit argument is a byte (`mov cl,[esp+4]`).
- `BitMask70000c2b40` (32 bytes): same stride reduction, then a byte load at
  `p + 0x96071e + idx*56` masked with `0xf`. The large displacement is kept
  index-relative because the second argument is the base.
- `BitClear70000c2be0` / `BitOr70000c2c10` (36/34 bytes): the first probes
  declared the shift count as `char`, which emitted `mov cl,[esp+8]`; the
  reference loads the full dword (`mov ecx,[esp+8]`) and only narrows with
  `dec cl`. Declaring the argument `long` fixed both. Difference between the
  twins is only the `not eax` before the `and`.
- `BitSet70000c2c40` (32 bytes): the no-`dec` sibling of the pair above,
  base `0x96070a`.
- `DivMod80000f5e50` (35 bytes): signed divide by eight. The first probe used
  a four-argument signature with a dummy leading parameter; the reference's
  `push esi` shifts the frame so the value is the *first* argument. With
  `(long n, long *rem, long *quot)` and a reused quotient the exact
  `cdq/and 7/add/sar 3` sequence and `n - q*8` remainder fall out.
- `CopyPair00012c2b0` (16 bytes): two dword copies `p[2]=p[0]; p[3]=p[1]`.
- `MemCopy0001514a0` (33 bytes): the `rep movsd/movsb` intrinsic. The
  reference loads the destination into `eax` and keeps it there, which is
  the intrinsic's *return value*; declaring `return memcpy(dst,src,len)`
  reproduced the `mov eax,dst; mov edi,eax` and the `edx` length register
  that a plain discard form did not. The first parameter is unused.
- `MemSet0001514d0` (49 bytes): `return memset(dst,value,len)` with the value
  as the fourth-position fill argument and a dummy first parameter; the
  returned destination in `eax` matches the intrinsic.
- `ReadBE000151640` (40 bytes): big-endian dword reader. The natural
  `((p[0]<<8)+p[1])<<8+...` form is algebraically reassociated by MSVC 4.2,
  which loads `p[1]` before `p[0]`. Routing the bytes through a
  `volatile unsigned char *` view pins the load order and reproduces the
  `xor edx,edx; mov dl,[p]; shl edx,8; ...` accumulator exactly. The
  add-then-shift statement order (rather than shift-then-add) is also
  required.

Negative results preserved in the probe file but not claimed:

- `PairFetch000116b80` (39 bytes): the reference keeps the table pointer in
  `ecx` and the output pointer in `edx`; every formulation tried allocates
  them the other way (`lea edx` before loading the output pointer). This is a
  pure scratch-register permutation, not a semantic difference.
- `Shift96_00016a800` (62 bytes): a 96-bit left shift that extracts the two
  carry bits with `and 0x80000000; shr 0x1f`. MSVC 4.2 folds the `and` away
  in every natural C form (`(lo & 0x80000000) >> 31`, `(lo >> 31) & 1`), so
  the exact two-instruction carry form and its `edi`/`esi` allocation remain
  unreproduced. It needs the original translation-unit context rather than a
  standalone probe.

### Medium tier batch eight (322 exact ranges)

Eight further medium picks from the `0x4c50`-`0x15b6d0` band reproduced raw
exactly. The setters harness now covers **322 ranges / 7010 bytes** with zero
unmatched bytes (`research/global-setters-ranges.json`,
`research/global-setters-byteexact-report.json`):

- `PackBytes0000404c50` (44 bytes): builds a `short` from the high bytes of
  two word loads (`word[p] >> 8` and `word[p+2] >> 8`), each masked with
  `0xfe`, through a two-byte stack temporary. The word-load-then-`ch`/`ah`
  access is what the reference emits; byte-typed source produces byte loads
  instead.
- `RectInit000040cde0` (70 bytes): eight dword field stores from two
  sign-extended global bytes shifted left 16 and decremented. Store order is
  `0, x, x, y, y, 0, 0, 0`; keep that literal order.
- `StrideCompare000041b4c0` (45 bytes): signed-byte index times 3173 through
  the five-`lea` chain, two dword member sums and a `setl` byte result.
- `IndexChain0000432210` (32 bytes): `char` index into a 45-byte record,
  then a signed-byte value times seven indexing a signed-word table. The
  medium scanner reported 54 bytes because it overran the `ret` into the
  following function; the walked size is 32. The table fetch is
  `movsx eax, word[...]`, so the return type must be `long`, not `short`.
- `WordFlagCopy00004f44b0` (31 bytes): word table fetch by dword index, an
  `or` of a member dword and a word store.
- `ZeroGlobals00004fdb80` (35 bytes): four dword clears plus one global copy;
  the source value is loaded before the clears.
- `StringCopy0000500040` (42 bytes): `strcpy(dst, src)` expands to the
  `repne scasb` length scan followed by `rep movsd`/`movsb`.
- `FnTable000055b6d0` (56 bytes): five function-address stores, with the
  duplicate constant kept in `eax`.

Negative results preserved in the probe file but not claimed:

- `TableLookup0000405050`: needs the reference's word-load + `ch`/`ah`
  high-byte extraction before building a packed 16-bit index. Byte-typed
  source emits byte loads and a different stack temporary.
- `MemberWordOps000040cb90`: the reference orders `load word`, `store byte`,
  `or bit`, while the probe schedules the `or` one slot earlier. Pure
  scheduling; the operation stream is otherwise identical.
- `MemberInit000040cc30`: only the first two argument loads are swapped
  (`p` before `a2` in the reference). Every formulation tried loads `a2`
  first. Four bytes differ.
- `InitDivide000041d410`: the zero constant lands in `ecx` and `0x100` in
  `eax` in the reference; the probe swaps them. The arithmetic tail is exact.
- `ReadLE0000551670`: the byte-swapped twin of `ReadBE000151640`; the
  accumulator lands in `ecx` instead of `edx`. The volatile load-order fix
  from the big-endian reader is not sufficient here.
- `CopyQuad00004afac0`: MSVC folds the constant destination pointer into
  absolute stores where the reference keeps `0x89bbaf` in `edx`. This is the
  same constant-base folding wall recorded for `0x47ac10`.
- `BlockCopy00004a2920`: the `memcpy` intrinsic loads the destination
  register before the `+0x1c0` source adjustment; the reference adjusts the
  source first. Operation stream is otherwise identical.

### Thiscall-shaped bodies via `__fastcall` (371 exact ranges)

The pinned MSVC 4.2 rejects `__thiscall` in C with error C4234 ("reserved
for future use"), so ordinary probe bodies cannot place a value in `ecx`.
`__fastcall` with a single dummy parameter does: the first argument is
passed in `ecx`, and an `ecx`-only body compiles to the same bytes as the
thiscall reference. Symbols are decorated (`@name@4`), so the harness
declaration must also be `__fastcall`; `splitbuild.py` now recognizes the
keyword when splitting probe TUs. This unlocked forty-nine functions from
the tiny scanner's remaining vein, all raw exact:

- member getters (`mov eax, [ecx+off]; ret`), including byte and word
  returns (`mov al`/`mov ax`) and the zero-extended `xor eax, eax; mov ax`
  form
- zero-initializers that set one or several members through a `long z = 0;`
  value (MSVC uses `xor eax, eax` and register stores rather than immediate
  stores), with the self-returning variants ending in `mov eax, ecx`
- constant tag stores (`mov dword ptr [ecx], imm`)
- `lea eax, [ecx+8]`, member difference and byte-flag setters

The increment getter `0x460880` is a useful allocation witness: the memory
form `(*(long *)(p + 8))++` compiles to `inc dword ptr [ecx+8]`, while the
reference loads, increments and stores. Writing `return ++*(long *)(...)`
makes the value live and reproduces `mov eax, [ecx+8]; inc eax; mov
[ecx+8], eax`.

Limit: this trick only covers bodies whose arguments arrive through `ecx`
alone. A thiscall function with stack arguments cannot match because
`__fastcall` would move the next argument into `edx` instead of leaving it
on the stack. Those remain in the unclaimed backlog.

A follow-up pass added six more from the same vein: two tag constructors
(`0x171130`, `0x184fd0`), a string-initializing constructor at `0x16e730`
(two dword clears, then `strcpy` from the constant at `0x59c1d8`, returning
the object), a global flag `or` at `0x206d0`, and the twin post-increment
fetch routines `0x15fce0`/`0x161780` (`(*pp)++; return (*pp)[-1];` reproduces
`mov ecx,[eax]; add ecx,4; mov [eax],ecx; mov eax,[ecx-4]`).

Near misses left unclaimed:

- `TC_Init25200` (56 bytes): only the `mov eax, ecx` self return is
  scheduled one slot earlier than the reference, between different member
  stores. The store stream itself is identical.
- `Bump32_286e0` (23 bytes): a 32-byte bump allocator over the counter at
  `0x59c288`. MSVC algebraizes every formulation to `shl eax,5` plus a
  memory `inc`, while the reference copies the counter to `ecx`, increments
  `eax`, shifts `ecx` and stores `eax`.
- `ZeroConst7ac10` (17 bytes): constant-base pointer folding again; the
  reference keeps `0x89798d` in `ecx`, the probe uses `mov [abs],eax`.

A scan of the full 3,132-function inventory for small ecx-only bodies
(no stack references, 36 bytes or less) found 111 more candidates.
Fourteen of the simple ones are raw exact and now claimed: two tag/holder
constructors, an eight-member zeroer, three getters, a 0x1100-byte inline
`memset` at `self+0xbc`, the `0x270f` sentinel decrement, a zero-tag
initializer, the `x != 0` zero-test idiom (`cmp [mem],1; sbb eax,eax; inc
eax` — the `cmp ...,1` is the borrow-based zero test, *not* a comparison
against one), two conditional getters, and a null-checked member fetch.

Near misses from the same scan:

- `TC_Cmp177bf0` / `TC_Cmp177c10`: the reference materializes `mov eax,1`
  after the `cmp` and branches with `jae`, while every C comparison form
  tried (`>=`, inverted `<`, both ternaries, early-return chains) compiles
  branchlessly to `sbb eax,eax; inc eax` or hoists the `mov eax,1` above the
  loads. The operand order and comparison itself are correct.

The setters harness now covers **391 ranges / 7711 bytes** with zero
unmatched bytes (`research/global-setters-ranges.json`,
`research/global-setters-byteexact-report.json`).

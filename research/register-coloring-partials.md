# Register-coloring partial results

Three fully-decoded pure-leaf functions whose reconstruction matches semantically and structurally but differs in MSVC's register coloring, stable across all tested source variants. Probe artifacts in `build/probe-batch27/`. Re-entry condition: a technique for biasing MSVC 4.2's register allocator (none of declaration order, computation order, temporary splitting, or loop restructuring had any effect — the output bytes were identical across all variants).

- `0x0001a40` (67 bytes) — thiscall member list search. Reference keeps the walk pointer in `esi` and the hit accumulator in `eax`; MSVC consistently swaps them. Everything else matches: partial-register unsigned-char index load, byte flag masking logic, loop rotation, `ret 8`.
- `0x0001d410` (57 bytes) — state-block initializer. Reference materializes zero in `ecx` and `0x100` in `eax`; MSVC consistently inverts. Store order, the `mov imm32` literal, and the `cdq`/`idiv` tail all match exactly.
- `0x0001b580` (64 bytes) — bitflag test-and-set with counter increment over the stride-48 table at `0x969dc6`. Reference materializes the shift mask in `eax` and uses `edx`/`esi` for the address chain; MSVC consistently uses `esi` for the mask. Signed-char index (movsx form) confirmed and reproduced.

## Additional partials from probe-batch32 (`build/probe-batch32/`)

- `0x00030f30` (49 bytes) — scale-chain table leaf. Everything matches except MSVC materializes the shared `i5*9` multiply as a common subexpression before both uses, while the reference folds `ecx+8*ecx` independently into each instruction's addressing mode (the two uses have different displacements so no CSE applies there). No tested source form prevented the CSE.
- `0x00032da0` (67 bytes) — movsx word pair tolerance test. Reference uses the `cdq; xor; sub` branchless absolute-value idiom; the `if (d<0) d=-d` source form compiles to branchy `jns/neg` code. Needs a source form that produces the cdq idiom (possibly `abs()`-like bitwise expressions); untried.
- `0x0000e440` (66 bytes) — entry-array cleanup loop, displacement converged. Same callee-save register permutation blocker as the other coloring partials: reference uses edi=obj/ebx=entries/esi=index, MSVC consistently picks esi/edi/ebx across for/while/restructured variants.
- `0x000306a0` (37 bytes) — member-call-on-local plus the `inc/cmp/sbb` booleanize idiom (the `r==-1` source form reproduces the tail exactly). Remaining diff: the local object address — reference passes `esp+0xb` (top byte of the 4-byte frame slot), candidate `esp+8` — suggests a 1-byte object placed at the top of the slot; the `char data[1]` variant was compiled but not verified before the iteration was stopped.
- Harness iteration note: probes whose displacement is tiny (e.g. `0x00035730` targets +0x2c forward) can never converge in a multi-probe link because the stub cannot be closer than the other probe bodies — such probes must link LAST or in their own link.

## Additional partials from probe-batch34 (`build/probe-batch34/`)

- `0x00087e30` (50 bytes) — thiscall member, memcpy reproduces `rep movsd` exactly, stdcall callee correct. Remaining diff: MSVC schedules the `counter++` increment after the first push and colors the third argument into ecx (free post-increment), while the reference loads all three arguments before the increment with edx for the third. Local-materialization variant compiled identically.
- `0x0009a630` (61 bytes, 49 references — high value) — zero-terminated word-array iteration calling one of two per-element operations. Remaining diffs: the reference zero-extends by pre-zeroing ebx before the loop and writing only bx inside (loop-invariant partial-register idiom) while MSVC emits an in-loop `movzx`; and the iterator/total/word register roles rotate. Try: restructuring so the word variable is provably dead between iterations, or declaring it `unsigned int` with a mask.
- `0x00116d30` (50 bytes) — table-selection forwarder, branchy compare structure now correct. Remaining diff is pure eax/ecx coloring of the selected value (reference uses eax for the selection chain across all paths; MSVC persistently picks ecx across four source variants).
- Harness/solver notes: per-probe solo links with direction-aware single-axis iteration (`fsz -= err` for backward targets, `+= err` for forward) converge in one or two rounds once shapes are exact; `0x00126480` and `0x00178570` each converged in one iteration.

## Additional partials from probe-batch35 (`build/probe-batch35/`)

- `0x00039240` (46 bytes) — flag-clear plus refcount-decrement member operation. Everything matches except the decrement: the reference uses direct `dec word[esi+0x70]` with the zero test folded into the decrement flags, while MSVC 4.2 emits load/dec-word-in-register/store plus a separate compare across four source forms (post-decrement, pre-decrement in condition, `!--` forms). Displacement iteration converged independently, so the entry is one fold short.
- `0x0009bb20` (63 bytes) — fixed-point reciprocal scaling leaf writing two outputs. Reference divides by the memory operand directly (`idiv dword[esp+0xc]`) and uses scaled indexing for the first table plus a materialized `lea ecx,[eax*4]` for the second; MSVC caches the divisor and hoists a `shl eax,2`. Arithmetic-decomposition noise class.

## Additional partials from probe-batch37 (`build/probe-batch37/`)

- `0x00051390` (63 bytes) — rectangle overlap leaf. Control-flow structure matches with the single-expression form, but the reference reads the bound word twice (edx/esi) and uses edi for the second coordinate while MSVC CSEs the double read and compares with flipped operand order across six source variants (`&&`/`||` polarity, `!(x>bx)` forms, duplicated reads, volatile). Same comparison-canonicalization family as the scan twins.
- `0x0009bdf0` (46 bytes) — byte-scan loop with char return now correct. Remaining diff: the reference emits a dead `mov eax,esi` copy of the pre-increment pointer immediately before incrementing esi — possibly evidence the callee receives a hidden second input in eax or the loop was written with a for-update clause. Untried: for-loop with update clause.

## probe-batch38 partial (`build/probe-batch38/`)

- `0x000434e0` (57 bytes) — everything byte-exact including the embedded pointer store (`mov dword [0x96aa74],0x96aaba`, reproduced via `*(void **)&image_data[...] = &image_data[...]`), the bit-test inversion, both `push ebx` uchar-argument calls, and all three displacements. Sole remaining diff: the reference prologue zero-extends the byte param for the test (`xor eax,eax; mov bl,[esp+8]; mov al,bl; test eax,eax`) where MSVC compiles every tried form (`int x=b` local, direct test) to the shorter `test bl,bl`. Untried: an explicit `(int)b==0` cast in the condition, or a use of the zero-extended value later in the function. The `push ebx` argument passes confirm both callees take `unsigned char` parameters (upper ebx bits are never cleaned).
- Harness note: batch38's `run38.py` now implements correct nested filler placement — each filler strictly between its stub and the probe, backward axes ordered far-to-near before the probe, forward axes near-to-far after it. The triangular system converged in 3-4 iterations for both a 6-axis mixed-direction probe (`0x1009e0`, now integrated) and a 3-axis probe.

## probe-batch38 precise decode notes

- `0x0009bdf0` exact loop structure now decoded: `bl=1; while (byte[esi]!=0x21) { push esi; mov eax,esi (dead); esi+=0x120; call 0x9beb0; esp+=4; test al,al; if (!al) bl=0; } return bl in al`. The post-increment byte test reads the NEW esi (do-while rotation with the initial test hoisted). Untried source form: `char *q=p; p+=0x120; if (!helper(q)) r=0;` inside the loop — the increment scheduling before the call is natural, but the dead `mov eax,esi` copy remains unexplained; possibly the argument expression was a cast or the copy is an artifact of the callee-saved evaluation order. The `(int)b==0` cast for `0x434e0` compiled identically to `test bl,bl` — negative result confirmed.

## probe-batch41 member partials (`build/probe-batch41/`)

- `0x0012be90` (53 bytes) — thiscall member: 8-iteration do-loop calling an operation over a stride-0xc member array, then `T(0x18)`, store at `this+0x60`, stdcall import-indirect through `0xd0c6f4`, return this. All logic matches; the register allocation is mirror-shifted (reference: esi=counter, ebx=stepping pointer, edi=this; MSVC assigns counter to ebx regardless of declaration order across for/do-while forms).
- `0x0012bed0` (32 bytes) — thiscall member: operation call, stdcall import-indirect of `this+0x60` through `0xd0c6f8`, then cdecl operation on the same field. Everything matches except the second field reload uses eax in candidates vs ecx in the reference — the value is loaded twice in both (no caching), pure coloring coin-flip.

## probe-batch44 partial (`build/probe-batch44/`)

- `0x0017dfa0` (64 bytes) — thiscall member with two stdcall import invocations and an embedded-object operation. Remaining after two variant rounds: (1) reference copies `this` into esi *before* the first lea (`mov esi,ecx / push 1 / lea eax,[esi+0x3b8]`) while MSVC evaluates the address off ecx first in all tried forms including an explicit `char *s=(char*)this` local; (2) the booleanize tail — reference reloads the field into ecx and uses `test/sete` while MSVC compiles `v==0`, `!v`, and `(v==0)?1:0` all to the destructive `xor dword,1/sbb/neg` form when the value derives from memory. Untried: introducing an unrelated use of `v` so it survives in a register, or comparing against a nonzero-constant-then-zero two-step. Displacement geometry is solved (filler 29362 in `build/probe-batch44/`), so any shape fix verifies in one link.

## probe-batch46 partials (`build/probe-batch46/`)

- `0x0016a800` (62 bytes) — 96-bit left-shift-by-one across three dword fields: `p[1]=(p[1]<<1)|carry0` chains. Reference keeps explicit `and reg,0x80000000` masks before each `shr reg,31` even though masking is semantically redundant for a 31-bit logical shift — MSVC 4.2 eliminates the mask in the tried unsigned form `(a&0x80000000)>>31` and additionally reassigns registers (edi/esi vs ecx/esi) and reorders the field0 store after the lea. Untried: signed-container forms, bitfield extraction, or carrying the mask in a named temp used twice.
- `0x000ba600` (56 bytes) — alignment clamp: `lo=x&-0x40; hi=(x+0x3f)&-0x40; r = (x-lo<=hi-x) ? lo : hi` clamped to [0x40,0x400]. MSVC 4.2 reassociates the differences algebraically (dropping the edi save and the separate hi-x computation) where the reference materializes both differences in distinct registers. Untried: making `lo`/`hi` escape into the clamp expressions in ways that pin their liveness.
- `0x0015e150` re-confirmed: natural form compiles frameless; the reference's ebp frame with the pre-frame `mov eax,[esp+8]` parameter load remains unexplained. Frame-inducing constructs (escaping locals, alloca) would add bytes and are non-starters.

## Ring-slot dispatch 0x0000d5b0 (36 bytes)

Logic fully decoded and shape-exact except a pure eax/ecx register-coloring mirror: the reference keeps the ring counter value in ecx and the param in eax (`mov ecx,[glob] / mov eax,[esp+4] / shl ecx,7 / push eax / add ecx,base / inc dword[glob] / push ecx`), while every source form tried — named-local with separate increment and postfix-increment-expression — produces the mirror image (eax for the counter, ecx for the param). Everything else matches including the callee cleanup style (the intermediate callee is cdecl: caller emits `add esp,8` before the function's own `ret 8`), the `inc dword [mem]` form, and the push interleaving. Untried ideas: pin the param in eax through an unrelated use, or write the shift as a multiply. Filler geometry not yet solved (single forward axis, trivial).

## Signed-byte stride leaf 0x0000ab20 (44 bytes) — refined decode

Recomputed stride decomposition: `x` sign-extended byte at `0x89c6f0`; the lea chain computes `429*x` (x → 5x → 11x → 99x → 107x → x+4*107x=429x) then a separate `add eax,0x89d1c8`, pushed with argument 7 into the forward operation at `0x7a550` (cdecl, `add esp,8`). The reference emits the final base addition as a standalone add; candidates keep fusing or decomposing differently. Unprobed this round.

## Signed-byte stride leaf 0x0000ab20 (41 bytes) — canonicalization-blocked

Verified systematically: MSVC 4.2 decomposes the literal ×429 multiply into the shift-sub form (`lea eax,[eax+eax*8] / shl eax,4 / sub / lea eax,[eax+eax*2]`) under **every** optimization flag (/O1, /O2, /Ox, /Ot, /Os, /Ob0, /Og-), every type width (signed/unsigned), every source factorization (`x*99+x*8)*4+x` and stepwise named temporaries all canonicalize to the identical shift-sub output), and the array-indexing form `((Rec429*)base)[x]`. /O1 and /Os emit `imul` instead. The reference's pure-lea chain (5x → 11x → 99x → 107x → 429x keeping x live in ecx throughout) is therefore **not reachable** from any affine source expression in this compiler — it presumably reflects either a different compiler revision for that translation unit or a non-affine original computation. Blocked as canonicalization noise; the remaining bytes (movsx load, push order `push ptr / push 7` → `Tab(7, ptr)` right-to-left, cdecl cleanup) are all confirmed reproducible.

## Field-swap member 0x0017b3c0 (53 bytes)

Logic decoded: two conditional field-swaps through the uncached `sub` pointer — the reference reloads `[ecx]` for every access, swaps `f1c/f20` when `f20 && f4c==1`, and swaps `f50` into `sub2->f4c` when bit `0x800` of the dword at `+4` is set. Partially reproducible: writing accesses through `sub->` without a cached local reproduces most of the reload pattern, but three diffs resist: (1) ref loads the flag as a full dword and emits `test dh,8` while every source form (`&0x800`, temp variables, bitfield at bit 11) narrows to `test byte[mem+1],imm`; (2) temp register ordering in the second swap (f4c into esi before f50 into edx) is inverted; (3) ref does not reload `[ecx]` before the final `mov ecx,[eax]` but candidates do. Volatile-inhibited caching verified negative — it induces a frame and full restructure. Timeboxed.

## Scan-list hygiene note

`build/clean-leaf-scan-current.txt` is stale — it still lists already-byteexact entries (`0x18da0` was re-probed and re-solved before the duplicate was noticed). Candidates must be cross-checked against `tasks.json` byteexact coverage before investing probe effort.

## Scanner hygiene — fragment false positives

The byte-walk function-start detectors (padding-boundary heuristics in `build/fresh-candidates.json` and `build/ecx-family.json`) produce mostly mid-function fragments: tell-tales are epilogues popping registers never pushed in-window (`pop ebp` / `add esp,large`), registers used before any write, and jump targets landing outside the scanned extent. Verified examples: `0x86b70`, `0x98c08`, `0x98e80`, `0x155e4`, `0x160d0` (also contains a position-dependent `ff24 85` jump table), `0x98f50`, `0x54aa0` (jz targets past the first ret — the skip path continues in the real function). Future scans should validate that every popped register is pushed in-window and all short branches stay in-extent before investing decode effort.

## Thiscall-indirect family — unlocked

The PMF idiom validated in `OpF570` (`research/context-reset-operation.md`) applies to any site loading an object into ecx before an `ff15` memory-indirect call with no caller-side cleanup: `(obj->*pmf)(args)` reproduces the interleaved object load exactly. `build/ecx-family.json` lists 7 candidate sites of the `0x599c38` object family, but most are fragments — the real members need accurate function extents first. The same pattern likely applies to other ecx-objects beside `0x599c38`.

## Table-index dispatch 0x00183140 (36 bytes)

Logic decoded: load dword `0xd1f650`, index a dword table at `0xd1f44c` by its top 6 bits (`v >> 26`), invoke a thiscall-ish operation with `ecx = entry & 0xff` on the entry, return `entry >> 0x16` (arithmetic). Two blockers: (1) MSVC canonically fuses the index scaling into the shift — `(v & 0xfcffffff) >> 0x18` replacing `shr eax,0x1a` + `[eax*4+base]` addressing — the same fusion family as the `0x30f30` CSE blocker, since the reference keeps the unscaled shift and folds ×4 into the addressing mode instead; no source form tried inhibits it. (2) The trailing `sar eax,0x16` is mysteriously absent from the candidate — the return value compiles to unshifted `mov eax,esi` across both probe variants, cause unknown. Untried: unsigned entry type, or using the shift result in a second unscaled context.

## Harness note — reference slice bug

`run56.py`-style standalone runners must slice `ref[rva+rdelta:rva+rdelta+size]`; two batches wrote `+size+rdelta` producing 3000-byte "references" that always fail the shape check. Fixed in the runner template.

## Bracket chain with strlen 0x0015c910 (100 bytes, 5 refs)

Logic fully decoded: `len=strlen(p1)` (inlined intrinsic), prologue/epilogue bracket on p2, first middle op `0x163490` on p2, backward call into the already-byteexact `0x15b250` with args `(p1, 1, len, p2)`, result adjusted by `rb-=len`, chaining op `0x163530` on `(ra, p2)`, adc-carry booleanize tail `(unsigned)rb >= 1 ? -1 : 0`. Everything matches — prologue layout, strlen intrinsic sequence, `push 1` immediate interleaving, the backward call, even the trailing adc — except a pure ebp/edi register-coloring swap: reference keeps `len` in ebp and `ra` in edi (`lea ebp,[ecx-1]` / `mov edi,eax`); every tried form allocates the mirror (`lea edi,[ecx-1]` / `mov ebp,eax`). Verified negatives: int/unsigned len, subtraction before/after/inside the return, strlen reordering (worse — restructuring the whole layout). The v2 closest form is in `build/probe-batch47/p15c910.cpp` minus the inline subtraction; untried: making `ra` heavier (second use) or `len` lighter, or the `0x163490`-sibling `0x15be40` coloring comparison since that one matched naturally.

## Op15AFD0 coloring mirror (40 bytes)

Simplest bracket wrapper `(p1)` with 1-arg middle — reference holds parameter in esi and result in edi; all forms produce the mirror. Verified negatives: declaration-first, parameter reuse. Same coin-flip family as `0x15c910`.

## Wide-char classification loop 0x0009a630 (61 bytes)

Logic fully decoded: `while (*p)` wide-char scan, per-character branch on a no-argument global state operation, either branch classifying the zero-extended wchar through one-argument backward/forward operations, summing. Pure three-register allocation rotation: reference assigns p→esi, sum→edi, wchar-temp→ebx; every tried form rotates them differently (p→ebx, sum→esi, wchar→edi). Verified negatives: unsigned/unsigned-short wchar temp, direct unassigned form (worse — restructures the branch). Everything else matches: loop layout, `cmp word [esi],0` widths, the hoisted shared `push ebx` argument, branch polarity.

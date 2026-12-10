# Scan-loop series partial result (0x0000d5e0 family)

Status: **structure solved, register allocation unsolved** — do not commit until exact.

Five aligned, `.data`-table-referenced 52-byte scan loops at `0x0000d5e0`, `0x0000d640`, `0x0000d6a0`, `0x0000d700`, `0x0000d760` (table refs at `0x1d8e7c`+0x3c*n). Each scans `object->items` for the value stored at `0x008957a1+4*n`, writing the matching index into `object->field30` (pre-zeroed; stays zero when not found). Per-copy register allocations differ in the reference, so each copy needs individual tuning.

## Solved structure (verified against `0x0000d5e0`)

- For-loop with indexed access `object->items[index]` compared against the table value; MSVC hoists the invariant `object->items` and table-value loads into the loop preheader (which is why they appear *after* the entry test) and strength-reduces the indexing into a walk of `esi` by 4.
- `break` on match after storing `field30=index`; the entry test `cmp count,index; jle` is the for-loop's own precondition, not a separate `if`.
- Closest variant (`build/probe-scanloop`, variant g/h) reproduces 46/52 bytes including the exact loop body, preheader, and both epilogues.

## Unsolved: register coloring

Remaining diff: object/count land in `eax`/`ecx` but the reference wants them in `ecx`/`eax`, and the reference entry test is `cmp eax,edx` (unfolded against the zeroed index register) where the probe emits `test ecx,ecx`. 16 declaration-order/structure variants tried (`build/probe-scanloop/probe.cpp` history); none hit the exact coloring. Variant `i` (items pointer materialized inside the loop body) does land object in `ecx` but rotates the other registers. The coloring may depend on module context the harness cannot reproduce, or on a source form not yet tried (e.g. `unsigned` index types, `while` forms with the test hoisted differently, or a shared helper macro). Recommended next steps: try unsigned/signed type variations for `index`/`count`, then try compiling the probe function non-first in a multi-function module.

## Related negative observations

- `0x0000fa50` (queue leaf): contains dead-looking register loads (`mov al` clobbered before use, `mov edx` never consumed) — possibly a multi-value register return or shared-tail artifact; semantics uncertain, skipped.
- `0x00020010` is a data blob misinterpreted as code by the census, not a function; exclude.
- `0x00060080` disassembles as a mid-function fragment (entry into a larger function's body); the census reference is probably a jump-table or non-entry pointer.

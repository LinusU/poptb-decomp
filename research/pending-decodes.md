# Pending decodes (ready to probe)

## `0x54ad0` — object init with imports (75 bytes, 3 refs, 1 solved call target)

```
push esi / push edi / push 0x28 / xor esi,esi / push 0x40
call [0xd0c708]          — two-arg import fn(0x40, 0x28) — result in eax is a struct pointer
mov [eax+0x18],esi / mov edi,eax / mov [eax+0x14],esi / mov [edi+0x20],esi
call 0x12a6e0            — SOLVED getter (forward axis) — eax = global value
push edi / mov [edi+0x10],eax
mov eax,[0x59ce0c]       — global load
mov [edi+0x24],esi
mov dword [edi+4],0x454aa0  — CODE pointer store — same image_data immediate arithmetic as data (spans whole image)
mov [edi+0x1c],esi / mov [edi],esi
call [0xd0c8d4]          — zero-arg import
push edi / call [0xd0c704]  — one-arg import
mov eax,1 / pop edi / pop esi / ret
```
Shape notes: esi is the zeroing register interleaved into stores; the `push edi` for the one-arg import sits before the getter-result store sequence end — check ordering empirically. Single forward axis (0x12a6e0) plus link-time immediates. Use the established ff15 memory-indirect idiom from the import-family reconstructions (see `import_resolve` / `object_invoke` sources).

## Runner templates
- `build/probe-batch47/run70.py` — three-forward-axis triangular (probe, fN, stN, fM, stM, fF, stF layout; fillers BEFORE each stub; residual chaining near-to-far).
- Forward fillers must sit between probe and stub — never after the stub (silent no-op otherwise).
- struct-member packed declarations reproduce lea/store interleaving that pointer arithmetic cannot (see object-init-chain.md).

## `0x54ad0` probe result — NEAR-EXACT, pure esi/edi coloring swap

Probe `build/probe-batch47/p54ad0.cpp` compiles byte-perfect except the register coloring: reference has the object in **edi** and zeroing in **esi** (`33f6`/`8bf8`, modrm rm=111 forms `8947xx`/`8977xx`); candidate has them swapped (`33ff`/`8bf0`, `8946xx`/`897exx`). Everything else — instruction selection, store order, push interleaving, import slots, return — matches exactly. The named-zero variant (`v54z.cpp`) produces identical output (negative). Untried ideas for next session: remove `volatile` from the fp typedefs; reorder the two trailing import calls; write the object as a function parameter rather than a call result; introduce a second long-lived local before the object to pressure esi first. Once coloring flips, single forward axis to solved getter `0x12a6e0` plus link-time immediates — run70.py template adapted to one axis converges in ~2 iterations.

Candidate bytes: `56576a2833ff6a40ff15.. 897818 8bf0 897814 897e20 e8.. 56 894610 a1.. 894624 c74604.. 897e1c 893e ff15.. 56 ff15.. b8010000005f5ec3`
Reference bytes: `56576a2833f66a40ff15.. 897018 8bf8 897014 897720 e8.. 57 894710 a1.. 894724 c74704.. 89771c 8937 ff15.. 57 ff15.. b8010000005f5ec3`


## EH destructor-shape partial — 0x1563b0 / 0x155200 family

The EH destructor shape (vtable store hoisted into the SEH prologue, one member
operation, forward finally tail-jump) is nearly cracked. Probe
`build/probe-batch47/p1563b0.cpp` reproduces the entire frame byte-perfectly
EXCEPT the vtable store position: the reference places `mov dword [ecx],imm`
at pos 16 inside the prologue (before push eax), while the candidate emits it
after the this-save at pos 43. The store is independent and schedulable; the
hoisting likely marks it as the compiler-generated vtable reset of a genuinely
polymorphic class rather than user code — but a real vtable immediate can never
match the original's absolute address. Untried ideas: virtual-destructor class
with the reset relying on harness vtable placement; reordering with additional
independent memory operations creating scheduler pressure; two-phase store
where the first is dead. Reference shape: `68xx` push handler, `c701 imm`
vtable, `50` push eax, fs write, sub esp, state0, save this, ecx-call solved
0x1565b0, state-end, forward finally +0x17, epilogue. Twins: 0x1563b0 (73b,
target 0x1565b0 SOLVED, vtable 0x592d78) and 0x155200 (73b, target 0x155410
SOLVED ForwardIfPresent, vtable 0x592ce0).

## EH pipeline queue (all decode similarly to solved family members)

- 0xfd260 (115b, 12 refs, 1 ctorfam + 2 solved) — high value
- 0xb2150 (116b, 4 refs, 2 solved)
- 0x12dec0 (119b, 2 ctorfam + 2 solved)
- 0x1563b0/0x155200 — destructor shape above
- 0x155200's finally tail-jumps to 0x1484bf-ish base destructor
- Scan source: contained-scan entries starting with 64a100000000

## Runner templates now in build/probe-batch47

- run76/run77/run711 — EH 3-constraint (2 backward or forward + handler absolute)
- run78/run79/run710/run713 — EH single-axis + handler absolute
- run712 — EH two forward axes at different distances + handler absolute
- Key rules: /GX needed for EH frames; harness needs a global object of the
  probed class or /OPT:REF discards the ctor; trivial embedded dtors when no
  state-bump byte appears after the embedded ctor call; direction is always
  probe-relative.


## 0x9a630 word-table loop — near-exact partial (52 refs — high value)

Fully decoded: while-loop over a zero-terminated word table, per-entry no-arg
query through solved 0x93210, then conditional dispatch (nonzero→solved 0x527d0,
zero→solved 0x127b10) passing the zero-extended word, accumulating the result.
Best probe `build/probe-batch47/p9a630v1.cpp` (int w, not unsigned short — reproduces
the pre-zeroed partial-write `mov bx,[esi]` pattern, unsigned short emits a
spurious movzx — verified negative). Remaining diff is pure register coloring:
reference esi=param/edi=acc/ebx=word with the param load interleaved between the
esi and edi pushes; candidate rotates. Same coin-flip class as 0x54ad0/0x15c910.
Key structural facts now proven: the initial zero test uses the zeroed accumulator
register (`cmp [esi],di`); the shared push serves both branch arms; loop-end
re-tests memory with immediate (`cmp word [esi],0`).


## EH destructor-shape — hoisting mechanism cracked, immediate blocked

**The hoisted prologue vtable store IS the compiler-generated reset of a genuinely
polymorphic class** — probe `build/probe-batch47/p1563v.cpp` (`virtual ~Obj156v()`
with a member-with-dtor, body just `Op();`) reproduces the reference shape
byte-perfectly: the automatic vtable reset `mov dword [ecx],imm` hoists into the
prologue before push eax exactly as in the original. The remaining blocker is the
immediate VALUE: the reset stores the real vtable address, which must land at the
original absolute (e.g. 0x592d78) — but the image_data spanning array physically
occupies that range in the candidate (.data), so the linker can never place the
real vtable there. Untried ideas: shrink/hole the spanning array layout so .rdata
can reach those addresses; a class hierarchy where the reset stores a base vtable
that could be positioned; or accept this family needs a different decomposition.
The virtual-shape discovery at least explains WHY manual int stores never hoist —
user statements schedule after the frame setup while the automatic reset is part
of construction ordering. Everything else about the shape (EH frame, member call,
finally, epilogue) is byte-exact.

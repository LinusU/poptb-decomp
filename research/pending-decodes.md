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

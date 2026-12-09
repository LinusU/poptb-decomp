# Thirty-two-byte bump allocator probe (`0x000286e0`)

Status: **blocked negative result**, not counted as byte-exact.

The 23-byte leaf reads the counter at `0x59c288`, returns `0x679348 + old_counter*32`, and stores `old_counter+1` back to the counter. The reference keeps the old counter in `ecx` while incrementing the accumulator-memory value in `eax`:

```text
mov eax,[0x59c288]
mov ecx,eax
inc eax
shl ecx,5
mov [0x59c288],eax
lea eax,[ecx+0x679348]
ret
```

Ordinary C formulations are algebraized to shift the old value in `eax` and use a memory `inc`. Treating the counter as volatile preserves separate load/increment/store behavior, and a two-copy formulation reproduces the operation structure exactly, but with `eax` and `ecx` reversed and with final `add` rather than the register-moving `lea`. Fastcall dummy-argument probes rotate the counter into `edx` or `esi`; bitwise identity expressions either optimize away before allocation or leave extra instructions. Translation-unit predecessor probes did not produce the needed permutation. Nonmatching source was not committed.

Update: this blocker is superseded by the byte-exact reconstruction documented in [`bump32-allocator.md`](bump32-allocator.md). The missing ingredients were volatile counter access plus forming the result as a pointer into the symbolic spanning data layout so MSVC emitted the reference's final `lea`.

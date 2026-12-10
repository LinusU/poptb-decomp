# 0x000c4exx dispatch family — negative result

Status: **blocked, do not commit partial matches.**

The stride-64 series at `0x000c4e20`/`0x000c4e60`/`0x000c4ea0`/`0x000c4ee0` holds two
independent 16-aligned functions per slot, every one referenced from adjacent `.data`
handler-table slots (`0x1d6dac`–`0x1d7030`):

1. **Dispatch pieces** at `+0x00` (20 bytes): load object from `[esp+4]`, test a dword
   field (`+0x30` or `+0x28`), then two tail `jmp rel32` branches selected by `je` —
   one per field state. **Blocked:** MSVC 4.2 does not emit tail `jmp` for calls that
   forward stack arguments in any tested form (cdecl/stdcall/thiscall/fastcall
   wrappers, return-position calls, early-return form, `/Ox`, `/O2it`, `/O2b2`,
   `/O1`). Argument-free or register-only (`__fastcall`) tail calls *do* compile to
   `jmp` — the entire earlier tail-call batch depends on this — but stack-argument
   forwarding never tail-optimizes in the harness. The original modules may have been
   compiled with different flags or tools; needs more evidence before further
   investment. Probe artifacts in `build/probe-tailtest/`.

2. **Flag-initialization pieces** at `+0x20` (21 bytes): `call` a query operation,
   test the result, reload the object from `[esp+4]`, and conditionally store `1`
   into the field. **Blocked by one scheduling artifact:** the harness reproduces
   every byte except the position of the `mov eax,[esp+4]` reload — the reference
   places it *before* the `je` (covering only the store), the harness consistently
   places it after the branch across 8 source variants (result temporaries, `goto`,
   inverted conditions, `&&` expression forms). The call displacements themselves
   converged exactly (backward calls into the `0x00099xxx` region). Probe artifacts
   in `build/probe-flaginit/`. Plausible next steps: vary the callee signature (the
   query may take the object or return through a different convention), or test
   whether surrounding-module code density affects the scheduler — both are
   expensive; revisit only with fresh evidence.

Bytes at stake: 4×20 + 4×21 = 164. The pieces should be reconstructed together with
their sibling accessors in the `0x000c4xxx` object family when unblocked.

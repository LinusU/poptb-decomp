# ConfigureModeFlags (0x0001c9b0)

Status: **raw byte-exact**, 90/90 bytes at `[0x0001c9b0,0x0001ca0a)`.

Entry evidence: 16-aligned entry preceded by `int3` padding; **2 direct callers** at `0x0003eec5` and `0x000d5f10`; followed by `int3` padding after the final `ret`.

Behavior: clears mode bits `0x2000000` and `0x4000000` in the dword flag word at `0x0089c661` (unaligned). If the byte parameter is nonzero it sets bit `0x2000000` and invokes the downstream operation at `0x000af1c0` with argument 1. Otherwise it sets bit `0x4000000`, conditionally invokes the two-argument operation at `0x00050610` with `(1, 0)` when flag bit `0x8` is set, and then invokes the same downstream operation with argument 1.

Key reconstruction facts:

- The parameter is `char`: the reference compares `byte ptr [esp+4]`; an `int` parameter produces a dword compare instead.
- Both branches end in identical `push 1; call` sequences which MSVC 4.2 does not merge; the early-`return` structure reproduces this exactly.
- Plain (non-volatile) dword accesses reproduce the exact `and`/`or` memory operations; MSVC does not merge the two adjacent AND operations.
- Harness-only filler arrays reproduce the three forward call displacements (`build/probe-modeflags/iterate.py` converged in two iterations); filler and stubs are layout scaffolding, not part of the reconstruction.

No assembly is used. See [the range manifest](mode-flags-configure-ranges.json) and [the strict report](mode-flags-configure-byteexact-report.json). Historical naming and ownership remain unverified.

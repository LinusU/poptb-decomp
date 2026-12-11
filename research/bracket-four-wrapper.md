# Bracket four-argument wrapper (1 function, 55 bytes)

Status: **raw byte-exact** for the full range, direct caller evidence.

- `Op15B210` at `0x0015b210` (55 bytes) — third member of the bracket-wrapper family after `Op15AD60`/`Op15AEF0`: prologue on the fourth parameter, four-argument middle operation on all parameters in order, epilogue, middle result held in edi. The pre-cleanup argument load pattern confirmed again — loads at `esp+0x18`/`0x14`/`0x10` before `add esp,4` are consecutive parameters. Three forward axes including the near `+0x1c` middle target; the triangular residual updates (`fA` corrects by `errs[0]-errs[1]`, `fC` by `errs[2]-errs[0]`) converged in two iterations. Also recorded: `0x15d8a0`/`0x15d230` strlen-pattern sites are hand-written CRT assembly (ebp frames, `std`/`cld`, `repe cmpsb`, `jecxz`) and are not reconstructable from C++ — excluded from candidates.

Reconstruction notes: ordinary C++ in [`bracket_four_wrapper.cpp`](../src/reconstructed/bracket_four_wrapper.cpp); no assembly. See [the range manifest](bracket-four-wrapper-ranges.json) and [the strict report](bracket-four-wrapper-byteexact-report.json). Historical naming and ownership remain unverified.

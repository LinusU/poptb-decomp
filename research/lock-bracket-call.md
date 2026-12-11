# Lock bracket call (1 function, 47 bytes)

Status: **raw byte-exact** for the full range, direct caller evidence.

- `Op1850D0` at `0x001850d0` (47 bytes, 3 refs) — lock bracket on slot `0xc` through the backward lock/unlock pair (`0x15e010`/`0x15e080`, shared with `Op1676E0`), invoking the near forward operation with `(0, a, b)` and returning its result held in esi. The pre-cleanup argument load pattern confirmed once more: loads at `esp+0x10`/`esp+0xc` before `add esp,4` are consecutive parameters. Mixed-direction triangular iteration (two backward, one forward-near) converged in two iterations. Also recorded: `0x16cb20` is hand-written CRT-style code (ebp frame, `pop edx` cleanup trick) — not reconstructable from compiled C++, excluded.

Reconstruction notes: ordinary C++ in [`lock_bracket_call.cpp`](../src/reconstructed/lock_bracket_call.cpp); no assembly. See [the range manifest](lock-bracket-call-ranges.json) and [the strict report](lock-bracket-call-byteexact-report.json). Historical naming and ownership remain unverified.

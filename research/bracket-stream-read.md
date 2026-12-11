# Bracket stream read (1 function, 60 bytes)

Status: **raw byte-exact** for the full range, direct caller evidence.

- `Op15D4E0` at `0x0015d4e0` (60 bytes) — bracketed stream byte read: prologue, decrement of the count field at `+4`; when the count remains nonnegative the fast path reads a byte through the cursor pointer at `+0`, zero-extended, advancing the cursor; otherwise the slow path invokes the refill operation. Epilogue, result in ebx. Key layout fact: the fast path must be written as the positive `if (--o->f4 >= 0)` branch — the inverted negative-first form emits the opposite `jns` layout (verified negative). Three all-forward axes converged in two iterations.

Reconstruction notes: ordinary C++ in [`bracket_stream_read.cpp`](../src/reconstructed/bracket_stream_read.cpp); no assembly. See [the range manifest](bracket-stream-read-ranges.json) and [the strict report](bracket-stream-read-byteexact-report.json). Historical naming and ownership remain unverified.

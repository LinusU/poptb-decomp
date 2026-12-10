# BitInvoker::Invoke at 0x001774b0

Status: **raw byte-exact**, 47/47 bytes. 16-aligned, `int3`-delimited entry in the `56578bf1` thiscall family.

Recovered behavior: two independent bit-test invocations on the argument object. When bit `0x80` of the byte at `+0x18` is set, a `thiscall` method of the argument object receives this object's field `+0x2c`; when bit `0x8` is set, a second method receives field `+0x30`. Both backward calls land in the `0x0016ce40`/`0x0016ce50` region — the two targets are exactly 16 bytes apart in the reference, independently corroborated by the converged harness filler.

Harness note: two-dimensional filler iteration needed care — the filler between the stubs controls the displacement *difference* (slope exactly −1 per byte), the filler before the wrapper controls both absolutely. Shrinking the stub bodies to empty functions gave the difference-filler room in both directions; the correct correction sign is `filla += (diff − wanted_diff)`. The earlier oscillation came from a wrong coupling assumption, documented here to avoid repeating it.

Reconstruction notes: ordinary C++ in [`bit_invoker.cpp`](../src/reconstructed/bit_invoker.cpp); no assembly. See [the range manifest](bit-invoker-ranges.json) and [the strict report](bit-invoker-byteexact-report.json). Historical naming and ownership remain unverified.

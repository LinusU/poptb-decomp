# ModeTailDispatch — two copies at 0x0002cf00 and 0x0002cf90

Status: **raw byte-exact**, 78/78 bytes across two identical-shape copies. Both 16-aligned, `int3`-delimited entries referenced through `.data` pointers (census queue).

Recovered behavior: when the dword at `0x00a6905c` is nonzero, the function tail-delegates to the first target (`0x000fea00`) and returns. Otherwise, when bit 1 of the byte at `0x005fc9f5` is set, it clears bit `0x100` of the flags dword at `0x005fc9f4` and tail-delegates to the second target (`0x000fe260`). Both copies share the same two targets — they are the same source compiled into two modules, differing only in jump displacements.

Key toolchain facts:

- MSVC 4.2 `/O2` **does** tail-optimize argument-free calls in final position — including inside an `if` body followed by `return` — emitting `jmp rel32`. This complements the earlier negative result: the block applies only to calls forwarding stack arguments.
- The reference's second target lies *before* the first (`0xfe260` < `0xfea00`), so the harness stub order must be swapped accordingly; the displacement *difference* is then controlled by the inter-stub filler and the absolute by the pre-stub filler, both with slope exactly +1.

Reconstruction notes: ordinary C++ in [`mode_tail_dispatch.cpp`](../src/reconstructed/mode_tail_dispatch.cpp); no assembly. See the range manifests ([0x2cf00](mode-tail-dispatch-ranges.json), [0x2cf90](mode-tail-dispatch-2cf90-ranges.json)) and strict reports. Historical naming and ownership remain unverified.

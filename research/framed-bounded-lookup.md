# Framed bounded lookup

Status: **raw byte-exact**, 54/54 bytes. The names are descriptive; no historical ownership is claimed.

`LookupBoundedObject` at `0x0015e0a0` accepts an unsigned pointer-like value. When it is inclusively between `0x5e2440` and `0x5e26a0`, the function subtracts the lower bound, arithmetic-shifts the difference right by five, adds `0x1c`, and invokes the bounded lookup helper at `0x0015e010`. Otherwise it adds `0x20` and calls external indirect slot `0xd0c6f0`. A direct-call scan found nine callers, beginning at RVA `0x0015acce`.

The reconstruction is [`framed_bounded_lookup.c`](../src/reconstructed/framed_bounded_lookup.c), ordinary C with no assembly. It was compiled `/O2 /MT /Oy-`; like the adjacent framed indexed invocation, disabling frame-pointer omission reproduces the reference `ebp` frame exactly. Harness-only padding places the helper exactly `0x90` bytes before the caller, matching the reference call displacement. The padding and empty helper stub are layout scaffolding, not reconstructed logic. Controlled data placement gives the indirect slot its reference absolute address and is harness evidence only.

The strict unmasked comparison in [the report](framed-bounded-lookup-byteexact-report.json) has zero unmatched bytes, with the mapping in [the range manifest](framed-bounded-lookup-ranges.json). Historical names, table ownership, helper semantics, translation-unit membership, and final link order remain unverified.

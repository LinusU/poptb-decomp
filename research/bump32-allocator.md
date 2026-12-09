# Thirty-two-byte bump allocator

Status: **raw byte-exact**, 23/23 bytes. The name is descriptive; no historical subsystem or buffer ownership is claimed.

`0x000286e0` reads the dword counter at `0x59c288`, increments and stores it, and returns `0x679348 + old_counter*32`. A direct call at `0x0005610f` supports the entry.

The reconstruction is [`bump32_allocator.c`](../src/reconstructed/bump32_allocator.c), ordinary C with no assembly. Two details reproduce the previously blocking MSVC 4.2 register allocation:

- the counter is accessed through a volatile pointer, preserving the separate load, increment, and store;
- the result is formed as a pointer into the `dta_58f150` spanning layout model, causing MSVC to emit the reference's final `lea eax,[ecx+0x679348]` rather than an `add` to the already-shifted register.

As with the other direct-global reconstructions, the spanning byte array is an implementation-layout model, not a claim that the original source used one array. The strict unmasked comparison in [the report](bump32-allocator-byteexact-report.json) matches all 23 reference bytes with zero unmatched candidate bytes. Historical names, buffer meanings, translation-unit membership, and final link order remain unverified.

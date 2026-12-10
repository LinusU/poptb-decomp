# Ring slot flag reset

Status: **raw byte-exact**, 18/18 bytes at `0x0009a5d0`. The name is descriptive; no historical ownership is claimed.

`ResetRingFlag` zero-extends a byte handle, multiplies it by twelve with `x*3` followed by scale-four indexing, and clears the corresponding byte in the slot array at `0x89290d`. A direct-call scan found 33 callers, beginning at RVA `0x0000b84d`.

The reconstruction is [`ring_slot_flag_reset.cpp`](../src/reconstructed/ring_slot_flag_reset.cpp), ordinary C++ with no assembly. The strict unmasked comparison in [the report](ring-slot-flag-reset-byteexact-report.json) has zero unmatched bytes, with the mapping in [the range manifest](ring-slot-flag-reset-ranges.json). Harness-controlled data placement places the slot array at its original address. Historical naming, array ownership, and final link order remain unverified.

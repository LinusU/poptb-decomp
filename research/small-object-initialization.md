# Small object initialization

Status: **raw byte-exact**, 19/19 bytes at `0x001628a0`. The name is descriptive; no historical ownership is claimed.

`InitializeSmallObject` stores constant pointer-like value `0x5e3830` at object field `+0x50` and stores one at field `+0x14`. A direct-call scan found two callers, beginning at RVA `0x0016287e`.

The reconstruction is [`small_object_initialization.cpp`](../src/reconstructed/small_object_initialization.cpp), ordinary C++ with no assembly. The strict unmasked comparison in [the report](small-object-initialization-byteexact-report.json) has zero unmatched bytes, with the mapping in [the range manifest](small-object-initialization-ranges.json). Historical naming, object ownership, and final link order remain unverified.

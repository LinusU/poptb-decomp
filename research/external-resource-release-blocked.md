# External resource release probe (`0x00175340`)

Status: **blocked**; no nonmatching reconstruction was committed.

The 76-byte entry is embedded at `.rdata` RVA `0x00194270`. Its semantics are clear: release field `+0x08` through external slot `0xd0c734` if nonzero, then release fields `+0x10` and `+0x0c` through the shared external close slot `0xd0c7a4` if nonzero, clearing each field after a call.

The ignored probes `build/next-small/gextres.c` through `gextres3.c` reproduce the operation stream and object layout. The remaining mismatch is the placement of the shared close-pointer load. The reference tests field `+0x10` first, loads the close pointer into `edi` after pushing a nonzero handle inside the taken branch, and has a separate close-pointer load in the not-taken path. MSVC 4.2 instead hoists a single load before the field test for every ordinary shared-function-pointer formulation tested, including distinct branch assignments. This is a scheduling/codegen blocker rather than missing semantics.

No assembly or foreign machine code was used. The entry remains unresolved pending original translation-unit context or a formulation that reproduces the reference load placement.

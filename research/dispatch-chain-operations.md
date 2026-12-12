# Dispatch chain operations

The previous report recorded an 11/43-byte match despite the exact label. The corrected [source](../src/reconstructed/dispatch_chain_operations.cpp) matches [43/43 bytes](dispatch-chain-operations-byteexact-report.json) over [this interval](dispatch-chain-operations-ranges.json) in the integrated build.

A call at RVA `0x00010e66` reaches `0x0001fb80`. After the first call, bit zero at VA `0x005fc9f5` controls the call to RVA `0x0007e660`. A set bit branches directly to the call at RVA `0x0001fb9c`. When the first test is clear, the code checks the flag again after the call. Both paths reach the final call at RVA `0x0001fba1` and tail jump at `0x0001fba6`. The previous nested condition skipped those operations and tested the whole byte.

The earlier separate probe at RVA `0x0000b130` stalled on call spacing. The [guarded pair release](guarded-pair-release.md) now covers it. Both calls at RVAs `0x0000b143` and `0x0000b164` target `0x000ef180`.

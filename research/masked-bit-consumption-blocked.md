# Masked bit consumption probe (`0x00178790`)

Status: **blocked**; no nonmatching reconstruction was committed.

The 69-byte entry is embedded at `.rdata` RVA `0x00194a0c`. Its semantics are clear: extract `count` low bits from the bit-buffer dword at state `+0x04` through the mask table at `0x005eb5c0`, shift the buffer right, subtract the count from the available-bit count at `+0x08`, and when fewer than eight bits remain append one byte from the cursor at state `+0x00`.

The ignored probe `build/next-small/gbitconsume.c` reproduces the operation stream, branch structure, table addressing, byte refill, and final stores in ordinary C++. MSVC 4.2 nevertheless allocates the values differently:

- the reference keeps the state pointer in `edx`, the count in `ebx`, the bit buffer in `edi`, and the available count/shift count in `ecx`;
- the probe keeps the count in `ecx`, the state pointer in `esi`, and the available count in `edx`;
- this also changes the order of the buffer store, available-bit load, subtraction, and comparison.

Introducing a separate shift-count temporary was optimized away without changing allocation. The mismatch is therefore register allocation/scheduling rather than missing semantics. No assembly or foreign machine code was used. The entry remains unresolved pending original translation-unit context or a formulation that reproduces the reference allocation.

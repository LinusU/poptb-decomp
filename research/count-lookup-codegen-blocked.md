# Count and lookup codegen blockers

## `0x000b12b0` triple record lookup

The operation scans stride-12 triple records at `0x98ea30`, bounded by the signed count at `0x5cdc50`, returning the zero-based index on a triple match and minus one otherwise. A readable `__stdcall` loop reproduces the argument order, record comparisons, stride, failure tail, and `ret 0xc`. MSVC 4.2 reloads the count from memory at the entry test and loop latch, while the reference loads it once into `ebx` and compares `ebx` with the index. Copying the count into additional locals did not force the preserved allocation.

## `0x000f2720` mode-node count

The operation counts linked nodes at `0x890324` whose mode byte is nine, whose byte `+0x2f` matches key byte `+0xc22`, and whose word `+0x92` is zero. The natural loop reproduces the entire loop body, latch, constants, register allocation, and epilogue. The only remaining difference is the initial null test: the candidate uses `test esi,esi`, while the reference uses the equivalent `cmp esi,eax` because `eax` already holds the zeroed result count. Explicit zero-count comparisons are canonicalized back to `test`.

No assembly or byte patching was used.

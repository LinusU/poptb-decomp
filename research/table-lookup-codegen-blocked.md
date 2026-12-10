# Table lookup and initialization codegen blockers

Three small table operations were investigated without committing nonmatching source.

## `0x00012930` stride-52 key lookup

The operation scans a table whose base pointer is stored at `0x5f13bc`. The first key is at base `+0x28`, records advance by `0x34`, and the signed count is at `0x5f13b8`. A readable loop formulation reproduces the entry order, key/table register allocation, stride, index return, and failure tail. The remaining difference is the loop-latch comparison: MSVC 4.2 emits the equivalent `cmp index,count`/`jl` form, while the reference uses `cmp count,index`/`jg`. Explicit loop, break, continue, and goto formulations converged to the same inverse form.

## `0x0004c620` constant-table key lookup

The operation scans the constant table at `0x684222` in six-byte steps, starting at index one, while the signed count at `0x684508` is greater than or equal to the index. A `unsigned short` return type reproduces the reference's `xor ax,ax` failure form, and a break formulation reproduces the table/key register allocation. The remaining difference is again the equivalent inverse loop-latch comparison: candidate `cmp index,count`/`jle`, reference `cmp count,index`/`jge`. Volatile and subtraction formulations either did not change the canonicalization or introduced extra instructions.

## `0x000c3200` strided word initialization

The operation sets dword `0x5d4678` to one, scans words from `0x5a80d2` in `0x3e` byte steps up to `0x5a85e8`, and writes bit three of dword `0x89c661` as a zero/one word before each nonzero entry. The loop and memory schedule are reproduced. The remaining difference is bit extraction order: the reference masks with eight before shifting right by three, while MSVC 4.2 algebraically rewrites every tested mask/shift/division formulation into shift-first followed by a narrow one-bit mask.

No assembly or byte patching was used.

## Update: `0x0004c620` resolved

The constant-table key lookup is now byte-exact in `src/reconstructed/global_arithmetic_operations.cpp` (see research/global-arithmetic-operations.md). The blocker lifted when three details combined: the table keys are full dwords (not words), the stride-6 entry requires `#pragma pack(1)` (default alignment rounds it to 8), and the 1-based `count>=i` loop condition reproduces the mem-left `cmp [count],eax`/`jge` latch that the inverse formulations canonicalized away. The same latch form may apply to the still-open `0x00012930`/`0x00012f00` twins, whose remaining difference is the identical compare-operand flip.

## Update: twins narrowed to the strict-inequality latch canonicalization

After the `0x0004c620` resolution, the `count>i` + cached-count-local formulation was retried on `0x00012930`/`0x00012f00`. `0x00012f00` now matches everywhere except the loop latch: candidate `cmp index,[count]`/`jl`, reference `cmp [count],index`/`jg`. Notably `0x0004c620`'s non-strict `count>=i` latch reproduces the mem-left form naturally, while every strict-inequality variant tested canonicalizes to the inverse — evidence that MSVC 4.2 treats strict and non-strict latch comparisons differently during loop inversion. The int-returning twin additionally has the base/key register swap (ecx/edx) unresolved. Probe artifacts in build/probe-batch23/pvsc3.obj.

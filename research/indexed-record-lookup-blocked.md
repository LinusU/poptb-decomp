# Indexed record lookup blockers

Two adjacent indexed-record operations were investigated without committing nonmatching source.

## `0x00174c10` linked-payload minimum lookup

The operation scans a linked list owned at object field `+0x1c`. Each link holds a payload pointer at `+0x00` and the next link at `+0x04`. Payloads are eligible when payload field `+0x04` equals one; the operation returns the eligible payload with the smallest unsigned field `+0x10`, or zero.

Readable C++ reproduces the algorithm, but ordinary pointer variables are allocated entirely in registers. The reference keeps the cursor in a one-dword stack home while using registers within each iteration. A forced pointer-to-local formulation reproduced much of that memory traffic, but still differed in prologue scheduling and payload register allocation. The task is blocked on MSVC 4.2 local-register allocation control.

## `0x00174a90` indexed triple initialization

The operation reads unsigned first/last indexes at input fields `+0x14/+0x18` and zeroes the second and third dwords of each 12-byte triple in the owner's table at object field `+0x14`. Readable C++ reproduces the unsigned bounds test, downward count, stride-12 address calculation, dual stores, loop latch, and member-function ABI. The reference additionally spills the initial end value to a one-dword stack home and rotates count/zero/offset through `esi/edx/edi`. Tested indexed, pointer, explicit-zero, array-local, and volatile-local formulations either removed the spill or introduced different memory traffic. The task is blocked on the same register-allocation/spill-control issue.

No assembly or byte patching was used.

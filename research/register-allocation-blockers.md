# Register-allocation and algebraic-codegen blockers

Three small operations were investigated without committing nonmatching source.

## `0x00048cd0` indexed object bit release

The operation reads a selector from object field `+0x7a`, ignores minus one, derives a byte offset with masks `0xfe` and `0xfe00`, clears bit fifteen in the dword table at `0x8a03e4`, and then stores minus one back to the selector field. The source-level mask/shift formulation is clear, but MSVC 4.2's global optimizer algebraically folds the canceling shifts and scaling into a shorter scaled-index form. Narrower intermediate types preserve more shift operations but introduce word-sized instructions or zero-extension not present in the reference. Disabling global optimization preserves the operations but creates an unoptimized frame and stack temporaries.

## `0x00109600` linked ordinal assignment

The operation counts the linked list at `0x5d6c00`, stores the count at `0xa6910c`, then walks the list again while storing descending ordinals at node field `+0x4c`. Readable loop formulations reproduce the traversal and memory operations, but MSVC chooses the ordinal in `eax` or `ecx` rather than the reference's `edx`; they also eliminate the reference's dead-looking `mov ecx,edx` before the decrement. Step temporaries, post-decrement forms, and copied-current forms did not reproduce that allocation.

## `0x000f76e0` strided record predicate

The operation scans ten stride-`0x52` records beginning at table `+0x74`. It returns zero when bit zero is set, the byte at `+0x11` is `0x12`, and the zero-extended word at key object `+0x24` equals the dword at record `-0xc`; otherwise it returns one. The natural loop reproduces the complete instruction sequence and control flow, but in isolation rotates the table/index/key registers. Some artificial translation-unit contexts reproduce the reference allocation exactly, confirming that this is MSVC 4.2 register-allocation tie-breaking rather than a semantic mismatch. No artificial filler was committed.

No assembly or byte patching was used.

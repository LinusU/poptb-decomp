# Special node count probe

Status: investigative near miss; no reconstruction source or byte-exact claim.

The independently padded 115-byte functions at `0x000f25f0` and `0x000f6730` are byte-for-byte identical. Each is a cdecl count over the linked list at object dword `+0x881`. A node participates when byte `+0x2c` is `0x0a` or `0x21`. The primary record index is zero-extended word `+0x9b`; when zero, byte `+0xa6` selects a fallback zero-extended word in the unaligned word array at `+0x8b`. A nonzero index addresses ten-byte records at `0x938830`. The count increments when bit zero of record byte `+1` is clear and record byte `+0` is `6`.

A readable MSVC 4.2 `/O2 /MT` probe becomes structurally identical when the object scan is written as a natural `for(count=0,node=head;node!=0;node=next)` loop and the record bytes are addressed through absolute pointers. That formulation reproduces the reference's initial `cmp esi,eax`, record allocation in `ebx`, fallback allocation in `edi`, scaling sequence, branches, and exact 115-byte size. The remaining natural-form mismatch is one instruction at the primary-index test: MSVC emits `test ecx,ecx`, while the reference uses the equivalent `cmp ecx,ebx` because `ebx` is the just-zeroed record pointer.

Experiments with one-shot `for` conditions showed that MSVC uses `cmp` for loop-header zero tests, but those forms perturbed the register allocation or introduced extra control flow. No exact formulation has been found. This negative result is recorded so future work can focus on the primary-index condition without repeating the outer-loop investigation.

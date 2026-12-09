# Linked byte-chain extraction blocker

Status: **blocked negative result**; no nonmatching reconstruction was integrated.

`0x0015abf0` is a 58-byte cdecl operation with one direct call at `0x0015aa34`. Its semantics are clear:

1. scale the first argument by eight and add the global record-base pointer at `0xd077ac`;
2. read a chain length from the first record dword;
3. advance the output pointer by that length;
4. walk backward through the output while following word links at record `+0x04`;
5. store each record byte `+0x06`; and
6. return the original chain length in `eax`.

Readable C reproduces this dataflow and loop structure, including the original-count return in `eax`, but MSVC 4.2 persistently allocates the record pointer in `edx` or `ecx`, uses `ebx` for the copied byte, and uses `esi` for the next-record temporary. The reference instead uses only `esi`/`edi` as callee-save registers: the record pointer is `esi`, output is `ecx`, count is `edi`, and the byte/next-record temporary shares `edx`. C and `/TP` probes and translation-unit context with the neighboring exact `0xd077` initializer functions produced the same extra-`ebx` allocation.

The tested formulation families included separate and mutated record pointers, explicit byte temporaries in several declaration orders, while and do/while forms, and compilation as C versus C++. All preserved the extra callee-save register or changed the output/count allocation. The precise source construct or translation-unit state causing the reference allocation remains unknown.

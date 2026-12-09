# Byte-pair expansion probe (`0x001824a8`)

Status: **blocked negative result**, not counted as byte-exact.

The 68-byte leaf expands four input bytes into eight output bytes per iteration: input bytes `a,b,c,d` become `a,a,b,b,c,c,d,d`. It advances input by four, output by eight, decrements the count by four, and assumes a nonzero multiple-of-four count.

Readable C forms reproduce the semantics but not the reference schedule. Shift/or packing compiles to masks, shifts, and ORs; direct byte stores compile to eight byte stores; union byte overlays compile through stack temporaries. None produce the reference's register byte-insertion sequence (`mov bl,ah; mov bh,ah; shl ebx,16; mov bl,al; mov bh,al`) followed by dword stores.

The prologue is also unusual for ordinary MSVC C: `push ecx` and `push edx` occur even though those are caller-save registers, and `ebp` is preserved without being used. They may be dead frame/register-allocation artifacts, but the tested local-union forms instead used explicit `sub esp` and real stack traffic. Optimization variations did not reconcile these differences. Nonmatching source was not committed.

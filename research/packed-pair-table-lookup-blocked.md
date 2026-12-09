# Packed pair table lookup blocker

Status: **blocked; no reconstruction committed**.

`FUNC-00005050` is a 61-byte packed-coordinate table lookup. The readable reconstruction in `build/next-small/gpairwords.c` reproduces the full prologue, both enclosing-word loads, high-byte stores into the temporary pair, both zero-extended word reloads, mask order, terminal table calculation, and all but four byte positions. The only mismatch is epilogue scheduling: MSVC places `add esp,4` after the final table calculation, while the reference places it immediately after the two mask operations and before `add eax,eax/or eax,ecx`.

Negative results include nested scopes, split temporaries, alternate expression ordering, signedness/type variants, adjacent-function context, `register` hints, and `/O1`/`\O2` comparison. The adjacent `AdvanceCellPair` at `0x00005090` is already byte-exact and did not affect the first function's epilogue scheduling when compiled in the same translation unit. No nonmatching source was committed.

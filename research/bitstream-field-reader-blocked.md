# Bitstream field reader probe (`0x001724e0`)

Status: **blocked**; no nonmatching reconstruction was committed.

The 75-byte entry is embedded at `.rdata` RVA `0x001940fc`. Its semantics are clear. The object keeps a byte-buffer pointer at `+0x11bc` and a bit position at `+0x11c4`. For a requested width it:

1. loads an unaligned dword from `buffer + (bitPosition >> 3)`;
2. byte-swaps that dword with the single `bswap` instruction;
3. shifts right by `32 - (bitPosition & 7) - width`;
4. masks through the dword table at `0x00594060`;
5. advances the bit position by the width.

The readable C/C++ formulation is straightforward, but the exact byte swap is the blocker. MSVC 4.2 did not compile any tested pure-C endian reversal to `bswap`:

- four-term shift/or reversal forms compile to multiple shifts, masks, and ORs;
- union byte overlays compile to byte loads and stores;
- two-stage nibble/byte-swap forms compile to XOR/mask/shift sequences;
- declaring `_byteswap`, `_byteswap_ulong`, `bswap`, `_bswap`, `htonl`, or `ntohl` with `#pragma intrinsic` only produces warning C4163, and the calls remain external calls;
- the already reconstructed big-endian memory readers confirm that byte-wise accumulation remains byte-wise rather than folding to an unaligned load plus `bswap`.

Probe source is preserved in ignored local file `build/next-small/gbitread.c`; intrinsic probes are in `gbswapintr.c`, `gbsintr2.c`, and `gbsforms.c` under the same ignored directory. Since the project reconstruction rule forbids assembly blocks and the instruction has no observed pure-C MSVC 4.2 lowering, this entry remains unresolved pending original translation-unit evidence or a valid compiler-level formulation.

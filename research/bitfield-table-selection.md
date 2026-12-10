# Bitfield table selection

Status: **raw byte-exact** for the one range, direct caller evidence (17 references), aligned and `int3`-delimited.

- `SelectEntry5050` at `0x00005050` (62 bytes) — extracts the high bytes of two adjacent words into a combined word, masks interleaved bitfields (`0xfe00` and `(x&0xfe)*2`), and indexes a dword table at `0x8a03e4`. Notable codegen fact: writing the high bytes into a two-byte local array and reloading it as a word reproduces MSVC's partial-register stack-combining pattern (`mov [esp+2],ch` / `mov [esp+3],ah` / word reload) exactly; shift-based formulations compile to completely different code (verified negative).

Reconstruction notes: ordinary C++ in [`bitfield_table_selection.cpp`](../src/reconstructed/bitfield_table_selection.cpp); no assembly. See [the range manifest](bitfield-table-selection-ranges.json) and [the strict report](bitfield-table-selection-byteexact-report.json). Historical naming and ownership remain unverified.

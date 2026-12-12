# Applying configuration defaults

FUNC-0009A940 spans [0x0009a940, 0x0009a9d0). The startup call at RVA 0xa44e9 passes no arguments and does not use a result. The return is at 0x9a9bd. The following two alignment bytes and four jump targets are part of the same compiled section. The [source](../src/reconstructed/config_defaults.cpp) uses descriptive names. Historical file ownership is open.

The modeled record base VA 0x5a9a60 follows independently from the relocated operands at RVAs 0x9a945 (0x5a9a72 minus 18) and 0x9a94f (0x5a9a68 minus 8). Both field addends are present in the compiled object. The loop starts from that base and advances 20 bytes at 0x9a9b0. A signed byte at +18 terminates the loop on -1. Only entries with bit 3 set at +19 reach the switch. The pointer at +0 names the destination, +4 holds a mask and +8 holds a default. Field +12 is unknown. The word at +16 resembles a width in the first few records but the routine never reads it.

The switch at 0x9a973 dispatches kinds 1–4 through the table at 0x9a9c0. The first three cases write a byte, word or dword. The last sets or clears masked bits. COFF section-local labels resolve to offsets 0x80, 0x3a, 0x44, 0x4f and 0x59. The indexed version with a plain destination local produced 112 bytes. A volatile pointer local and one load per mask branch reproduce the stack slot and the 144-byte extent. This explains the compiler choice without establishing original qualifiers.

Use the [integrated MSVC 4.2 build](../docs/build.md#integrated-comparison-image) with /MT /Gy /TP /O2 and the following [raw check](config-defaults-byteexact-report.json).

```sh
python3 -m tools.compare_image_ranges original/D3DPopTB.exe --candidate build/mapped/partial.exe --ranges research/config-defaults-ranges.json --require-exact
```

All 144 bytes match. The input record data remains outside the reconstructed image. The next startup call at 0xa44ee reaches 0x9a9d0. Of 71 distinct direct targets in the parent, 45 remain unmapped.

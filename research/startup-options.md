# Startup command line

FUNC-000A5310 covers [0x000a5310, 0x000a558d). The call at 0xa44bd pushes phase 1 and the caller removes four bytes. The function tests only the low argument byte at 0xa5378. EBX indexes the pointer array at VA 0x89c699 from one to the unsigned word count at VA 0x89c6bf, exclusive. The return is followed by three padding bytes. [Source](../src/reconstructed/startup_options.cpp) names are descriptive.

The PC uses a 128-byte temporary and copies the token after a slash or dash. It keeps comparing the existing buffer on unprefixed inputs. The reconstructed routine preserves the original lack of length and argument checks. It is unsuitable for untrusted command lines.

| String VA | Option | Observed action |
|---|---|---|
| 0x5cdb10 | HARDDRIVE | Phase 2 consumes the drive letter, uppercases it and defaults to C outside A–Z. |
| 0x5cdb08 | NAME | Copy the next argument to VA 0x89c48e. |
| 0x5cdafc | NOCONFIG | Set mask 0x20000000 at 0x89c661. |
| 0x5cdaf4 | LEVEL | Set bit zero at 0x89d17c and store a word and low byte. |
| 0x5cdae8 | SCREENRES | Set mask 0x80 at 0x89c665, store width and height words, parse and discard a third value. |
| 0x5cdae4 | FP | Set mask 0x1000000 at 0x89c665. |
| 0x5cdadc | ALLRES | Set mask 4 at 0x89c66d. |
| 0x5cdacc | FRAMERATEMOUSE | Write one at 0x5d54d8. |
| 0x5cdac4 | NOGAMMA | Write one at 0x5d54e0. |
| 0x5cdab8 | D3D_DEBUG | Set mask 0x400 at 0x89c66d. |

The unsigned comparisons support using an unsigned drive byte in the [shared record](../src/reconstructed/install_path.h). Both startup callers still match. The [older probe](stream-operation-forwarder.md) at FUNC-0015D4D0 matches all 14 bytes of pinned LIBCMT.LIB atox.obj section 3 after its single REL32 fixup at offset 6 targets _atol at RVA 0x15d420. The numeric parsing calls at RVAs 0xa5452, 0xa5496, 0xa54af and 0xa54c7 corroborate the atoi attribution. The integrated comparison counts this once under compiled probes.

Run the [integrated MSVC build](../docs/build.md#integrated-comparison-image) with /MT /Gy /TP /O2, then check the [637 matching bytes](startup-options-byteexact-report.json).

```sh
python3 -m tools.compare_image_ranges original/D3DPopTB.exe --candidate build/mapped/partial.exe --ranges research/startup-options-ranges.json --require-exact
```

The initialization routine at 0xa4450 still lacks 49 of 71 distinct direct targets. The next unmapped call at 0xa44ca enters 0xffce0.

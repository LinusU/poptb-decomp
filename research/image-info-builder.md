# Image information builders

Status: **raw byte-exact**, 208/208 bytes across two functions. Names are descriptive; no historical ownership is claimed.

`BuildImageInfo` reads a compact image input record, zeroes a 16-byte output record, stores its plane count, compression kind, height and depth, calculates the byte stride as `compression*depth/8` using signed division semantics, and stores the stride times height as the image size. The input compression indicator is a one-bit bitfield. Its entry VA is embedded at `.rdata` RVAs `0x00193efc`, `0x00193f8c`, and `0x00194024`.

`BuildExtendedImageInfo` is the adjacent 109-byte variant. It uses the same input compression bit and stride calculation, but reloads the input height and depth, writes an additional zero word at output offset `0x10`, and exhibits a distinct register schedule. Its entry VA is embedded at `.rdata` RVAs `0x00193ef8`, `0x00193f88`, and `0x00194020`, pairing it with `BuildImageInfo` in the same vtables.

The reconstruction is [`image_info_builders.c`](../src/reconstructed/image_info_builders.c), ordinary C++ with no assembly. In `BuildImageInfo`, the height is a 32-bit local while the depth remains a 16-bit local; that distinction reproduces MSVC 4.2's zero-extension and register allocation. The compression ternary reproduces the reference's `cmp`/`sbb`/biased-add sequence. The strict unmasked comparison in [the report](image-info-builder-byteexact-report.json) has zero unmatched bytes. Historical names, exact structure ownership, translation-unit membership, and final link order remain unverified.

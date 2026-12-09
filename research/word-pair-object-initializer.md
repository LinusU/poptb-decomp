# Word-pair object initializer (`0x00025200`)

Result: **56/56 bytes byte-exact** over `[0x00025200,0x00025238)`.

`InitializeWordPairObject` is an ecx-object initializer. It zeroes the first two words, the unaligned dword fields at `+0x23` through `+0x2f`, and fields `+0x08` through `+0x18`; copies the fixed-point screen-size words at `0x89c6cf` and `0x89c6d1` into object words `+0x04` and `+0x06`; and returns the object.

The reconstruction uses a packed readable object struct in `src/reconstructed/word_pair_object_initializer.c`. As with the global-memory diagnostic family, the probe models the original data addresses through the spanning `dta_58f150` byte array; this is a linker-layout expedient rather than a final decomposition of the original globals. The probe harness's leading data pad is `0x18d150` bytes, placing `dta_58f150` at virtual address `0x58f150` so both fixed-point word operands encode their reference addresses exactly.

Validation:

```sh
python3 -m tools.compare_image_ranges original/D3DPopTB.exe \
  --candidate build/wordpair-init/lk.exe \
  --ranges build/wordpair-init/ranges.json \
  --require-exact
```

The strict raw comparison reports 56 matched bytes, zero unmatched reference bytes, and zero unmatched candidate bytes. Earlier scanner notes described the self-return scheduling as a near miss; writing the operations in reference order with the packed struct naturally reproduces the exact `mov eax,ecx` position under MSVC 4.2 `/O2 /MT`.

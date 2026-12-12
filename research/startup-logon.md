# Startup logon name

[Source](../src/reconstructed/startup_logon.cpp) and [raw comparison](startup-logon-byteexact-report.json) use descriptive names. The original source file is unknown.

- FUNC-000FFC20 spans [0x000ffc20, 0x000ffcd7), including the frame handler at 0xffcc5 and cleanup thunk at 0xffccf. The call at 0xa4483 passes no stack arguments and ignores EAX. It clears the byte at VA 0x89c5ae, opens the logon path named at VA 0x5d6ab0 and queries UserName (VA 0x5d6aa4) with an eight-byte limit into a 64-byte local buffer. Only a successful query copies the string. The frame metadata at VA 0x595ac8 is an external binding.
- FUNC-00129F00 spans [0x00129f00, 0x00129fb0). The call at 0xffc5b passes the registry object in ECX and one path pointer on the stack. The callee pops four bytes. It compares prefixes case-insensitively against 22-byte records at VA 0x5e0990, ORs the matched index with 0x80000000 and skips one nonzero separator byte. The handle goes to offset zero. EAX returns 0 on success or -1 on failure. The following jump belongs to the previously mapped destructor.

The extra derived class in the first /GX probe introduced a second cleanup and produced 191 bytes. Sharing the existing registry class restored the 183-byte contribution. Recompiling the earlier startup settings unit changed two local COFF labels after the header change. Their bound VAs stayed fixed.

Run the [integrated MSVC build](../docs/build.md#integrated-comparison-image) with /MT /Gy /TP /O2 /GX for this file, then use the following check.

```sh
python3 -m tools.compare_image_ranges original/D3DPopTB.exe --candidate build/mapped/partial.exe --ranges research/startup-logon-ranges.json --require-exact
```

All 359 bytes match. The next unresolved call in the startup path is at 0xa44bd to 0xa5310.

# Startup settings

The call at PC RVA `0x000a4471` tests EAX and jumps to the failure path on zero. The [startup source](../src/reconstructed/startup_settings.cpp) and [registry helpers](../src/reconstructed/registry.cpp) use descriptive names. Historical file membership remains open.

| Task | End RVA (exclusive) | PC evidence |
|---|---|---|
| FUNC-000A42A0 | 0x000a4444 | No stack arguments. The main body ends at 0xa4432, followed by the frame handler and destructor thunk. The handler uses metadata at VA 0x595538. |
| FUNC-00129E80 | 0x00129ef3 | Closes the old key, selects current user or local machine, creates the Bullfrog root at VA 0x5e0948 and optionally a child. Pops 8 bytes. |
| FUNC-0012A0E0 | 0x0012a12e | Rejects a missing name or key, passes the size by address to RegQueryValueExA at 0x12a10c. Pops 12 bytes. |
| FUNC-0012A2E0 | 0x0012a388 | Accepts types 1 and 2. A zero limit queries the size. A fallback copy still returns -1. Pops 16 bytes. |
| FUNC-0012A390 | 0x0012a40a | Reads four bytes. Types 4 and 5 pass through, type 6 takes BSWAP at 0x12a3f0. Pops 8 bytes. |
| FUNC-0012A410 | 0x0012a478 | Returns the queried type, -2 for an opened and closed subkey, or -1. Pops 4 bytes. |

The five methods receive the object in ECX, with a four-byte handle at offset zero. The startup frame uses one such object at EBP-16. The strings at VAs 0x5cda88, 0x5cda78 and 0x5cda64 identify DrawFrameRateLimit, InstallDrive and InstallDirectory. The frame limit defaults to 40 and clamps unsigned values to 12–60. The second open reads an eight-byte drive buffer and a 270-byte directory. The code uppercases the first drive byte and strips one leading slash. Declining the fallback exits with zero. Otherwise the fallback is C:\\POP3.CD.

MSVC 4.2 /MT /Gy /TP /O2 with /GX for startup_settings.cpp gave six differing bytes in the slash loop when the drive and directory were separate globals. Modeling the adjacent addresses 0x89cc14 and 0x89cc15 as offsets 0 and 1 of one record resolved them. The type and name are provisional. The full startup contribution includes the two cleanup thunks. Its data references are bindings, including the exception metadata.

Run the [integrated build](../docs/build.md#integrated-comparison-image) with the pinned runtime and substitute the output directory below.

```sh
python3 -m tools.compare_image_ranges original/D3DPopTB.exe --candidate build/settings-clean/partial.exe --ranges research/startup-settings-ranges.json --require-exact
```

The [raw comparison](startup-settings-byteexact-report.json) covers all 1,007 bytes. Combined coverage is 41,314 unique source bytes plus 61,871 runtime bytes. The parent at 0xa4450 still has 49 unmapped direct targets. The next is 0xffc20 at the call at 0xa4483.

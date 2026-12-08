# Guarded object mode writes (`0x00158990`, `0x00158b20`)

Status: **raw byte-exact**, 88/88 bytes across two functions. Names are descriptive; no historical symbol is claimed.

- `WriteGuardedMode64`: 44 bytes at `[0x00158990,0x001589bc)`
- `WriteGuardedMode70`: 44 bytes at `[0x00158b20,0x00158b4c)`

Under the observed cdecl ABI each function accepts a guard value, object pointer, two dword values, and a byte mode. If the guard and object are nonzero, it stores the dword pair at adjacent object fields, sets one object flag bit at `+0x08`, and stores the byte mode. The first function uses fields `+0x64/+0x68/+0x6c` and flag `0x100`; the second uses `+0x70/+0x74/+0x78` and flag `0x80`. Exact field semantics remain unverified.

`src/reconstructed/guarded_mode_writes.c` contains readable C only; no assembly or machine-code stubs are used. The pinned MSVC 4.2 `/O2 /MT` candidate places the functions at RVAs `0x00001000` and `0x00001030`. The strict raw comparison in [the report](guarded-mode-writes-byteexact-report.json) is exact. Source SHA-256 `f650235d1da34e289ae399d8a4c6e3990e35c784cff3c989e79e2da4ad7b08bc`; candidate SHA-256 `23fef504e55f213488dfa600ba5da91174ee7dff1fa673ec8951f9bc26a0153c`. Exact names, source spelling, translation unit, and final link order remain unverified.

# Device teardown (1 function, 84 bytes)

Status: **raw byte-exact** for the full range, direct caller evidence.

- `Op16E2A0` (`Obj16e::M`) at `0x0016e2a0` (84 bytes, 7 refs) — device teardown member with four solved call targets: positive-nesting guard on the word flag, two thiscall member operations back-to-back (the first reuses the incoming ecx-this without reload), four-argument message import through the volatile-fp slot idiom passing `(unsigned short)w0` (the xor/mov-ax zero-extension idiom), flag zeroing, then the **nested conditional release** — the outer `if (f20)` member-invokes the field object and the inner `if (f20)` frees through the solved `0x15ad50` family and zeroes the field; the inner re-test reproduces MSVC's reload-after-call exactly (a single combined conditional elides it — verified negative). Three forward axes plus one backward axis converged in two iterations.

Reconstruction notes: ordinary C++ in [`device_teardown.cpp`](../src/reconstructed/device_teardown.cpp); no assembly. Scan pitfall recorded: x86len mislengths the `66 c7 /0` operand-sized immediate, desyncing displacement scans — hardcoding positions is safe once the shape is verified byte-identical. See [the range manifest](device-teardown-ranges.json) and [the strict report](device-teardown-byteexact-report.json). Historical naming and ownership remain unverified.

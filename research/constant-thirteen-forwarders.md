# Constant-13 slot forwarders

Status: **raw byte-exact**, 22/22 bytes across two functions. The names are descriptive; no historical ownership is claimed.

- `InitializeSlotThirteen` at `0x00015d680` has two direct callers, beginning at `0x00015bb31`. It calls the slot initialization routine at `0x00015e010` with constant argument `13`.
- `ReleaseSlotThirteen` at `0x00015d690` has three direct callers, beginning at `0x00015bb7c`. It calls the slot release routine at `0x00015e080` with constant argument `13`.

The reconstruction is [`constant_thirteen_forwarders.c`](../src/reconstructed/constant_thirteen_forwarders.c), ordinary C with no assembly. The downstream routines are declared but not reconstructed here. Harness-only padding places each downstream stub at its reference displacement (`0x990` and `0x9f0` bytes after its wrapper); the padding is layout scaffolding, not reconstructed logic.

The pinned MSVC 4.2 `/O2 /MT` candidates were linked without the CRT. The strict unmasked [initialize report](constant-thirteen-initialize-byteexact-report.json) and [release report](constant-thirteen-release-byteexact-report.json) both have zero unmatched bytes.

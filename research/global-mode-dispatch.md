# Global mode dispatch

Status: **raw byte-exact**, 27/27 bytes. The names are descriptive; no historical ownership is claimed.

`DispatchGlobalMode` at `0x00086b40` has one direct caller at `0x00030e43`. It reads the mode dword at original VA `0x0098c980`; mode 0 tail-dispatches through the function pointer at `0x0098c9ac`, mode 1 tail-dispatches through the function pointer at `0x0098c9dc`, and all other modes return directly.

The reconstruction is [`global_mode_dispatch.c`](../src/reconstructed/global_mode_dispatch.c), ordinary C with no assembly. A `switch` reproduces MSVC 4.2's branch ordering and outlined tail jumps exactly. Harness-only initialized padding places the three globals at their original VAs; the padding is layout scaffolding, not reconstructed data.

The pinned MSVC 4.2 `/O2 /MT` candidate was linked without the CRT. The strict unmasked comparison in [the report](global-mode-dispatch-byteexact-report.json) has zero unmatched bytes.

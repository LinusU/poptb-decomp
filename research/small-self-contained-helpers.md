# Small self-contained helpers

Status: **raw byte-exact**, 39/39 bytes across two functions. The names are descriptive; no historical ownership is claimed.

- `GetDriveLetter` at `0x00012b490` has one direct caller at `0x00012b469`. It is a stdcall helper that returns the first path byte when the second byte is `:` and otherwise returns zero.
- `StreamState::StreamState` at `0x0001757d0` has one direct caller at `0x00016e9d0`. It zeroes the word at `+0x0c` and dwords at `+0x10`, `+0x1c`, `+0x08`, and `+0x18`, then returns the constructed object.

The reconstructions are [`drive_letter_helper.c`](../src/reconstructed/drive_letter_helper.c) and [`stream_state_constructor.c`](../src/reconstructed/stream_state_constructor.c), ordinary C/C++ with no assembly. Both natural implementations matched MSVC 4.2 exactly without layout scaffolding.

The pinned MSVC 4.2 `/O2 /MT` candidates were linked without the CRT. The strict unmasked [drive-letter report](drive-letter-helper-byteexact-report.json) and [stream-state report](stream-state-constructor-byteexact-report.json) both have zero unmatched bytes.

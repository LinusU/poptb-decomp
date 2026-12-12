# Startup callees

The [range manifest](startup-callees-ranges.json) and [raw results](startup-callees-byteexact-report.json) identify the exact 24 new contributions. They total 2,735 independent bytes including the event switch table and a cleanup thunk. Each FUNC task records its first direct call from RVA 0xa4450. The [external bindings](../config/gog-1.02-d3d/externals.csv) identify operand locations. File boundaries and descriptive labels are provisional.

| Entry RVAs | Source and PC evidence |
|---|---|
| 0x9a690, 0x12a7b0 | [Text conversion](../src/reconstructed/startup_messages.cpp) reads 16-bit elements and optionally emits the nonzero high byte first. The next call copies at most 64 bytes, using VA 0x5e0ab8 for a null input. |
| 0x12a710, 0x12b1e0 | The message loop uses a 28-byte MSG, removes messages and dispatches at most 2,000. The event wrapper forwards two stack dwords between two zero arguments. |
| 0x8b850, 0x8b890, 0x8bd90 | [Service callbacks](../src/reconstructed/startup_services.cpp) use vtable offset 0x10 with modes 2 and 3. Teardown processes four eight-byte attachments and a linked list. |
| 0x18810, 0x4fbd0 | [Mode and palette](../src/reconstructed/startup_modes.cpp) index players by signed byte with stride 3,173. The palette loop advances 20 bytes and terminates on bit zero at offset 19. |
| 0x126c10 | [Event decoding](../src/reconstructed/startup_events.cpp) takes one output pointer, uses 12 local bytes, and dispatches through five entries at RVA 0x126cf4. The export's 104-byte lead omits reachable cases. All 248 bytes through 0x126d08 match. |
| 0x7ad90, 0x9c960, 0xb25d0 | [Input and display](../src/reconstructed/startup_input.cpp) transfer pairs of dwords. Saved 16-bit coordinates are zero-extended into the last point and sign-extended for the callback. Cursor centering uses client offsets 320 and 240. |
| 0xa9c50 | [Key reset](../src/reconstructed/startup_keys.cpp) clears 256 bytes and initializes two 256-entry state arrays. Six paired key tests build the modifier mask. |
| 0x9c9f0 | [Timing](../src/reconstructed/startup_clock.cpp) reads GetTickCount through VA 0xd0c784. Interval deltas shift left six and saturate at 0x1000000. |
| 0x17140 | [Save path](../src/reconstructed/startup_save.cpp) consumes bit 29 at VA 0x89c665, uses three 272-byte buffers and passes a 0x125c-byte record. |
| 0xfdac0, 0x59380, 0x11220 | [Resource cleanup](../src/reconstructed/startup_cleanup.cpp) walks 48-byte slots, followed separately by 52-byte and 24-byte arrays. The final jump from 0x59380 targets 0xfdac0. |
| 0x1fff0, 0x53cb0, 0xf1900, 0x100540 | Cleanup releases two or four nullable pointers, deletes the object at VA 0x98ce6c and stops five services when byte VA 0x89c6f3 is set. The flag update at 0x20032 uses inline assembly. |
| 0xa492e | [Frame cleanup](../src/reconstructed/startup_frame.cpp) is an eight-byte hand-written x86 thunk. The parent calls it at 0xa48df with the local registry object at EBP-16. Its tail jump targets 0x129fb0. |

Use the [integrated build](../docs/build.md#integrated-comparison-image) with the pinned MSVC 4.2 /MT /Gy /TP /O2 compiler. Initial probes with different import declaration order selected different registers for seven bytes in the message pump. The initial event switch had the correct size but different store order. Reordering declarations and the independent field stores yielded the unmasked matches.

```sh
python3 -m tools.compare_image_ranges original/D3DPopTB.exe --candidate build/mapped/partial.exe --ranges research/startup-callees-ranges.json --require-exact
```

This checks local machine-code identity. It leaves downstream calls, globals, indirect targets and runtime behavior open.

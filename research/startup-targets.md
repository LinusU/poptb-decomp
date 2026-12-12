# Direct startup targets

The instruction walk starts at RVA 0x000a4450 and stops at 0x000a4924 before the frame handler. It finds 77 direct E8 calls to 71 distinct destinations. [The audit](startup-audit.json) records the source and destination of each call and checks the entire mapped interval at every entry. Calls through the import table or a vtable and calls inside the destinations are outside this count.

The original 26 compiled targets plus [24 new source contributions](startup-callees.md) account for 50. The [local assembly plan](../config/gog-1.02-d3d/startup.csv) covers the other 21 targets and the parent. It records exclusive instruction ends. The [linker](../tools/startup_targets.py) adds switch data after those ends. This local build resolves the calls for byte comparison. The compiler-only build still needs 21 target implementations and the caller. The local comparison image cannot run the game.

## Boundary checks

- The parent's frame handler is at 0xa4924. Its cleanup at 0xa492e is also an independent compiled target. The seven addresses and eleven selectors at 0xa4938 and 0xa4954 end at 0xa495f.
- The switch at 0x93075 uses twelve addresses and 26 selectors. Include the frame handler and the destructor thunk at 0x931b0 before the table at 0x931b8. Likewise 0x2f190 includes the two cleanup thunks and frame handler through 0x2f319.
- The two indirect jumps at 0x9ab2c and 0x9ac86 use consecutive tables with five and four entries. At 0x9ad20 the analogous tables have four and five entries. The six-address table at 0xa27b8 and four-address table at 0x5803c are also included. The latter uses 14 selectors.
- The body starting at 0xaab80 has 10,820 instruction bytes and three switch tables at 0xad5c4, 0xad804 and 0xad814. The first and last use 194 and 184 selectors. The second follows two bytes of alignment. All eight pre-existing flag thunks inside this range must agree with the reassembly.
- The lead at 0xfca00 extends past the interior entry at 0xfcb38. Its return is at 0xfcc72, followed by cleanup and frame handler through 0xfcc85. The earlier 611-byte estimate ends inside an instruction.
- The event reader at 0x126c10 is independently compiled through its switch table. See [the source report](startup-callees-byteexact-report.json).

## Interpretation

The local assembler rebuilds the exact instruction forms and recalculates relative operands at their assigned addresses. These instructions and switch data derive from the reference. No local assembly is included in the independent layout, whole-file coverage, or source-match count. The two comparison images remain separate. Reproduction commands are in [the build guide](../docs/build.md#startup-call-audit).

The next independent source claim is FUNC-0009A9D0, called at 0xa44ee. Replace its local plan entry with the compiled contribution and retire the two corresponding table specifications after checking their target addresses. Continue to require every direct call site and target to match.

# Roadmap

The milestones describe evidence to collect and gates to pass. Work proceeds in small independently reviewable changes. The coordinator can assign unrelated ranges concurrently. Build identity, shared types, and section layout each have one integration owner.

| Milestone | Work | Exit evidence |
|---|---|---|
| 0. Target and build baseline | Verify the GOG executable and pinned toolchain inputs. Run the independent Win32 probe twice. Establish the initial executable and data section map, including the two PE sections named `CSEG`. | Reproducible reference validation, recorded tool hashes, probe PE/PDB results, and a list of understood build-time differences. |
| 1. Pilot | Calibrate using terrain height and cell-ring routines. Test both low-risk arithmetic and table/state access. Reproduce the original Drydock scenario baseline. | Confirmed entries and ABI, reproducible comparison reports, and stable original-only scenarios with the input and target hashes. |
| 2. File reconstruction | Follow cross-port evidence and identify CRT contributions, compiler helpers, local statics, jump tables, ordering and padding. Track tentative PC translation units around `IO.cpp`, level loading, world updates, and rendering. | A supported first translation-unit range, documented alternatives and split-map evidence. Keep unresolved areas explicitly open. |
| 3. Subsystem coverage | Expand through the turn loop, simulation, asset loading, script interpreter, UI, then platform boundaries. In parallel inventory renderer startup, surface/texture management, draw lists, audio and input. Record the first terrain frame as an early renderer milestone. | Per-range machine-code and data reports, reviewed layouts and repeatable behavior traces. Separate engine ownership from platform and library attribution. |
| 4. Whole-image layout | Determine object order, sections, data and resource placement, imports, relocations and build metadata. Check locally identified library inputs and any platform-specific or third-party contributions. | Complete raw section and PE-header accounting. A normalized report can diagnose layout differences while raw differences remain visible. |
| 5. Release verification | Use a clean pinned environment, compare the complete output to the pinned SHA-256, and verify another operator can reproduce it. Record every adjustment and show which inputs produced each section. | Identical file size and SHA-256, independently repeated. Original-source confidence is still reported separately by translation unit. |

## Work order

The build probe, inventory audit, oracle baseline, and comparison-tool pilot are complete. Start function work with the three ready RVAs in the [function workflow](functions.md). The renderer trace can proceed in parallel. Historical naming and file attribution can proceed separately. Reassess effort after the first real candidate comparison using time per routine, uncertain boundaries, and differences requiring translation-unit context. Keep the candidate inventory count separate from the measured code and data coverage.

For each milestone, track known code ranges, symbol coverage, normalized instruction matches, exact code/data bytes, scenario outcomes, and raw PE equality. Report compiler helper/library attributions and unresolved regions without counting them as authored matching source. Keep a short record of the first divergent byte or event so another agent can pick up an incomplete task.

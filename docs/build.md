# Build and verification

## Integrated comparison image

Use a fresh output directory. With the pinned compiler unpacked in `local/msvc-src` and Wibo 1.2.0 at `local/wibo`, run from the repository root.

```sh
python3 tools/build_objects.py local/wibo local/msvc-src build/mapped
python3 -m tools.link_reconstruction build/mapped --libcmt local/msvc-src/lib/LIBCMT.LIB
python3 -m tools.compare_image_ranges original/D3DPopTB.exe \
  --candidate build/mapped/partial.exe --ranges build/mapped/ranges.json \
  --require-exact > build/mapped/report.json
```

The first command verifies the pinned MSVC inputs and compiles each source under `src/` with `/MT /Gy`. The default is `/TP /O2` because many legacy C++ probes have a `.c` extension. [Per-source switches](../config/gog-1.02-d3d/compile.json) select C, size optimization, frame pointers or exception handling where required. Object directories keep same-stem C and C++ sources distinct.

The second command places complete code sections and applies i386 relocations using the checked-in [layout](../config/gog-1.02-d3d/layout.csv) and [external addresses](../config/gog-1.02-d3d/externals.csv). The `--libcmt` option also links the [runtime sections](../config/gog-1.02-d3d/runtime.csv) from the pinned library. Omit it for a source-only comparison. Both build steps run without a game binary. The comparison step reads the pinned reference and rejects missing, short, long or differing candidates. See the [startup record](../research/startup.md) for counts and omissions. Do not launch `partial.exe`. It is a PE32 container for comparing code, with zero-filled gaps and no startup path.

## Whole-file comparison

After the integrated link, run the following command. Omit `--verify` to build without the original game.

```sh
python3 -m tools.target_image build/mapped local/msvc-src/bin/LINK.EXE --verify original/D3DPopTB.exe
```

BUILD-004 emits a non-runnable `target.bin` with the target file size and section layout. The [builder](../tools/target_image.py) uses the standard DOS stub from the hash-checked linker, the target manifest, and observed section extents and flags. It generates the PE32 headers, including the two CSEG entries and the shorter relocation directory inside .reloc. The initialized data size in the optional header includes the aligned virtual extent of .data.

The [import manifest](../config/gog-1.02-d3d/imports.csv) records the pinned PE's 14 descriptor groups and 258 imports in thunk order. Rows with empty name and ordinal fields declare a DLL. The hint/name pool follows the recorded name order, with two-byte alignment. The lookup and address tables use sorted DLL groups. Their RVA intervals are [0x90c140, 0x90c580) and [0x90c580, 0x90c9c0). Verification reproduced the entire header [0, 0x400) and .idata [0x1ee400, 0x1f0400), including file alignment, for 9,216 bytes separate from code coverage.

`coverage.json` reports disjoint contributions and half-open missing file offsets. Gaps remain unclaimed even when zero bytes happen to match. Verification checks each contribution against the pinned file. Add `--require-complete` for the release gate, which fails while any gap remains or the full hash differs. The comparison never fills gaps with game bytes.

## Startup call audit

After the integrated comparison build, use Cargo and the local GOG executable to prepare a separate fixed-address startup image.

```sh
cargo build --locked --manifest-path tools/startup_asm/Cargo.toml --target-dir build/startup-asm
python3 -m tools.startup_targets prepare build/mapped
python3 -m tools.startup_targets link build/mapped
python3 -m tools.startup_targets audit build/mapped
```

Preparation checks the reference digest and creates a new `build/mapped/startup-asm/` directory. It preserves any existing work by refusing to overwrite that directory. Use a fresh build directory to regenerate. The local text describes each instruction by VA, iced-x86 encoding name, operands and prefixes. Intel syntax after the semicolon is a comment. Indexed jump tables use local JSON with label RVAs and selectors. Keep both types of files local.

The link step reads the compiled comparison image and local text, without reading the game. It emits `startup.bin` and `startup-ranges.json` separately. The audit checks the caller and all target bytes against the original and writes `startup-audit.json`. The [recorded audit](../research/startup-audit.json) contains every call site, target and contribution origin. [Boundary notes](../research/startup-targets.md) describe the tables and the outstanding source work.

Use `cargo test --locked --manifest-path tools/startup_asm/Cargo.toml --target-dir build/startup-asm` for the assembler tests. The standard Python test suite checks the call inventory, missing or displaced entries, table dimensions, branch targets and overlaps.

## Inputs

Use a Windows x86-capable environment for the first probe. The reference package is the portable MSVC 4.2 snapshot pinned in the target manifest. The compiler candidate is `CL.EXE` 10.20.6166 and the linker candidate is `LINK.EXE` 4.20.6164. Runtime startup matches stock `LIBCMT.LIB`, and the PE import hints match pre-4.2b Win32 libraries. The game contains the DirectX 6.0 `DXGUID.LIB` data block. The archive's `DDRAW.LIB`, `DINPUT.LIB`, `DSOUND.LIB` and `DXGUID.LIB` are pinned as SDK inputs. Keep the SDK and compiler under separate directories so the library search order is explicit.

```sh
python3 tools/project.py verify-reference /path/to/D3DPopTB.exe
python3 tools/project.py verify-inputs --msvc-root /path/to/MSVC420 --dxsdk-root /path/to/DIRX6SDK.98
```

On Windows, run the following in a command prompt. The probe builds a tiny independent C program with an x86 toolchain and emits a PDB under `build/probe`. Move the output aside before rebuilding for a clean comparison.

```bat
tools\probe.cmd C:\tools\MSVC420
```

On macOS or Linux with a compatible Wibo executable, use a fresh output directory for each build.

```sh
tools/probe-wibo.sh /path/to/wibo /path/to/MSVC420 build/probe-a
tools/probe-wibo.sh /path/to/wibo /path/to/MSVC420 build/probe-b
```

The [probe report](../research/compiler-probe.md) records the verified Apple Silicon workflow, the `reccmp` result, and the expected timestamp and debug path differences.

Inspect the PE headers, linker version and timestamps, record compiler and linker hashes, and see whether the symbols are readable. The probe's flags only test the tooling. Record production flags as hypotheses until measurements support them. The original game contains no debug directory. A comparison build can produce a PDB for its own symbols.

## Comparing the target

The project ships the single-target `reccmp-project.yml` so contributors can detect the known original from a local game folder. Pin the reccmp release used for a report and record it with results. Run the original detection from repository root.

```sh
reccmp-project detect --what original --search-path /path/to/installed/game
```

Once a comparable build emits `D3DPopTB.exe` and its own PDB, register it with `reccmp-project detect --what recompiled --search-path build`. Run `reccmp-reccmp --target GOG102D3D` from the directory containing the build configuration. Reports must cite the original address, rebuilt symbol, calling convention, flags and any normalized operands. Confirm exact source provenance independently of similarity scores. The standalone probe is a different executable and has its own output directory.

Use `tools/project.py verify-reference` on a candidate only for the final **raw** equality gate. An identical hash is required. Keep intermediate normalized reports separate. Compare the PE timestamp explicitly in reproducibility work, along with resource ordering, data padding, relocation order, compiler paths and link order. ReproBit is a later exact-build model. Treat timestamps or other adjustments as documented build inputs with their own review.

Development builds, fixtures and reports can be derived locally from a supplied executable. The repository tracks tooling, evidence notes and target metadata. Keep redistributed inputs and outputs out of the checkout.

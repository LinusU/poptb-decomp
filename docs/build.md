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

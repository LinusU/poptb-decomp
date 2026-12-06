# Compiler and comparison probe

On 2026-12-06 the pinned x86 MSVC 4.2 files built the standalone `tools/probe.c` twice on an Apple Silicon Mac with Wibo 1.2.0 under Rosetta. The macOS Wibo release file had SHA-256 `2b3000ef6a7a490c24ccd71967735ae0005e218922e51806cca1b8d77fd3cf7c`. The compiler and DirectX SDK files passed `tools/project.py verify-inputs`. The probe itself exercises the compiler, linker and Win32 runtime; it has no DirectX dependency.

```sh
tools/probe-wibo.sh /path/to/wibo /path/to/MSVC420 build/wrapper-a
tools/probe-wibo.sh /path/to/wibo /path/to/MSVC420 build/wrapper-b
cmp -l build/wrapper-a/probe.exe build/wrapper-b/probe.exe
```

Both outputs were 26,112-byte i386 PE32 files with linker version 4.20. Both ran with exit status 0. Both links produced a legacy MSVC PDB 2.00 file. The EXEs differed at six file offsets. Five were the varying low bytes of the COFF timestamp, three debug-directory timestamps and the NB10 CodeView timestamp. The sixth was the directory name embedded in the CodeView PDB path.

| Zero-based file offsets | Source |
|---|---|
| `0x88` | COFF timestamp |
| `0x3c04`, `0x3c20`, `0x3c3c` | Misc, FPO and CodeView directory timestamps |
| `0x64d8` | NB10 timestamp |
| `0x6527` | Character distinguishing `wrapper-a` and `wrapper-b` in the PDB path |

Linking those same independent object files with the same options minus `/debug` and `/pdb` produced two runnable files differing only in the COFF timestamp at `0x88`. This was a diagnostic experiment. Neither pair passed raw equality.

## Comparison

`reccmp` 0.1.10 detected the exact GOG file using the repository configuration. In a separate scratch project, it loaded the second probe's old-format PDB and matched the 28-byte `main` at VA `0x00401000` against the first probe at 100%. The scratch probe used a `FUNCTION: PROBE` annotation for that VA. The probe feedback loop is verified through the comparison stage. The game has not been rebuilt.

`llvm-pdbutil` rejected this PDB format. The `cvdump.exe` bundled with reccmp read it successfully. In this trial reccmp's adapter invoked Wibo as `wine`, and the scratch `winepath` wrapper mapped `-w` to `wibo path -w` and other arguments to `wibo path -u`. Keep such aliases scoped to the comparison environment. A Windows host can invoke cvdump directly.

The raw captures, generated executables and PDBs stay in scratch. For the recorded wrapper builds their executable SHA-256 values were `d7f0766f9e994ddef0809391fc14b49b7ff390799e05c673d8c6d618866069d5` and `3c634011f3731d60f2732897c78b13eeac9369cd9b5e8208beceb6648c3c6d6a`.

## Function-order register allocation probe

During the `FUNC-0004E940` reconstruction probe, two identical copies of the same 167-instruction scratch function were compiled in one MSVC 4.2 translation unit. The first copy had the same normalized allocation as the isolated compile; the second used a different allocation. Reversing the function names while keeping their order did not change the result. This is evidence that MSVC 4.2 codegen state can depend on preceding functions in a translation unit. Future exact comparisons therefore need the real translation-unit order, not only an isolated function compile. In padding experiments the stable allocation modes repeated, but restoring the baseline mode restored the baseline instruction stream exactly; no padding context independently solved the remaining branch-allocation differences in the scratch candidate.

# Populous: The Beginning · Direct3D preservation project

This workspace investigates the GOG 1.02 Direct3D executable, `D3DPopTB.exe`. The long-term goal is faithful source reconstruction, including original names and translation units wherever the evidence supports them. The executable target is a 100% byte match from declared build inputs. Source identity is a separate historical question. A stripped binary cannot establish exact original spelling, comments, header contents, or even unique source code.

| Target property | Value |
|---|---|
| SHA-256 | `815ba8a550f571c38b602cf3386f65aab942667a4a2d9c7096b3660deac2eacd` |
| Size | 2,275,840 bytes |
| Image base | `0x00400000` |
| Entry RVA | `0x0015d6c0` |
| PE timestamp | `0x365c12fc` |
| Machine and format | i386 PE32 |

## Start here

Python 3.9 or newer is sufficient for the repository checks. Run from the repository root.

```sh
python3 tools/project.py validate
python3 tools/project.py queue
python3 tools/project.py verify-reference /path/to/D3DPopTB.exe
python3 -m unittest discover -s tests
```

The GitHub workflow validates the registry and runs the tooling tests without game files. Local tools can use a personally supplied copy at `original/D3DPopTB.exe`. Keep toolchain and SDK installations, Ghidra databases, generated listings, game files, and reports under ignored paths or outside the checkout. The project includes a standalone Win32 compiler probe. Its procedure and the intended comparison workflow are in [Build and verification](docs/build.md).

- [AGENTS.md](AGENTS.md) defines how agents claim, investigate, verify, review, and hand off work.
- [Function workflow](docs/functions.md) covers picking one RVA, recording its evidence, and running the strict byte check.
- [Roadmap](docs/roadmap.md) defines milestone gates and the initial work order.
- [Evidence and layout](docs/evidence.md) defines names, instruction addresses, ranges, and how historical file names become credible.
- [PS1 cross-check](research/ps1-crosscheck.md) records the first PC and PS1 correspondences.
- [Function inventory audit](research/function-inventory.md) records the PE section check and the initial map corrections.
- [Function comparison pilot](research/pilot-001.md) records the first ABI evidence, raw range reports, and review checklist.
- [Prior work](upstream/README.md) lists references and provenance boundaries.

## Integrated build

The [source map](src/filenames.md) connects 14 prototype filename leads to the available PC evidence. [Build and compare](docs/build.md#integrated-comparison-image) to reproduce **1,801 exact ranges covering 108,119 unique bytes** with the pinned runtime. This includes shared tails, compiler helpers and small stub-shaped methods. It is a raw comparison count, separate from gameplay coverage.

The [whole-file comparison](docs/build.md#whole-file-comparison) also rebuilds 9,216 header and import bytes. The result is a non-runnable partial image. The full GOG executable remains open.

The [startup call audit](docs/build.md#startup-call-audit) verifies 77 calls to 71 distinct targets in a separate local image. Of these targets, 50 compile from source and 21 use reference-derived assembly. The latter are excluded from independent coverage.

The [layout](config/gog-1.02-d3d/layout.csv) lists each compiled contribution. Startup evidence covers the [runtime and entry point](research/startup.md), [settings](research/startup-settings.md), [logon name](research/startup-logon.md), [command line](research/startup-options.md), [directories](research/startup-directories.md), [configuration defaults](research/config-defaults.md) and [startup callees](research/startup-callees.md). See the [earlier survey](research/function-survey-2026-12-07.md) for historical probe results. The expansion, software renderer and PS1 port remain outside the PC build target.

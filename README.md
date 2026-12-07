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

Current baseline: the pinned toolchain built a [standalone comparison probe](research/compiler-probe.md), and all three [original-game oracle scenarios](research/oracle-baseline.md) repeated byte for byte. The source tree contains raw byte-exact [constant-true predicate](src/reconstructed/constant_true_predicate.c), [cell-pair advance](src/reconstructed/advance_cell_pair.c), [byte-field equality predicates](src/reconstructed/byte_field_equals.c), a [packed-word flag update](src/reconstructed/word_flag_update.c), ordered object flag [update](src/reconstructed/object_flag_update.c)/[clear](src/reconstructed/object_flag_clear.c) routines, a [signed-word clamp](src/reconstructed/word_clamp.c), a [nested byte-field predicate](src/reconstructed/detached_byte_predicate.c), a [range checksum](src/reconstructed/range_checksum.c), a [type-five field predicate](src/reconstructed/type_five_field_matches.c), and an [object byte setter](src/reconstructed/object_bytes.c), plus [semantic terrain-height](src/reconstructed/terrain_height.c) and [terrain-object-area](src/reconstructed/terrain_object_area.c) reconstructions that are not certified implementation matches. The predicate's historical name and translation-unit boundary remain unclaimed. Diagnostic byte-exact probes remain separate from final implementation coverage. The expansion, software renderer, and PS1 port are outside the build target. PS1 material is evidence for the PC analysis.

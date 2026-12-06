# Prior work

| Reference | Use | Provenance |
|---|---|---|
| [LEGO Island](https://github.com/isledecomp/isle) · [reccmp](https://github.com/isledecomp/reccmp) · [ReproBit](https://github.com/isledecomp/reprobit) | Original MSVC 4.2 comparison workflow, rebuilder discipline, and verification of exact outputs | Read upstream licenses before reusing code. |
| [Black & White splits](https://github.com/openblack/bw1-decomp/blob/main/docs/splits.md) · [build workflow](https://github.com/openblack/bw1-decomp/blob/main/docs/getting_started.md) | PE section ranges per translation unit, a single symbol map, source/object comparison | The examples illustrate the workflow. This project has its own PE target and build inputs. |
| [OpenPopTB-MacOS Direct3D notes](https://github.com/iagodemacedo/OpenPopTB-MacOS/blob/1b1c58ef33e0e45b502ec8f09301617e1098d51f/re/d3d_usage.md) · [function inventory](https://github.com/iagodemacedo/OpenPopTB-MacOS/blob/1b1c58ef33e0e45b502ec8f09301617e1098d51f/re/export_d3d/functions.tsv) | COM call sites, render state, entry-point candidates | Thousands of useful candidates. Confirm every imported entry against the pinned PE and record attribution. |
| [pop3-rev](https://github.com/hrttf111/pop3-rev) | Potential Ghidra types and graphics cross-references | The export header identifies a GOG `D3DPopTB.exe` with the same preferred image base. The exact input hash and reuse terms are unresolved. |
| Sibling `rust-poptb`, checked at `3ce4cacba66979e848bbd56f40b82bd383afe3c3`, with local changes | `docs/original-engine.md`, `crates/pop-oracle/src/layout.rs`, and `crates/pop-oracle/scenarios/` | The oracle's executable SHA-256 is identical to this project's. Use Drydock traces as the behavioral measurement and the Rust engine as a separate interpretation. |
| Sibling `theseus`, checked at `e9c4972484ef47b3137100d568e77aa08178cd73` | `out/populous-d3d/translate.sh`, entry seeds and renderer bring-up notes | The local extracted Direct3D executable matched the target SHA-256. Generated code is local analysis output. |
| [Populous Wiki](https://wiki.popre.net/Dat_Format) · [constants](https://wiki.popre.net/Constant) | Asset and script naming | Check each against the reference version. |
| Supplied PS1 prototype scratchpad | Original function and filename leads | The sampled prototype is pinned in the [PS1 cross-check](../research/ps1-crosscheck.md). By design, this project tracks observations and keeps the scratchpad, prototypes, and raw listings external. |

Public modified source trees with uncertain authorization or version correspondence are outside the evidence baseline.

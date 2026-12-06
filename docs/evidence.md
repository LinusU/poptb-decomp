# Evidence and source layout

The target manifest pins one PE. The canonical address in project tables is its **RVA**, written as an eight-digit hexadecimal number. Add `0x00400000` for the preferred Windows virtual address. A file offset is a third coordinate system. Use PE section headers to translate and state the coordinate system whenever reporting an address.

## Tables

- `symbols.csv` tracks individual functions, interior instructions, globals, and vtables. A debugger breakpoint inside a call site is an instruction entry. Keep one row per RVA and use a descriptive label until a historical name is independently supported.
- `splits.csv` records reviewed, half-open ranges `[start_rva, end_rva)`, one contribution per row. Distinguish sections by PE section name plus an occurrence suffix for duplicate names, such as `CSEG#1` and `CSEG#2`. A translation unit can have several ranges or appear in several sections. The intentionally empty initial file reflects the lack of verified PC translation-unit boundaries.
- `evidence.json` indexes stable evidence identifiers. Record explanatory notes under `research/`. Keep PS1 addresses in PS1 evidence files.
- `tasks.json` coordinates owners, dependencies and targeted review. A function task uses a unique canonical `function_rva`. A task's state tracks its acceptance criteria. Comparison results are recorded separately. Use `queued`, `ready`, `claimed`, `review`, `blocked`, and `done`. A ready or active task requires completed dependencies. Record acceptance evidence before marking a task done. Blocked work should record the missing evidence and how to unblock it.

## Restoring a historical name or file boundary

1. Pin both binary identities. Start from a diagnostic, debug record, or other original text. Establish where it is referenced in the binary that actually contains it.
2. Compare caller role, call neighbors, branch patterns, constants, field usage, and observable effects across builds. Inventory neighboring routines even when the name of only one function is known. A compiler, architecture or platform change can reorder or inline code.
3. Treat each proposed PC filename as a hypothesis. Look for an independent PC source record if available. Otherwise, triangulate with contiguous code clusters, data/COMDAT contributions, local statics, padding, and neighboring references. Keep alternative boundaries in the evidence notes.
4. Ask a second agent to reproduce the mapping before changing the split map. Record why a transfer is reliable and what would disprove it. Exact source spelling and object membership require stronger evidence than a behavioral match.

A behavioral match compares outputs, state changes or calls on fixed inputs. A normalized function match compares instructions with explicitly documented address/relocation substitutions. Raw equality compares every byte, including PE headers, imports, data, resources and relocations. The checks are independent and each report names which one it performed.

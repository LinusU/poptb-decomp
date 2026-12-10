# Data-section code pointer census

Machine-generated census in [`data-section-code-pointers.json`](data-section-code-pointers.json): every dword in `.data`, `.rdata`, and `DSEG` whose value points into a code section (`.text` or `CSEG`), keyed by target RVA with referencing data RVA values.

Summary at generation time:

- **1662 distinct code addresses** referenced from data sections.
- 1039 are 16-aligned; 58 more are directly preceded by `int3`/`ret`; 565 are unaligned unpadded — consistent with jump-table case targets, EH cleanup fragments (see [the tail-fragment negative result](tail-fragment-negative-result.md)), and computed-branch destinations rather than function entries.
- 699 referenced entries were aligned or padding-preceded **and not yet covered** by reconstruction evidence at scan time — a well-evidenced candidate queue, far stronger than byte-shape scanning because each has at least one concrete data reference (handler tables, vtables, callback records).

Caveats: alignment alone does not prove functionhood (jump tables sometimes target aligned code); conversely some true entries (e.g. statically referenced thunks) may be unaligned. Use as evidence input, not proof. Regenerate with the inline scan documented in the session history when coverage changes substantially.

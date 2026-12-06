# PlayStation prototype cross-check

Sampled input is the supplied scratchpad's `extract/PSX.EXE`, SHA-256 `d749b539414a7afbbc54e988182903439109a23ed1bee7c3473dd447d5f59815`. Its PS-X EXE load address is `0x80010000`. The identifiers below were checked in the executable itself. The text dumps provided the initial search terms.

## Strongest lead

The PS1 diagnostic at VA `0x800e2fb0` names `process_a_single_game_packet` in `IO.cpp`. A 432-byte stack frame identifies the enclosing PS1 routine at `0x8008b8e0`. It reads the opcode from offset `0x0c` of its second argument and selects a jump-table entry. The diagnostic is in the default branch. The caller at `0x800548cc` populates offset `0x0c` and the two words at offsets `0x04` and `0x08` before passing the packet.

On PC, the loop at VA `0x0043e890` walks four player records and advances its packet pointer by 15 bytes. Its call at `0x0043e8bd` goes to `0x0043e8e0`. That callee also reads the opcode at offset `0x0c` of its second argument and uses a compact lookup table and jump table. The name and filename do not occur as ASCII or UTF-16LE in the PC image.

| Evidence | PS1 | PC |
|---|---|---|
| Entry VA | `0x8008b8e0` | `0x0043e8e0` |
| Opcode read | `0x8008b918`, byte at argument 2 plus `0x0c` | `0x0043e90b`, same field |
| Jump-table decoding | Index `opcode - 1` into `0x800e3128` | Index `opcode - 0x0c` into the byte table at `0x004423f0`, then use the selected entry at `0x004422c0` |
| Opcode `0x2c` | Case `0x8008b960` writes `0x023cece7` to `0x800e9528` | Case `0x0043f1c7` writes the same value to the known RNG state at `0x0089d178` |

The calling convention's argument role, opcode offset, and a shared case with a distinctive side effect support the PC name transfer. Other cases differ. For example, PS1 opcode `0x6e` selects the default branch while the PC dispatches a spell command. This is a correspondence between routines, with separate implementations. The candidate name awaits independent review. The PS1 filename does not establish a PC translation-unit boundary.

## Shared data anchors

These exact path strings occur in both binaries. The PC instruction addresses are references to the identified string, not function starts.

| Asset identifier | PS1 string VA | PC string VA | Example PC code reference |
|---|---:|---:|---:|
| `LEVLSPC2.DAT` | `0x800e3558` | `0x005a1e50` | `0x00486375` |
| `OBJECTIV.DAT` | `0x800e3568` | `0x005a1e60` | `0x00486475` |
| `data/MWSEARCH.DAT` | `0x800e493c` | `0x005ca880` | `0x0049a5fd` |
| `objects/objs0-%d.dat` | `0x800e3698` | `0x00599880` | `0x0040c707` |
| `objects/shapes.dat` | `0x800e36c4` | `0x005a65f0` | `0x0040c894` |

These anchors help locate corresponding loaders and call neighborhoods. Establish PS1 code references to those paths and nearby source diagnostics before inferring PC object boundaries.

## Other PS1 name leads

The prototype contains `FXGetEntry` at VA `0x800e11dc`, `FXLightGetEntry` at `0x800e1294`, `ChunkLoad` at `0x800e140c`, and `StreamLoad` at `0x800e1418`. These tokens are absent in the PC image under the same ASCII and UTF-16LE search. Establish PS1 code references and behavior before assigning them to PC routines.

## Observed PS1 source paths

The paths below are embedded ASCII. A case-insensitive ASCII and UTF-16LE basename search returned no occurrences in the pinned PC executable. Candidate PC links are leads for further study.

| PS1 path | PS1 string VA | PC lead |
|---|---:|---|
| `source/BUILDING.cpp` | `0x800e19dc` | Building update at `0x00403280` |
| `source/CMDBUILD.cpp` | `0x800e1a6c` | Compare building command handlers |
| `source/COMMANDS.cpp` | `0x800e1d70` | Compare command and order handling beyond the packet dispatcher |
| `source/CPSEARCH.cpp` | `0x800e23c8` | Unmapped |
| `source/FIGHT2.cpp` | `0x800e2ea0` | Unmapped |
| `source/LEVEL.cpp` | `0x800e3520` | Follow the shared level-table and objective paths |
| `source/MOVE.cpp` | `0x800e35e8` | Compare the movement update around `0x004e6d00` |
| `source/PEOPLE.cpp` | `0x800e370c` | Person update at `0x004d32b0` |
| `source/SCENERY.cpp` | `0x800e3a90` | Scenery update at `0x004a6480` |
| `source/THINGS.cpp` | `0x800e46b8` | Type dispatcher at `0x004ed700` |
| `source/UTILS.cpp` | `0x800e4950` | Unmapped |
| `source/VEHICLES.cpp` | `0x800e4964` | Vehicle update at `0x00463780` |
| `source/WSEARCH.cpp` | `0x800e49ec` | Follow the shared wood-search path |
| `IO.cpp` | `0x800e2ff6` | Strong single-packet function candidate above |

Platform SDK strings such as `bios.c`, `intr.c`, and `sys.c` were excluded from the Bullfrog filename list. The initial PC split map remains empty while these assignments are investigated.

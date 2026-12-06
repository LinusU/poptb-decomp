# PlayStation prototype cross-check

Sampled input is the supplied scratchpad's `extract/PSX.EXE`, SHA-256 `d749b539414a7afbbc54e988182903439109a23ed1bee7c3473dd447d5f59815`. Its PS-X EXE load address is `0x80010000`. The identifiers below were checked in the executable itself. The text dumps provided the initial search terms.

## Strongest lead

The PS1 diagnostic at VA `0x800e2fb0` identifies `process_a_single_game_packet` and `IO.cpp`. A MIPS address-load pair at `0x8008c30c` and `0x8008c314` constructs that string's address in `a0`. The enclosing PS1 routine start and complete switch correspondence remain open.

On PC, the loop at VA `0x0043e890` walks four player records and advances its packet pointer by 15 bytes. Its call at `0x0043e8bd` goes to `0x0043e8e0`. That callee reads the packet opcode at offset `0x0c` and uses a compact lookup table and jump table. This makes `0x0043e8e0` a strong candidate for the equivalent function. The PS1 function name and filename do not occur as ASCII or UTF-16LE in the PC image. Compare the PS1 enclosing routine and several corresponding cases before promoting the PC name. The PC file assignment remains provisional even if the function name is confirmed.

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

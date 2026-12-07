# Entity setup/teardown (`0x000bce30`)

Status: **byte-exact** — 178/178 bytes verified raw in the joint `bd820` harness
(1634/1634 across seven functions). Evidence:
[entity-setup-byteexact-report.json](entity-setup-byteexact-report.json),
diagnostic source [entity-setup-diagnostic.c](entity-setup-diagnostic.c).

## Shape

`EntitySetup(void)` branches on the display-mode array element 2 bit 1
(inverse of the `EntityResources` mode argument):

- display bit **clear**: allocate + fill the entity tables (same sizes
  0x80000/0x28000 and same fill loops as `EntityResources` mode 1);
- display bit **set**: free both tables if flags bit 4 set.

The probe needed one declaration-order permutation (`LONG n` before `BYTE *p`)
to reproduce the first loop's ecx-pointer/eax-counter allocation — third
confirmation of the declaration-order lever. No mode argument exists; the
display byte test is the first instruction.

## Neighbors

- `0x000bce20`: a lone `ret` — a one-byte empty function or padding-isolated
  thunk; not yet attributed.
- `0x000bcd??`–`0x000bce14`: MSVC C++ exception/unwind thunks referencing
  `0x9bcd98` with destructor jump target `0x00411620` — evidence the `res`
  resource handles are a global C++ object with a destructor, and that parts
  of this module are compiled C++ (consistent with MSVC 4.2 mixed output).
  These frames are compiler-generated and should come free from matching C++
  source rather than needing reconstruction.

# Resource handles are C++ objects (static-init evidence)

Status: characterized from constructor/unwind frames; no reconstruction yet.

## Evidence

The `res` resource handles modeled in the resource module are global C++
objects with vtables:

- `0x000bcd60`–`0x000bcdbb` and `0x000bcca0`–`0x000bcffb`: static-init
  constructor frames for the objects at `0x9bcd98` and `0x9bcfb0`. Both store
  base vtable `0x58f0c0`, zero members at `+4`/`+8`, then store derived vtable
  `0x58f640` — the classic MSVC base-then-derived constructor pattern.
- Destructor frames jump to `0x00411620` with `ecx` = object address (`this` —
  thiscall destructor), registered through the unwind/atexit machinery at
  `0x0055b7f0`/`0x0055bbc0` with `FuncInfo`-style records at `0x5957xx`.
- Both objects therefore share one class: a resource-archive handle, at least
  12 bytes (vtable + two zeroed dword members), derived from a base class with
  vtable `0x58f0c0`.

## Implications

- This module's original source is **C++, not C** — the resource functions
  already byte-exact (`ResourceInit` etc.) call methods on these objects;
  e.g. `CloseRes_5274f0`/`Read_527380` may be member functions.
- The constructor/destructor/unwind frames are compiler-generated static-init
  scaffolding: with matching class definitions in C++ source, MSVC 4.2 emits
  them automatically. They should be verified byte-exact through matching C++
  rather than hand-reconstructed.
- The vtables at `0x58f0c0`/`0x58f640` in `.rdata` pin down the virtual
  function count and order — the next evidence needed for the class layout.
- `0x000bce20` (lone `ret`) and the table-scanning function ending at
  `0x000bcc97` immediately precede the init machinery — the latter iterates
  word entries through a pointer table at `0x890390`, calling `0x004ef180`
  per accepted entry, and is ordinary user code worth probing.

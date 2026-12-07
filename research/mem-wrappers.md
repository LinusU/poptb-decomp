# Memory allocation wrappers (`0x000526630`, `0x000526650`)

Status: **byte-exact** — 21/21 and 14/14 bytes verified raw in one diagnostic.
Evidence: [mem-wrappers-byteexact-report.json](mem-wrappers-byteexact-report.json),
diagnostic source [mem-wrappers-diagnostic.c](mem-wrappers-diagnostic.c).

## Shape

```
void *MemAlloc(long size)
{
    if (size == 0)
        return 0;
    return malloc(size);      // CRT malloc at 0x0055c210
}

void MemFree(void *p)
{
    free(p);                  // CRT free at 0x0055bdd0
}
```

Thin game-level wrappers used throughout the terrain resource module.
`MemAlloc` adds a zero-size guard the CRT lacks; `MemFree` is a bare passthrough.

## Harness note

- In the original CRT layout **`free` precedes `malloc`** (`0x55bdd0` vs
  `0x55c210`, gap `0x440`) — stub ordering in the diagnostic had to be swapped.
- The MSVC 4.2 linker does **not** reliably preserve source order of functions
  within a single object file (interleaving was observed); fillers and stubs
  must be placed in **separate objects** ordered on the LINK command line,
  which is order-preserving. This is a correction to the earlier chained-filler
  practice of co-locating fillers and stubs in one object.

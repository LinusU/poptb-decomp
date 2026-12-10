# Deleting destructors, wave 2 (11 copies)

Status: **raw byte-exact**, 330/330 bytes across eleven byte-identical-shaped scalar-deleting-destructor members.

| rva | rva | rva |
|---|---|---|
| `0x0012e100` | `0x0014e210` | `0x0014e330` |
| `0x001551e0` | `0x00155860` | `0x00156130` |
| `0x00156390` | `0x00156b90` | `0x00158e20` |
| `0x00159830` | `0x0016cee0` | |

Shape: `push esi; mov esi,ecx; call destroy; test byte [esp+8],1; jz; push esi; call free; add esp,4; mov eax,esi; pop esi; ret 4` — the classic MSVC scalar deleting destructor layout, reproduced in ordinary C++ as a thiscall member taking a flags argument: invoke the destruction operation, and when bit 0 of the flags is set, free `this` through the cdecl deallocation target; return `this` either way.

Notable geometry result: in ten of the eleven copies the first call displacement is exactly `+0x18`, placing the destruction body at the **next aligned function immediately following** its own deleting destructor — corroborated independently by the converged harness fillers (2 bytes of padding in each case). The exception `0x00156b90` (`+0x128`) and the backward deallocation target of `0x0016cee0` also converged exactly. The eleven copies share one shape but each pair of target displacements is distinct — eleven independent destructor/deallocator pairs in the reference layout.

Reconstruction notes: ordinary C++ in [`deleting_destructors_wave2.cpp`](../src/reconstructed/deleting_destructors_wave2.cpp); no assembly. See [the range manifest](deleting-destructors-wave2-ranges.json) and [the strict report](deleting-destructors-wave2-byteexact-report.json). Historical naming and ownership remain unverified.

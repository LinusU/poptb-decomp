# SampleTerrainHeight (`FUNC-0004E940`)

Status: characterization advanced; no byte-exact candidate yet. Do not count this function as matched. The semantic reconstruction is now tracked in [`src/reconstructed/terrain_height.c`](../src/reconstructed/terrain_height.c).

## Reference evidence

The pinned GOG Direct3D executable contains a 509-byte contiguous function at RVA `0x0004e940` (VA `0x0044e940` through `0x0044eb3c`). It is called immediately by the preceding object-aware terrain-height function at VA `0x0044e878`. The local untrusted reverse-engineering database names the leaf `calc_point_height`; the Script 3 public documentation independently suggests the historical-style names `point_altitude_with_objects` for the caller and `point_altitude` for the leaf. Treat those names as unproven until corroborated by PC evidence.

Observed parameter use:

- `word ptr [esp + 4]` is the packed x coordinate and `word ptr [esp + 8]` the packed y coordinate at entry. The caller at `0x0044e860` passes two words on the stack and removes both with `add esp, 8` after the call.
- The result is returned in `ax`; upper bits of `eax` are not meaningful at the leaf exit.
- The map-element record is 16 bytes. In the leaf, element byte 0 is tested for bit 0 and the signed height halfword is at byte 4.
- The base element pointer is formed as `4 * cell_index + 0x8a03e4`; the factor of four is the index scaling used before applying the 16-byte record offsets.

## Reconstructed semantics

The function bilinearly interpolates terrain height inside one map cell. The cell coordinate is the high byte of each packed input coordinate. The in-cell fractions are `(coord & 0x1fe) >> 1`, in the range 0 through 255. Map element bit 0 selects the diagonal orientation. Each triangular half uses the three applicable corner heights and one of the four triangular interpolation formulas. Each branch first tests whether the three participating corner heights are equal and returns the constant height directly.

The corner accesses in the ordinary interior path are:

- current element height at byte offset 4
- east neighbor at element offset `+1`
- south neighbor at element offset `+128`
- southeast neighbor at element offset `+129`

At the map-edge cell boundary (`x` or `y` low byte equal to `0xfe` after masking) the function instead recomputes wrapped cell indices through byte-wise updates of the packed cell coordinate and reads the corresponding height halfwords.

## Compilation probe status

The pinned MSVC 4.2 `/O2 /MT` compilation of the best current semantic reconstruction is in local scratch at `build/revtest/calc_b3prodx.c`. Normalized against the reference with `build/revtest/scorecalc.py`, it produced:

```text
(145, 78, 167, 168, 167)
```

That is, the first 78 normalized instructions match, including the prologue, cell indexing, edge path, element loads, flag test, and first triangle test. The remaining differences are concentrated in comparison operand order, multiplication scheduling, 16-bit versus 32-bit accumulation, and return epilogue scheduling in the interpolation branches.

Useful positive evidence:

- The fast-path pointer form `se = tile + 128; h01 = se[0].height; se = se + 1; h11 = se[0].height; h00 = tile->height; h10 = se[-128].height` reproduces the reference addressing exactly, including the unusual `lea ebp, [ebx + 0x800]; add ebp, 0x10; movsx ebp, [ebp - 0x7fc]` sequence.
- A destructive/interleaved formulation of the triangular interpolation can reproduce the reference multiplication order exactly. In particular, this shape reproduced instructions 123 through 128 of the reference in one scratch variant:

```c
h10 -= h00;
h01 -= h00;
h10 *= xf;
h01 *= yf;
h10 >>= 8;
h01 >>= 8;
h10 += h01;
h10 += h00;
return (short)h10;
```

However, that shape changed earlier register allocation and used 32-bit accumulation, so it is not itself acceptable evidence of the original source.

Negative results preserved for the next pass:

- `short` height locals introduce explicit sign-extension/truncation instructions and do not match.
- `long` versus `int` for the fraction and height intermediates does not affect this function under MSVC 4.2.
- `/G3`, `/G4`, `/G5`, `/G6`, `/Oa`, `/Ow`, `/Ob0`, `/Ob2`, `/Og-`, and `/Oi-` did not improve the best `/O2` output. `/Ox` changed the epilogue/length without improving the match.
- Adding unused declarations or zero initializers to otherwise dead locals was eliminated completely and did not change the instruction stream.
- Reversing equality operand order, using nested equality tests, subtraction equality, bitwise equality formulations, or inverted logical conditions did not control the emitted `cmp` operand order.
- Addition term order and parentheses in the direct interpolation return expressions were canonicalized away.
- Several syntactically different but equivalent fast-path pointer forms produced byte-identical instruction streams, so they do not explain the remaining register-allocation differences.

## MSVC 4.2 function-order sensitivity

A separate probe in this session showed that MSVC 4.2's register allocation for this function can depend on preceding functions in the same translation unit. Two identical copies of the scratch function in one source file compiled differently: the first copy scored `(145, 78, 167, 168, 167)` and the second `(85, 34, 167, 168, 167)`. Reversing their names but not their order produced the same result, so the effect depends on compilation order/state rather than the function name.

Simple padding functions produced a repeating family of allocation modes. For several complex random preceding functions, adding the right number of trivial padding functions restored byte-identical output to the isolated first-function baseline. Thus those experiments did **not** show a context that preserves the matching prefix while independently flipping the remaining branch allocation ties. Translation-unit order remains important for future exact builds, but the remaining mismatch should first be treated as a source-structure problem.

After the object-aware neighbor was reconstructed byte-exactly as a diagnostic, the leaf was also compiled immediately after that neighbor. The neighbor remained **70/70 normalized instructions exact**, but the existing best leaf probe collapsed to about **10–11 positional matches with prefix 1** and grew from 167/168 to about 180 normalized instructions. Inserting zero through nineteen trivial padding functions between the neighbor and leaf, and forty-eight random predecessor variations before the neighbor, did not recover the isolated 78-instruction matching prefix. This is important negative evidence: reproducing the neighbor's bytes is necessary but not sufficient to reproduce the original compiler's post-function allocation state. The synthetic predecessor that makes the neighbor exact is not evidence of the real earlier translation-unit contents.

Scratch evidence is under `build/revtest/`, `build/ordmini/`, `build/copystate/`, and `build/padsmall/`. These are local-only artifacts.

## 2026-12-07 follow-up

The checked-in semantic source was compiled independently with the pinned toolchain:

```sh
cp src/reconstructed/terrain_height.c build/newcalc/terrain_height.c
# Run from build/newcalc so Wibo receives a relative source path.
wibo /path/to/MSVC420/bin/CL.EXE /nologo /c /O2 /MT terrain_height.c
# scorecalc.py is a local diagnostic normalizer, not a raw-equality verifier.
python3 build/revtest/scorecalc.py build/newcalc/terrain_height.obj
```

It reproduces the earlier `(145, 78, 167, 168, 167)` normalized result. A separate survey of every existing local `calc*` object found `build/revtest/calc_a43.obj` at `(151, 78, 168, 168, 168)`; its narrowed `h10` addition is not behaviorally equivalent in general and was not promoted to source. A fresh 71-case survey of third-branch sum order, compound assignment, parenthesization and narrowed temporaries did not beat 145/167 for the stable-prefix formulation. Additional pointer-alias and union-based word-addition experiments also regressed the prefix. The remaining comparison-order differences and the third-branch accumulator choice therefore stay unresolved.

The adjacent object-aware diagnostic was rebuilt-checked in this pass: `compare_image_ranges --require-exact` reports **220/220 raw bytes exact**, candidate SHA-256 `9934f869a5ba0aa35843b690b9953b205bbea2558e78461629275621093665d5`. This remains diagnostic coverage only, as documented in [object-terrain-height.md](object-terrain-height.md).

## Recommended next claim

Do not reopen the byte comparison by making small random edits first. Reconstruct or approximate the preceding object-aware height function (`0x0004e860`) and nearby terrain functions enough to establish the real translation-unit context. Its control-flow characterization is now recorded in [object-terrain-height.md](object-terrain-height.md). In parallel, use the interpolation dataflow above to search source forms that keep the first 78 instructions stable while making `h10`/`h11` the natural accumulation registers. Any claim of equality still requires an unmasked `tools.compare_image_ranges` pass over the full 509-byte interval.

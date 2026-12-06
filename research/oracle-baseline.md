# Drydock behavior baseline

On 2026-12-06, two checkpoint directories were bootstrapped independently with the pinned GOG executable. Each directory ran all three checked-in `rust-poptb` map 84 scenarios. Each pair of resulting JSONL files was byte-identical. This establishes repeatable behavior of the original under this measured setup.

| Scenario | Final turn | JSONL lines including header | Trace SHA-256 |
|---|---:|---:|---|
| Walk | 160 | 162 | `f9b60de3f90d1751ee8d536dcb87147446071d127f356c62c5b4e4a7f3ffe6a2` |
| Build hut | 420 | 422 | `45d586744d9d8d0311267b42caf73c43b53e4495c6138116b7ef2292592afe00` |
| Spawn Blast | 130 | 132 | `f1823f550229a70fc96781fb290c4630ada86aa5ec75b5ea536fffbe7faffbdd` |

Both clean boots produced the same level-select checkpoint, SHA-256 `15dea3e320cf3ce9a2093bc06a315053c7a32b2f329665b3ba82abdf390045a2`. The tested executable hashes were `06605362563f34937f68d650030b19466ccd9ea958cad713d3c6bc59d2b7032d` for `pop-oracle` and `4dcbce98ce7dfe0ee50d15bdfd1b2e6053a442dc7b6571650f89518c7210fe8d` for Drydock. The sibling source trees were at `3ce4cacba66979e848bbd56f40b82bd383afe3c3` and `55d7686c6033897ef62fcc508ed4423d6ce8ffce`, respectively. Those source HEADs identify the checkout context. The binary hashes identify the tools that actually ran.

| Scenario file | Input SHA-256 |
|---|---|
| `walk.jsonl` | `9beb1b5d8b44affd2dd2cd5f2fd7d6ae2f883b617b522e07df4b605f5427f832` |
| `build-hut.jsonl` | `ee1e3f2eedfae90ffe405442e5eaddb9634680eea6f3ce3bc227229669b37c6d` |
| `spawn-blast.jsonl` | `58a45a92ec082899614466486116529785cdd2a8cf5df8b050108ebb3a7b4e32` |

Example, with the paths set to the sibling build and game installation. Repeat with a second fresh cache, then compare the two captures with `cmp`.

```sh
"$POPTB_ORACLE" record --game "$POPTB_GAME" --drydock "$POPTB_DRYDOCK" \
  --cache local/oracle-a/cache --level 84 \
  --commands "$POPTB_SCENARIOS/walk.jsonl" --turns 160 \
  --out local/oracle-a/walk.jsonl
```

The local sandbox terminated Drydock at `open` with signal 4 when first tried. The same pinned tools worked when the emulator ran outside that sandbox. The captures and checkpoints are generated local artifacts.

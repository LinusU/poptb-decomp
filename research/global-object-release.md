# Global object release (1 function, 39 bytes)

Status: **raw byte-exact** for the full range, direct caller evidence.

- `OpF17D0` at `0x000f17d0` (39 bytes) — guarded global-object release: the object at `0x5f0550` member-invoked and freed through the solved `0x15ad50` family inside the positive guard, slot zeroed unconditionally outside it. Mixed geometry note: `0x15ad50` is a forward axis from this low-address probe despite being backward from the high-address teardowns — direction is probe-relative, worth checking against the actual reference positions before choosing the layout. Converged in two iterations.

Reconstruction notes: ordinary C++ in [`global_object_release.cpp`](../src/reconstructed/global_object_release.cpp); no assembly. See [the range manifest](global-object-release-ranges.json) and [the strict report](global-object-release-byteexact-report.json). Historical naming and ownership remain unverified.

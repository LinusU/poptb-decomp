# Startup directories

The [startup source](../src/reconstructed/startup_directories.cpp) and [path helpers](../src/reconstructed/directory_path.cpp) use descriptive names. All three are cdecl with caller cleanup. The names of the path operations are inferred from the callers. File ownership is unresolved.

| Task | End RVA (exclusive) | Evidence |
|---|---|---|
| FUNC-000FFCE0 | 0x000fffd3 | No arguments at 0xa44ca. The 272-byte frame holds a path buffer. The working directory query uses a 128-byte limit. The root and each successive child are processed until a nonzero result sets byte VA 0x89c6f1 to 5. |
| FUNC-00125CA0 | 0x00125cfa | One path pointer at 0xffd01. Checks a 260-byte limit before formatting into VA 0x5e05e8. Appends a backslash only when needed and space permits. |
| FUNC-00125D20 | 0x00125df6 | One path pointer at 0xffd64. Copies to a 260-byte local buffer, checks both separator kinds, preserves a drive root and recurses at 0x125dbd. Returns the result in EAX. |

Format strings at VAs 0x59cd20 and 0x5d6ad4 and child strings at 0x59cd08, 0x5999ec, 0x5d6adc, 0x5ae300 and 0x59cd2c identify SHOTS, SAVE, ATTRIBS, SOUND and LEVELS. The inline switch retains the unused format alternatives. The code assumes well-formed paths, as in the original. It preserves the observed zero return after a successful parent call even if the final creation call returns zero.

MSVC /MT /Gy /TP /O2 initially produced 731 bytes for the startup routine. Converting the predicate to an unsigned byte before widening to a word reproduced the observed 755. A ternary separator choice produced 216 bytes for the recursive routine. Explicit branches with the two searches in the comparison reproduced 214. Reproduce the [1,059-byte comparison](startup-directories-byteexact-report.json) after the [integrated build](../docs/build.md#integrated-comparison-image).

```sh
python3 -m tools.compare_image_ranges original/D3DPopTB.exe --candidate build/mapped/partial.exe --ranges research/startup-directories-ranges.json --require-exact
```

Of 71 distinct direct targets in the startup body [0xa4450, 0xa4924), 46 remain unmapped. This accounts for the registry calls at 0xa4885 and 0xa48a3. The next unmapped call at 0xa44e9 reaches 0x9a940.

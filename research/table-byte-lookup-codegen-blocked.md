# Table byte lookup codegen blocker

Status: investigated, **not reconstructed or committed as matching code**.

The operation at `0x00086330` has three direct callers. It returns a table byte at stride 24, except that index `0x63` returns the byte at absolute address `0x0089a315`.

Readable C++ of the form

```cpp
if(index != 0x63)
 return ((unsigned char *)0x89a059)[index * 24];
return *(unsigned char *)0x89a315;
```

reproduces the comparison direction, branch layout, stride calculation `lea ecx,[eax+2*eax]` / scale-eight byte load, zero extension, and returns. MSVC 4.2 does not reproduce the reference's direct absolute byte load for the special case in this isolated context: it first materializes the constant address in `ecx` and then loads through `ecx`. Using an extern byte symbol produces the desired direct-memory form, but the required absolute address is below the harness candidate image base and cannot be placed as an ordinary linked data symbol. No assembly or nonmatching reconstruction was used.

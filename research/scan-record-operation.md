# Scan record operation (1 function, 46 bytes)

Status: **raw byte-exact** for the range, direct caller evidence.

- `Scan9bdf0` at `0x0009bdf0` (46 bytes) — scans a stride-`0x120` record array until a sentinel byte `0x21`, invoking a char-returning operation on each record and latching the result to false if any invocation fails. Two reusable codegen facts: the long-unexplained dead `mov eax,esi` copy is reproduced exactly by **splitting the argument into a named local before the increment** (`char *q=p; p+=0x120; helper(q)`) — the copy is MSVC's evaluation-order artifact of the argument materialization, not dead source code. And the `test al,al` byte-test of the return confirms the callee's `char` return type — an `int` return demotes the test to dword form (verified negative).

Reconstruction notes: ordinary C++ in [`scan_record_operation.cpp`](../src/reconstructed/scan_record_operation.cpp); no assembly. See [the range manifest](scan-record-operation-ranges.json) and [the strict report](scan-record-operation-byteexact-report.json). Historical naming and ownership remain unverified.

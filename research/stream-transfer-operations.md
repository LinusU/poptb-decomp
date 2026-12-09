# Stream transfer operations

Status: **raw byte-exact**, 146/146 bytes across three functions. Names are descriptive; no historical ownership is claimed.

- `AdjustedObjectWriter::WriteObject` at `0x00177d40`, 63 bytes. Its entry VA is embedded at `.rdata` RVA `0x00194a10`.
- `AdjustedStreamWriter::WriteBuffered` at `0x00178190`, 48 bytes. Its entry VA is embedded at `.rdata` RVA `0x00194b00`.
- `StreamResetObject::ResetStream` at `0x00178230`, 35 bytes. Its entry VA is embedded at `.rdata` RVA `0x00194b2c`.

The first two operations use adjusted object views: their `this` pointers address fields at negative offsets as well as the positive transfer-handle field at `+0x04`. Both cap the requested count at the remaining unsigned range, invoke external transfer slot `0xd0c930`, and update the adjusted cursor. `WriteObject` also marks state bit `0x02` and records the advanced input pointer when the cursor reaches its limit. `WriteBuffered` uses a signed positive test for the capped count even though the range cap comparison is unsigned; the mixed signedness explains the reference's `jb`/`jle` pair. `ResetStream` clears two counters, seeks through external slot `0xd0c92c`, and invokes virtual slot zero on the inner object at `+0x4c`.

The reconstruction is [`stream_transfer_operations.c`](../src/reconstructed/stream_transfer_operations.c), ordinary C++-compiled member source with no assembly. The conditional-expression form `count=count<amount?count:amount` is significant because MSVC 4.2 uses it to select the reference comparison direction and unsigned branch. Rebinding the input pointer before the final store in `WriteObject` is likewise significant: it reproduces the reference's `add edi,eax; mov [esi-4],edi` register allocation.

The pinned MSVC 4.2 `/O2 /MT` candidate was linked without the CRT. The harness's data padding places `dta_58f150` at candidate VA `0x0058f150`, so the external transfer slots resolve to the same absolute memory operands as the reference. The linked map places the three candidate entries at RVAs `0x00001000`, `0x00001040`, and `0x00001070`.

The strict unmasked comparison in [the report](stream-transfer-operations-byteexact-report.json) has zero unmatched bytes. Historical names, exact class ownership, translation-unit membership, and final link order remain unverified.

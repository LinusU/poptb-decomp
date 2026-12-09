# Command notify operations

Status: **raw byte-exact**, 65/65 bytes. Names are descriptive; no historical ownership is claimed.

`NotifyModeCommand` sets global dword `0x5ddc84` to one when its mode argument is `1`, `0x1c`, or `0x39` and its flag argument is nonzero; it always returns one. `NotifyCommandFlag` performs the same global store when its second argument is nonzero and always returns one. Their entry VAs are embedded adjacently at `.data` RVAs `0x001ddc88` and `0x001ddc8c`.

The reconstruction is [`command_notify_operations.c`](../src/reconstructed/command_notify_operations.c), ordinary C with no assembly. As with other direct-global reconstructions, `dta_58f150` is an implementation-layout model rather than a claim that the original source used one array. The strict unmasked comparison in [the report](command-notify-byteexact-report.json) has zero unmatched bytes. Historical names, command meanings, translation-unit membership, and final link order remain unverified.

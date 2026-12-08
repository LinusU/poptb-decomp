# Adjacent object field setters (`0x001775e0`–`0x001775ff`)

Status: **raw byte-exact**, 20/20 bytes across two methods. Names are descriptive; no historical symbol is claimed.

- `SetField34`: 10 bytes at `[0x001775e0,0x001775ea)`
- `SetField38`: 10 bytes at `[0x001775f0,0x001775fa)`

Under the observed thiscall ABI each method accepts one dword argument and stores it at object offset `+0x34` or `+0x38`, then returns with `ret 4`. The exact semantic meanings of these fields remain unverified.

`src/reconstructed/object_field_pair_setters.c` implements both methods as real C++ member functions and is compiled with MSVC 4.2 `/TP /O2 /MT`. No assembly or machine-code stubs are used. In the linked candidate the methods occupy RVAs `0x00001000` and `0x00001010`, preserving the original 16-byte spacing and `int3` padding. The strict raw comparison in [the report](object-field-pair-setters-byteexact-report.json) is exact. Source SHA-256 `edd6bb847a6539d5002d5c193f92b043713ba41dcf2b7fc508f06596346cc27b`; candidate SHA-256 `f4aadc075fbbd1fbda729d34d721b9ffe500a1174df23d14dc54585020b9e7f8`. Exact names, source spelling, translation unit, and final link order remain unverified.

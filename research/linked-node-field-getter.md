# Linked node field getter

Status: **raw byte-exact**, 14/14 bytes. Entry VA `0x00174dc0` is embedded at `.rdata` RVA `0x001942f4`; the name is descriptive. The method returns zero when object field `+0x0c` is null, otherwise dword `+0x1c` of that linked node. The reconstruction is ordinary C++ with no assembly; see the strict zero-difference report. Historical names, ownership, translation-unit membership, and final link order remain unverified.

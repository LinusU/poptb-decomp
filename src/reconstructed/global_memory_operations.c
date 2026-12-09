typedef unsigned char BYTE;
typedef unsigned short WORD;
typedef long LONG;

extern BYTE dta_58f150[];

#define LV(ofs) (*(LONG *)(dta_58f150 + (ofs)))
#define WV(ofs) (*(WORD *)(dta_58f150 + (ofs)))
#define BV(ofs) (dta_58f150[ofs])

void SetA000428110(long v)
{
    LV(0x96aa9e - 0x58f150) = v;
}

void CopyB000429090(void)
{
    LV(0x65adc0 - 0x58f150) = LV(0);
}

void SetB0004290a0(long v)
{
    LV(0x65adc0 - 0x58f150) = v;
}

static void predecc(void)
{
    LV(0x64f470 - 0x58f150) |= 2;
}

void ZeroQuad000410e00(void)
{
    LV(0x5fc9b0 - 0x58f150) = 0;
    LV(0x5fc9b4 - 0x58f150) = 0;
    LV(0x5fc9e0 - 0x58f150) = 0;
    LV(0x5fc9e4 - 0x58f150) = 0;
}

void ClearFlags0004194f0(void)
{
    LV(0x89c661 - 0x58f150) &= 0xfdffffff;
    LV(0x89c661 - 0x58f150) &= 0xfbffffff;
}

long Get00041cdf0(void)
{
    return LV(0x5fe42c - 0x58f150);
}

void InitFlag00041ffd0(void)
{
    LV(0x64f470 - 0x58f150) = 2;
    LV(0x64f474 - 0x58f150) = 0;
    LV(0x64f478 - 0x58f150) = 0;
}

long ConstGetter000429150(void)
{
    return 0x24;
}

void InitWords00042c1a0(void)
{
    WV(0x96aa78 - 0x58f150) = 1;
    WV(0x96aa7a - 0x58f150) = 0;
    BV(0x895ebb - 0x58f150) = 0;
    BV(0x895ebc - 0x58f150) = 0;
}

long Get00042f4d0(void)
{
    return LV(0x59c9bc - 0x58f150);
}

long Get00044b060(void)
{
    return LV(0x684214 - 0x58f150);
}

void ZeroPair00044cf60(void)
{
    LV(0x684208 - 0x58f150) = 0;
    LV(0x68420c - 0x58f150) = 0;
}

void ZeroOne00044cf80(void)
{
    LV(0x684218 - 0x58f150) = 0;
}

long ConstGetter0004527c0(void)
{
    return 0x18;
}

long Invert000459e60(long v)
{
    return 0x3f - v;
}

void InitTimer00045db50(void)
{
    LV(0x749e08 - 0x58f150) = 0x3d8;
}

void ZeroPair000454f40(void)
{
    LV(0x59ce10 - 0x58f150) = 0;
    LV(0x59cdb4 - 0x58f150) = 0;
}

long TableBase00046c2e0(void)
{
    return (long)(dta_58f150 + (0x591698 - 0x58f150));
}

long FixedMul00044a1f0(long v)
{
    return ((long)(short)WV(0x89c6cf - 0x58f150) * v) / 0x10000;
}

long FixedDivX00044a240(long v)
{
    return (v << 16) / (long)(short)WV(0x89c6cf - 0x58f150);
}

long FixedDivY00044a260(long v)
{
    return (v << 16) / (long)(short)WV(0x89c6d1 - 0x58f150);
}

void ClearFlag25000499920(void)
{
    LV(0x895da8 - 0x58f150) &= ~0x2000000;
}

long TestZero000499960(void)
{
    return LV(0x8922e8 - 0x58f150) != 0;
}

long TestBit210004999a0(void)
{
    return LV(0x895da8 - 0x58f150) & 0x200000;
}

void SetBit210004999b0(void)
{
    LV(0x895da8 - 0x58f150) |= 0x200000;
}

void ClearBit210004999c0(void)
{
    LV(0x895da8 - 0x58f150) &= ~0x200000;
}

void ClearBit200004999f0(void)
{
    LV(0x895da8 - 0x58f150) &= ~0x100000;
}

void SetBit20000499a00(void)
{
    LV(0x895da8 - 0x58f150) |= 0x100000;
}

long TestBit19000499a10(void)
{
    return LV(0x895da8 - 0x58f150) & 0x80000;
}

void SetBit19000499a20(void)
{
    LV(0x895da8 - 0x58f150) |= 0x80000;
}

void ClearBit19000499a30(void)
{
    LV(0x895da8 - 0x58f150) &= ~0x80000;
}

long TestBit18000499a40(void)
{
    return LV(0x895da8 - 0x58f150) & 0x40000;
}

void SetBit18000499a50(void)
{
    LV(0x895da8 - 0x58f150) |= 0x40000;
}

void ClearBit18000499a60(void)
{
    LV(0x895da8 - 0x58f150) &= ~0x40000;
}

long TestBit17000499a70(void)
{
    return LV(0x895da8 - 0x58f150) & 0x20000;
}

void SetBit17000499a80(void)
{
    LV(0x895da8 - 0x58f150) |= 0x20000;
}

void ClearBit17000499a90(void)
{
    LV(0x895da8 - 0x58f150) &= ~0x20000;
}

void OrMember000499aa0(long p)
{
    *(BYTE *)((BYTE *)p + 0x7f) |= 2;
}

void ZeroTriple00047ac10(void)
{
    BYTE *p = dta_58f150 + (0x89798d - 0x58f150);
    *(LONG *)p = 0;
    *(LONG *)(p + 4) = 0;
    *(WORD *)(p + 8) = 0;
}

void ZeroOne00047e280(void)
{
    LV(0x985968 - 0x58f150) = 0;
}

void ZeroOne00047e290(void)
{
    LV(0x985900 - 0x58f150) = 0;
}

long IndexedBase00042f4e0(void)
{
    return (LV(0x59c9bc - 0x58f150) << 4) + (long)(dta_58f150 + (0x683a70 - 0x58f150));
}

long TestMember000499ab0(long p)
{
    return *(BYTE *)((BYTE *)p + 0x7f) & 2;
}

void OrByte00049cf90(char v)
{
    BV(0x96ead4 - 0x58f150) |= v;
}

void OrMember9c00040bae0(long p)
{
    *(BYTE *)((BYTE *)p + 0x9c) |= 0x10;
}

void StoreMember3000040fdd0(long p)
{
    *(LONG *)((BYTE *)p + 0x30) = 0;
}

void AddMember95500041a4f0(long p, long v)
{
    *(LONG *)((BYTE *)p + 0x955) += v;
}

void SaveArgs0004a5d20(long a, long b)
{
    LV(0x96a85c - 0x58f150) = a;
    LV(0x96a864 - 0x58f150) = b;
    LV(0x96a860 - 0x58f150) = 3;
}

void AndFlags0004a5ee0(void)
{
    LV(0x96a860 - 0x58f150) &= -3;
}

void InitBytes00049d040(void)
{
    BV(0x5cae80 - 0x58f150) = 0xff;
    BV(0x5cae74 - 0x58f150) = 0;
    BV(0x5cae78 - 0x58f150) = 0;
}

void ZeroQuad00049dad0(void)
{
    LV(0x98db3c - 0x58f150) = 0;
    LV(0x98db38 - 0x58f150) = 0;
    LV(0x98db34 - 0x58f150) = 0;
    LV(0x98db30 - 0x58f150) = 0;
}

void MaskBytes0004a25e0(void)
{
    BYTE m = 0xf7;
    BV(0x5cafa7 - 0x58f150) &= m;
    BV(0x5cafe9 - 0x58f150) &= m;
    BV(0x5cb02b - 0x58f150) &= m;
}

void OrByte300004a2600(void)
{
    BV(0x5cb02b - 0x58f150) |= 8;
}

void OrByte290004a2610(void)
{
    BV(0x5cafe9 - 0x58f150) |= 8;
}

long TestBit200004999d0(void)
{
    return !(LV(0x895da8 - 0x58f150) & 0x100000);
}

long IndexedBase00042f430(long v)
{
    return (v << 8) + (long)(dta_58f150 + (0x682a70 - 0x58f150));
}

long StoreArg000428760(long v)
{
    LV(0x59c28c - 0x58f150) = v;
    return (long)(dta_58f150 + (0x6712d8 - 0x58f150));
}

long Counter0004286e0(void)
{
    long i = LV(0x59c288 - 0x58f150);
    LV(0x59c288 - 0x58f150) = i + 1;
    return (long)(dta_58f150 + (0x679348 - 0x58f150)) + i * 32;
}

void CopySlot00040d620(long p)
{
    LV(0x8957a1 - 0x58f150) = (*(LONG **)((BYTE *)p + 0x2c))[*(LONG *)((BYTE *)p + 0x30)];
}

void CopySlot00040d680(long p)
{
    LV(0x8957a5 - 0x58f150) = (*(LONG **)((BYTE *)p + 0x2c))[*(LONG *)((BYTE *)p + 0x30)];
}

void StoreMemberAddr00040d7c0(long p)
{
    *(LONG *)((BYTE *)p + 0x18) = (long)(dta_58f150 + (0x894acd - 0x58f150));
}

void XorPtr00040fa00(void)
{
    *(LONG *)(*(LONG *)((BYTE *)LV(0x5d9da0 - 0x58f150) + 4)) ^= 0x80;
}

void ZeroWords0004a3940(long p)
{
    *(WORD *)((BYTE *)p + 0x9d) = 0;
    *(WORD *)((BYTE *)p + 0x89) = 0;
}

void OrStride45000431b90(char idx)
{
    *(LONG *)(dta_58f150 + (0x683bb3 - 0x58f150) + (long)idx * 45) |= 2;
}

void SetStride45000430e40(char idx, short w)
{
    BYTE *p = dta_58f150 + (0x683b92 - 0x58f150) + (long)idx * 45;
    *(LONG *)(p + 0x21) |= 0x10;
    *(WORD *)(p + 0x12) = w;
}

void OrStride12000451330(long idx)
{
    BYTE *p = dta_58f150 + (0x5a219d - 0x58f150) + idx * 30;
    *p |= 1;
}

void AndStride12000451350(long idx)
{
    BYTE *p = dta_58f150 + (0x5a219c - 0x58f150) + idx * 30;
    *(WORD *)p &= 0xfeff;
}

long TestStride12000451370(long idx)
{
    BYTE *p = dta_58f150 + (0x5a219c - 0x58f150) + idx * 30;
    return *(WORD *)p & 0x100;
}

void ZeroWordsOr0004a3920(long p)
{
    *(WORD *)((BYTE *)p + 0x9d) = 0;
    *(LONG *)((BYTE *)p + 0xc) |= 0x10;
    *(WORD *)((BYTE *)p + 0x89) = 0;
}

void ZeroByte0004a9c40(void)
{
    BV(0x98e91c - 0x58f150) = 0;
}

void StoreByte0004af630(char v)
{
    BV(0x89bb86 - 0x58f150) = v;
}

void ZeroByte0004b00c0(void)
{
    BV(0x89c6e7 - 0x58f150) = 0;
}

long Get0004b1d50(void)
{
    return LV(0x5cdc50 - 0x58f150);
}

long Get0004b2140(void)
{
    return LV(0x5cdc4c - 0x58f150);
}

long GetPlusC0004b2650(void)
{
    return LV(0xafc2f4 - 0x58f150) + 0xc;
}

long GetPlus5c0004b2660(void)
{
    return LV(0xafc2f4 - 0x58f150) + 0x5c;
}

void SetOne0004c2fb0(void)
{
    LV(0x5d4678 - 0x58f150) = 1;
}

void SetOneArg0004c2fc0(long v)
{
    LV(0x5d4678 - 0x58f150) = 1;
    LV(0x5d467c - 0x58f150) = v;
}

void StoreByte0004c30d0(char v)
{
    BV(0x89ce81 - 0x58f150) = v;
}

void ShiftMember0004c4d20(long p)
{
    *(LONG *)((BYTE *)p + 0x34) = (long)BV(0x895db5 - 0x58f150) << 9;
}

void CopyMember0004c5a00(long p)
{
    *(LONG *)((BYTE *)p + 0x30) = LV(0x5d54c8 - 0x58f150);
}

long ExtractBits0004de740(long p)
{
    return (BYTE)(*(BYTE *)((BYTE *)p + 0xb2) >> 6);
}

void ShiftCopy0004de7f0(long p)
{
    *(BYTE *)((BYTE *)p + 0xb2) = *(BYTE *)((BYTE *)p + 0x2f) << 6;
}

void StoreArgs0004e3590(long a, long b, long c)
{
    LV(0xa0f298 - 0x58f150) = a;
    LV(0xa0f29c - 0x58f150) = b;
    LV(0xa14668 - 0x58f150) = c;
}

void CopyGlobal0004e4580(void)
{
    LV(0xa64bc0 - 0x58f150) = LV(0x5d52fc - 0x58f150);
}

void InitState0004f0de0(void)
{
    LV(0x89c6a1 - 0x58f150) = -1;
    LV(0x8922dc - 0x58f150) = 0;
    LV(0x8922e0 - 0x58f150) = 0;
    LV(0x89c6a5 - 0x58f150) = 0;
}

long IndexedShift0004f20b0(long p, long i)
{
    return (long)*(BYTE *)((BYTE *)p + i * 4 + 0x53f) << 6;
}

void StoreMemberByte0004f24c0(long p, char v)
{
    *(BYTE *)((BYTE *)p + 0xa2) = v;
}

long GetMember0004f25a0(long p)
{
    return *(LONG *)((BYTE *)p + 0x89d);
}

void OrFlag0004f2a50(void)
{
    LV(0x89db05 - 0x58f150) |= 0x200;
}

void OrMember0004f2a60(long p)
{
    *(LONG *)((BYTE *)p + 0x596) |= 0x2000;
}

void AndMember0004f2e20(long p)
{
    *(LONG *)((BYTE *)p + 0x596) &= ~0x400;
}

long GetByteMember0004f3af0(long a, long p)
{
    return *(BYTE *)((BYTE *)p + 0x27);
}

long TestByteMember0004f3b00(long p)
{
    return *(BYTE *)((BYTE *)p + 0x7f) & 1;
}

void OrMemberStore0004f52d0(long p, char v)
{
    *(LONG *)((BYTE *)p + 0x596) |= 0x10;
    *(BYTE *)((BYTE *)p + 0x5b7) = v;
}

void StoreMemberByte0004f52f0(long p, char v)
{
    *(BYTE *)((BYTE *)p + 0x5b8) = v;
}

void StoreMemberWord0004f5d10(long a, long p, short w)
{
    *(WORD *)((BYTE *)p + 0x42) = w;
}

long TestMemberBit0004f6720(long p)
{
    return *(LONG *)((BYTE *)p + 0x14) & 1;
}

long ConstGetter0004f9460(void)
{
    return 0xa0;
}

void ZeroQuad0004fc980(void)
{
    LV(0xa6903c - 0x58f150) = 0;
    LV(0xa69038 - 0x58f150) = 0;
    LV(0xa69034 - 0x58f150) = 0;
    LV(0xa69030 - 0x58f150) = 0;
}

void ZeroPair0004fd7b0(void)
{
    LV(0xa69070 - 0x58f150) = 0;
    LV(0xa69074 - 0x58f150) = 0;
}

void ZeroOne0004fdbb0(void)
{
    LV(0x5d5dd8 - 0x58f150) = 0;
}

void CopyGlobal0004fe260(void)
{
    LV(0xa69058 - 0x58f150) = LV(0x59df0c - 0x58f150);
}

long TestWord280004ff3e0(void)
{
    return (long)*(WORD *)(dta_58f150 + (0x98e908 - 0x58f150)) & 0x28;
}

long TestWord400004ff3f0(void)
{
    return (long)*(WORD *)(dta_58f150 + (0x98e908 - 0x58f150)) & 0x40;
}

long TestWord20004ff420(void)
{
    return (long)*(WORD *)(dta_58f150 + (0x98e908 - 0x58f150)) & 2;
}

long TestHighBit0004ff450(void)
{
    return LV(0x89c661 - 0x58f150) & 0x80000000;
}

void CopyPair0004ffa90(void)
{
    LV(0xa69078 - 0x58f150) = LV(0xa69090 - 0x58f150);
    LV(0xa6907c - 0x58f150) = LV(0xa69094 - 0x58f150);
}

void OrByte000500a20(void)
{
    BV(0x89c6f2 - 0x58f150) |= 1;
}

void StoreMemberImm0005016f0(long p)
{
    *(BYTE *)((BYTE *)p + 0xab) = 8;
}

long StoreArgRet000509460(long v)
{
    LV(0x5d6c04 - 0x58f150) = v;
    return 0;
}

void OrMember7600050c820(long p)
{
    *(LONG *)((BYTE *)p + 0x76) |= 1;
}

void OrMember7600050c830(long p)
{
    *(LONG *)((BYTE *)p + 0x76) |= 2;
}

void StoreMemberImm000518620(long p)
{
    *(BYTE *)((BYTE *)p + 0x31) = 1;
}

long TestByteD0004ff080(void)
{
    return (BYTE)(BV(0x89c6e7 - 0x58f150) - 0xd) < 1;
}

extern BYTE dtb_d05000[];

#define LV2(ofs) (*(LONG *)(dtb_d05000 + (ofs)))
#define BV2(ofs) (dtb_d05000[ofs])

long ConstGetter0005276f0(void)
{
    return 0x62a39;
}

void ZeroQuad000527ba0(void)
{
    LV2(0xd05b04 - 0xd05000) = 0;
    LV2(0xd05b00 - 0xd05000) = 0;
    LV2(0xd05afc - 0xd05000) = 0;
    LV2(0xd05af8 - 0xd05000) = 0;
}

void ZeroQuad000527bd0(void)
{
    LV2(0xd05aec - 0xd05000) = 0;
    LV2(0xd05ae8 - 0xd05000) = 0;
    LV2(0xd05ae4 - 0xd05000) = 0;
    LV2(0xd05ae0 - 0xd05000) = 0;
}

void StoreAddr000527c60(void)
{
    LV2(0xd05b10 - 0xd05000) = (long)(dta_58f150 + (0x5919b0 - 0x58f150));
}

void StoreAddr000527c80(void)
{
    LV2(0xd05b18 - 0xd05000) = (long)(dta_58f150 + (0x5919f0 - 0x58f150));
}

void StoreAddr000527ca0(void)
{
    LV2(0xd05b1c - 0xd05000) = (long)(dta_58f150 + (0x591a30 - 0x58f150));
}

void StoreAddr000527cc0(void)
{
    LV2(0xd05b20 - 0xd05000) = (long)(dta_58f150 + (0x591a70 - 0x58f150));
}

long Get00052a6e0(void)
{
    return LV(0x5e0a64 - 0x58f150);
}

void Set00052a6f0(long v)
{
    LV(0x5e0a64 - 0x58f150) = v;
}

long Get00052a700(void)
{
    return LV(0x5e0a68 - 0x58f150);
}

long Get00052a780(void)
{
    return LV(0x5e0a60 - 0x58f150);
}

void Set00052a790(long v)
{
    LV(0x5e0a60 - 0x58f150) = v;
}

long StoreWordRet00052a7a0(short w)
{
    *(WORD *)(dta_58f150 + (0x5e0a70 - 0x58f150)) = w;
    return 0;
}

long MemberDiff00052c230(long p)
{
    return *(LONG *)((BYTE *)p + 8) - *(LONG *)p;
}

long MemberDiff00052c240(long p)
{
    return *(LONG *)((BYTE *)p + 0xc) - *(LONG *)((BYTE *)p + 4);
}

long GetMember0005470f0(long p)
{
    return *(LONG *)((BYTE *)p + 0x5c);
}

void OrMember680005485d0(long p)
{
    *(LONG *)((BYTE *)p + 0x68) |= 0x400;
}

void OrMember680005485e0(long p)
{
    *(LONG *)((BYTE *)p + 0x68) |= 0x1000;
}

void OrMember680005485f0(long p)
{
    *(LONG *)((BYTE *)p + 0x68) |= 0x4000;
}

void OrMember6800054be90(long p)
{
    *(LONG *)((BYTE *)p + 0x68) |= 1;
}

long GetByteIndexed000526a10(long p)
{
    return *(BYTE *)((BYTE *)p + 0xd059d0);
}

long Get000526d10(void)
{
    return LV2(0xd05954 - 0xd05000);
}

long ConstAddr00052e0e0(void)
{
    return (long)(dta_58f150 + (0x591b78 - 0x58f150));
}

long ConstAddr00054e190(void)
{
    return (long)(dta_58f150 + (0x591d88 - 0x58f150));
}

void StorePair00054e170(long p, long a, long b)
{
    *(LONG *)p = a;
    *(LONG *)((BYTE *)p + 4) = b;
}

long ConstAddr000555cd0(void)
{
    return (long)(dta_58f150 + (0x592d00 - 0x58f150));
}

long ConstAddr000556310(void)
{
    return (long)(dta_58f150 + (0x592d70 - 0x58f150));
}

long ConstAddr0005597a0(void)
{
    return (long)(dta_58f150 + (0x593090 - 0x58f150));
}

long ConstAddr000559d40(void)
{
    return (long)(dta_58f150 + (0x5930f0 - 0x58f150));
}

long ConstAddr000559eb0(void)
{
    return (long)(dta_58f150 + (0x593120 - 0x58f150));
}

long ConstAddr00055a170(void)
{
    return (long)(dta_58f150 + (0x593150 - 0x58f150));
}

long BumpRead00055fce0(long p)
{
    LONG *q = *(LONG **)p;
    *(LONG **)p = q + 1;
    return *q;
}

long BumpRead000561780(long p)
{
    LONG *q = *(LONG **)p;
    *(LONG **)p = q + 1;
    return *q;
}

long ConstNeg100056f200(void)
{
    return -1;
}

long ConstNeg100056f210(void)
{
    return -1;
}

short BigEndianRead0005516a0(long p)
{
    return (short)((*(BYTE *)p << 8) + *(BYTE *)((BYTE *)p + 1));
}

void CopySlot00040d6e0(long p)
{
    LV(0x8957a9 - 0x58f150) = (*(LONG **)((BYTE *)p + 0x2c))[*(LONG *)((BYTE *)p + 0x30)];
}

void CopySlot00040d740(long p)
{
    LV(0x8957ad - 0x58f150) = (*(LONG **)((BYTE *)p + 0x2c))[*(LONG *)((BYTE *)p + 0x30)];
}

void CopySlot00040d7a0(long p)
{
    LV(0x8957b1 - 0x58f150) = (*(LONG **)((BYTE *)p + 0x2c))[*(LONG *)((BYTE *)p + 0x30)];
}

long TestMember4000004f2e00(long p)
{
    return !(*(LONG *)((BYTE *)p + 0x596) & 0x400);
}

long TestHighBit0004fee70(void)
{
    return !(LV(0x89c661 - 0x58f150) & 0x80000000);
}

long TestHighBit0004ff400(void)
{
    return !(LV(0x89c669 - 0x58f150) & 0x80000000);
}

long TestBits0004ff4f0(void)
{
    return (LV(0x89c661 - 0x58f150) & 0x6000000) != 0;
}

long GetWordMember0004f21e0(long p)
{
    return *(WORD *)((BYTE *)p + 0xa1d);
}

long GetByteMember0004f2430(long p)
{
    return *(BYTE *)((BYTE *)p + 0xaf);
}

long GetByteMember0004f2480(long p)
{
    return *(BYTE *)((BYTE *)p + 0xaf);
}

long ConstNeg100056f290(void)
{
    return -1;
}

long ConstNeg1000571280(void)
{
    return -1;
}

void StoreArg0005739e0(long v)
{
    LV(0x5e6590 - 0x58f150) = v;
}

long TestByte110004ff0e0(void)
{
    return (BYTE)(BV(0x89c6e7 - 0x58f150) - 0x11) < 1;
}

long TestByte70004ff3c0(void)
{
    return (BYTE)(BV(0x89c6e7 - 0x58f150) - 7) < 1;
}

void ZeroSix000410bd0(void)
{
    LV(0x5f08f4 - 0x58f150) = 0;
    LV(0x5f08f8 - 0x58f150) = 0;
    LV(0x5f08f0 - 0x58f150) = 0;
    LV(0x5f0900 - 0x58f150) = 0;
    LV(0x5f0904 - 0x58f150) = 0;
    LV(0x5f08fc - 0x58f150) = 0;
}

void OrSix000418de0(void)
{
    *(BYTE *)((BYTE *)LV(0x895ec1 - 0x58f150) + 0x654) |= 1;
    *(BYTE *)((BYTE *)LV(0x895ec1 - 0x58f150) + 0x1e2a) |= 1;
    *(BYTE *)((BYTE *)LV(0x895ec1 - 0x58f150) + 0x1e60) |= 1;
    *(BYTE *)((BYTE *)LV(0x895ec1 - 0x58f150) + 0x1e60) |= 1;
    *(BYTE *)((BYTE *)LV(0x895ec1 - 0x58f150) + 0xd14) |= 1;
    *(BYTE *)((BYTE *)LV(0x895ec1 - 0x58f150) + 0xe8e) |= 1;
}

void StoreWords000419a60(char a, short b, short c)
{
    *(WORD *)(dta_58f150 + (0x969e8c - 0x58f150)) = b;
    *(WORD *)(dta_58f150 + (0x969e8e - 0x58f150)) = c;
    BV(0x969e96 - 0x58f150) = a;
    BV(0x969e99 - 0x58f150) = 0;
    BV(0x969e98 - 0x58f150) = 0;
}

void InitDiv00041d410(void)
{
    LV(0x5fe424 - 0x58f150) = 0;
    LV(0x5fe410 - 0x58f150) = 0x100;
    LV(0x5fe400 - 0x58f150) = 0x100;
    LV(0x5fe404 - 0x58f150) = 0;
    LV(0x5fe420 - 0x58f150) = 1;
    LV(0x5fe414 - 0x58f150) = (long)0xffff0000 / LV(0x5fe428 - 0x58f150);
}

void InitMembers00042a070(long p)
{
    *(LONG *)p = 0x4000;
    *(LONG *)((BYTE *)p + 0xc) = 0;
    *(LONG *)((BYTE *)p + 0x18) = 0;
    *(LONG *)((BYTE *)p + 4) = 0;
    *(LONG *)((BYTE *)p + 0x10) = 0x4000;
    *(LONG *)((BYTE *)p + 0x1c) = 0;
    *(LONG *)((BYTE *)p + 8) = 0;
    *(LONG *)((BYTE *)p + 0x14) = 0;
    *(LONG *)((BYTE *)p + 0x20) = 0x4000;
}

void AddWordTriple000401ac0(long s, long d)
{
    *(WORD *)d += *(WORD *)s;
    *(WORD *)((BYTE *)d + 4) += *(WORD *)((BYTE *)s + 2);
    *(WORD *)((BYTE *)d + 2) += *(WORD *)((BYTE *)s + 4);
}

void OrAndMember00040cb90(long p, char v)
{
    WORD w;
    *(BYTE *)((BYTE *)p + 0x70) = v;
    w = *(WORD *)((BYTE *)p + 0x35);
    w |= 0x400;
    *(WORD *)((BYTE *)p + 0x35) = w;
    w &= 0xf7ff;
    *(WORD *)((BYTE *)p + 0x35) = w;
}
#include <memory.h>

void OrIndexedBit000408e30(char bit, long idx)
{
    *(LONG *)(dta_58f150 + (0x96070e - 0x58f150) + idx * 7 * 8) |= 1 << bit;
}

void ZeroMulti00044b100(void)
{
    *(WORD *)(dta_58f150 + (0x68c6a5 - 0x58f150)) = 0;
    LV(0x68c6af - 0x58f150) = 0;
    *(WORD *)(dta_58f150 + (0x68b6a1 - 0x58f150)) = 0;
    BV(0x68c6c0 - 0x58f150) = 0;
    *(WORD *)(dta_58f150 + (0x68c6bb - 0x58f150)) = 0;
    LV(0x68c6a1 - 0x58f150) = 0;
    *(WORD *)(dta_58f150 + (0x68c6bd - 0x58f150)) = 0;
    BV(0x68c6bf - 0x58f150) = 0;
}

void MemsetPair00044ddc0(void)
{
    memset(dta_58f150 + (0x690ae8 - 0x58f150), 0, 0x800);
    memset(dta_58f150 + (0x6906e0 - 0x58f150), 0, 0x400);
    memset(dta_58f150 + (0x68c6d8 - 0x58f150), 0, 0x4000);
    LV(0x6906d8 - 0x58f150) = 0;
}

void MemsetInit000454ea0(void)
{
    LV(0x59ce10 - 0x58f150) = 2;
    LV(0x59cdb4 - 0x58f150) = 0x993080;
    memset(dta_58f150 + (0x6912f0 - 0x58f150), 0, 0x18600);
    LV(0x6a9b08 - 0x58f150) = 0;
    LV(0x6a9b0c - 0x58f150) = 0;
    LV(0x6a9b10 - 0x58f150) = 0;
    LV(0x6a9b14 - 0x58f150) = 0;
    LV(0x6a9b18 - 0x58f150) = 0;
}

void StoreWords0004492f0(short a, short b, short c)
{
    BV(0x969bd7 - 0x58f150) |= 4;
    *(WORD *)(dta_58f150 + (0x969bda - 0x58f150)) = a;
    *(WORD *)(dta_58f150 + (0x969bdc - 0x58f150)) = b;
    *(WORD *)(dta_58f150 + (0x969bde - 0x58f150)) = c;
}

long TestIndexedBit000425110(char bit)
{
    return *(LONG *)(dta_58f150 + (0x96070e - 0x58f150) + (long)(char)BV(0x89c6f0 - 0x58f150) * 56) & (1 << bit);
}

void MemsetTriple00042c1c0(void)
{
    memset(dta_58f150 + (0x64f4a0 - 0x58f150), 0, 0x1f3d);
    memset(dta_58f150 + (0x96aaba - 0x58f150), 0, 0x2000);
    memset(dta_58f150 + (0x96caba - 0x58f150), 0, 0x2000);
    BV(0x89ce5c - 0x58f150) = 0xc8;
    BV(0x89ce5e - 0x58f150) = 0xc8;
    BV(0x89ce5d - 0x58f150) = 0;
    BV(0x89ce5f - 0x58f150) = 0;
}

void StoreMembers00040cc30(long p, short a, short b, char c)
{
    *(WORD *)((BYTE *)p + 0x74) = a;
    *(WORD *)((BYTE *)p + 0x72) = 0;
    *(BYTE *)((BYTE *)p + 0x36) |= 0x10;
    *(WORD *)((BYTE *)p + 0x76) = b;
    *(BYTE *)((BYTE *)p + 0x71) = c;
}

void ReadStrided00041cdc0(void)
{
    long idx = (long)(char)BV(0x89c6f0 - 0x58f150);
    LV(0x5fe42c - 0x58f150) = (long)(short)*(WORD *)(dta_58f150 + (0x89d1fa - 0x58f150) + idx * 3173);
}

long TestStrided00041b4c0(char idx)
{
    BYTE *arr = dta_58f150 + (0x89d1c8 - 0x58f150) + (long)idx * 3173;
    return *(LONG *)(arr + 0x925) + *(LONG *)(arr + 0x929) < 0x50;
}

long ReadNested000432210(char idx)
{
    long v = (long)(char)*(BYTE *)(dta_58f150 + (0x683bb2 - 0x58f150) + (long)idx * 45);
    return (long)(short)*(WORD *)(dta_58f150 + (0x59cb0d - 0x58f150) + v * 28);
}


void StridedOr20000000049a130(void)
{
    long idx = (long)(char)BV(0x89c6f0 - 0x58f150);
    *(LONG *)(dta_58f150 + (0x89db05 - 0x58f150) + idx * 3173) |= 0x200000;
}

void StridedAnd20000000049a160(void)
{
    long idx = (long)(char)BV(0x89c6f0 - 0x58f150);
    *(LONG *)(dta_58f150 + (0x89db05 - 0x58f150) + idx * 3173) &= ~0x200000;
}

long StridedTest20000000049a190(void)
{
    long idx = (long)(char)BV(0x89c6f0 - 0x58f150);
    return *(LONG *)(dta_58f150 + (0x89db05 - 0x58f150) + idx * 3173) & 0x200000;
}

void StridedOr4000000049a1c0(void)
{
    long idx = (long)(char)BV(0x89c6f0 - 0x58f150);
    *(LONG *)(dta_58f150 + (0x89db05 - 0x58f150) + idx * 3173) |= 0x40000;
}

void StridedOr2000000049a1f0(void)
{
    long idx = (long)(char)BV(0x89c6f0 - 0x58f150);
    *(LONG *)(dta_58f150 + (0x89db05 - 0x58f150) + idx * 3173) |= 0x20000;
}

void StridedMaskByte0004a16f0(long p)
{
    long idx = (long)(char)BV(0x89c6f0 - 0x58f150);
    *(BYTE *)((BYTE *)p + 0x2a) = *(LONG *)(dta_58f150 + (0x89db05 - 0x58f150) + idx * 3173) & 0x80;
}

void InitPtrs00049b640(void)
{
    BV(0x89243a - 0x58f150) = 0;
    LV(0x89243f - 0x58f150) = (long)(dta_58f150 + (0x8926c7 - 0x58f150));
    LV(0x89243b - 0x58f150) = (long)(dta_58f150 + (0x892447 - 0x58f150));
    LV(0x892443 - 0x58f150) = (long)(dta_58f150 + (0x892447 - 0x58f150));
}

void MemsetTriple00048c620(void)
{
    memset(dta_58f150 + (0x9669c2 - 0x58f150), 0, 0x100);
    memset(dta_58f150 + (0x969aca - 0x58f150), 0, 0x100);
    memset(dta_58f150 + (0x96cbd2 - 0x58f150), 0, 0x100);
}

void Stride30Add000450e30(long idx, long add)
{
    long v = (long)*(WORD *)(dta_58f150 + (0x5a2192 - 0x58f150) + idx * 30) + add;
    *(WORD *)(dta_58f150 + (0x5a2357 - 0x58f150) + v * 17) &= ~2;
}

void InitRect00040cde0(long p)
{
    long x1 = ((long)(char)BV(0x895dd1 - 0x58f150) << 16) - 2;
    long y1 = ((long)(char)BV(0x895dd2 - 0x58f150) << 16) - 2;
    *(LONG *)p = 0;
    *(LONG *)((BYTE *)p + 8) = x1;
    *(LONG *)((BYTE *)p + 0x10) = x1;
    *(LONG *)((BYTE *)p + 0x14) = y1;
    *(LONG *)((BYTE *)p + 0x1c) = y1;
    *(LONG *)((BYTE *)p + 4) = 0;
    *(LONG *)((BYTE *)p + 0xc) = 0;
    *(LONG *)((BYTE *)p + 0x18) = 0;
}

void CopyBlock0004a2920(void)
{
    BYTE *src = (BYTE *)LV(0x87eff8 - 0x58f150) + 0x1c0;
    BYTE *dst = dta_58f150 + (0x899f8d - 0x58f150);
    BV(0x899f8b - 0x58f150) = 0x10;
    memcpy(dst, src, 0x40);
}

long FixedMulAdd00044a210(long v)
{
    long w = (long)(short)*(WORD *)(dta_58f150 + (0x89c6d1 - 0x58f150));
    return ((long)(short)(w / 2) + w * v) / 0x10000;
}

void StridedByteOp0004386d0(void)
{
    long idx = (long)(char)BV(0x89c6f0 - 0x58f150);
    BYTE *arr = dta_58f150 + (0x89d1c8 - 0x58f150) + idx * 3173;
    long v;
    BV(0x895e9d - 0x58f150) = 0;
    BV(0x895e9c - 0x58f150) = 1;
    v = (long)(char)*(arr + 0x8c0);
    BV(0x895ea0 - 0x58f150) = *(arr + v * 10 + 0x8c1);
}

void IndexedStore00048c650(long p, long i, long v)
{
    long x = (long)(char)*(BYTE *)((BYTE *)p + 0xc22);
    *(LONG *)(dta_58f150 + (0x9607b2 - 0x58f150) + (i + x * 3138) * 4) = v;
}

long zztrail00000000(void)
{
    return 0xdead;
}

void AddMembers000401ac0(long s, long d)
{
    long t = *(WORD *)s;
    *(WORD *)d += t;
    t = *(WORD *)((BYTE *)s + 2);
    *(WORD *)((BYTE *)d + 4) += t;
    t = *(WORD *)((BYTE *)s + 4);
    *(WORD *)((BYTE *)d + 2) += t;
}

long StridedCmp00041b4c0(long idx0)
{
    long idx = (long)(char)idx0;
    BYTE *arr = dta_58f150 + (0x89d1c8 - 0x58f150) + idx * 3173;
    return *(LONG *)(arr + 0x925) + *(LONG *)(arr + 0x929) < 0x50;
}

void ScaleInit00041d410(void)
{
    LV(0x5fe424 - 0x58f150) = 0;
    LV(0x5fe410 - 0x58f150) = 0x100;
    LV(0x5fe400 - 0x58f150) = 0x100;
    LV(0x5fe404 - 0x58f150) = 0;
    LV(0x5fe420 - 0x58f150) = 1;
    LV(0x5fe414 - 0x58f150) = 0xffff0000 / LV(0x5fe428 - 0x58f150);
}

float Cross2d00046dbb0(long a, long b, long c)
{
    return (*(float *)((BYTE *)b + 0xc) - *(float *)((BYTE *)a + 0xc)) * (*(float *)((BYTE *)c + 0x10) - *(float *)((BYTE *)b + 0x10))
         - (*(float *)((BYTE *)b + 0x10) - *(float *)((BYTE *)a + 0x10)) * (*(float *)((BYTE *)c + 0xc) - *(float *)((BYTE *)b + 0xc));
}

void ScaledDivide00049bb20(long v, long div, long num, long out1, long out2)
{
    long t = *(LONG *)(dta_58f150 + (0x5de5e8 - 0x58f150) + ((num << 11) / div) * 4);
    *(LONG *)out1 = (t * v) >> 16;
    *(LONG *)out2 = (t * v) - (((t * v) >> 16) << 16);
}


void MemberAndSeq000462770(long p)
{
    long v = *(LONG *)((BYTE *)p + 0x3e) & ~1;
    *(LONG *)((BYTE *)p + 0x3e) = v;
    v &= ~2;
    *(LONG *)((BYTE *)p + 0x3e) = v;
}

void MemberZeroOr0004a3920(long p)
{
    *(WORD *)((BYTE *)p + 0x9d) = 0;
    *(LONG *)((BYTE *)p + 0xc) |= 0x10;
    *(WORD *)((BYTE *)p + 0x89) = 0;
}

void PairStore0004c2fc0(long v)
{
    LV(0x5d4678 - 0x58f150) = 1;
    LV(0x5d467c - 0x58f150) = v;
}

void WordStoreArg0004f5d10(long a, long b, long c)
{
    *(WORD *)((BYTE *)b + 0x42) = (short)c;
}

long ByteEq0xd0004ff080(void)
{
    return !(unsigned char)(BV(0x89c6e7 - 0x58f150) - 0xd);
}

long ByteEq0x110004ff0e0(void)
{
    return !(unsigned char)(BV(0x89c6e7 - 0x58f150) - 0x11);
}

long ByteEq70004ff3c0(void)
{
    return !(unsigned char)(BV(0x89c6e7 - 0x58f150) - 7);
}

void StructCopy00054de40(long a, long b, long c)
{
    *(LONG *)c = *(LONG *)b;
    *(LONG *)((BYTE *)c + 4) = *(LONG *)((BYTE *)b + 4);
}

long BytePairRead0005516a0(long p)
{
    return ((long)(unsigned char)*(BYTE *)p << 8) + (long)(unsigned char)*((BYTE *)p + 1);
}


long MemberByteNe0004f25e0(long p)
{
    return (unsigned char)(*(BYTE *)((BYTE *)p + 0x2c) - 0x17) != 0;
}

long WordNe20004ff4b0(void)
{
    return (unsigned short)(*(WORD *)(dta_58f150 + (0x89c6c1 - 0x58f150)) - 2) != 0;
}

long WordEq20004ff4d0(void)
{
    return !(unsigned short)(*(WORD *)(dta_58f150 + (0x89c6c1 - 0x58f150)) - 2);
}


void MemberFlagOp00040cb90(long p, long b)
{
    long w;
    *(BYTE *)((BYTE *)p + 0x70) = (char)b;
    w = (long)(short)*(WORD *)((BYTE *)p + 0x35) | 0x400;
    *(WORD *)((BYTE *)p + 0x35) = (short)w;
    w &= ~0x800;
    *(WORD *)((BYTE *)p + 0x35) = (short)w;
}

void MemberXfer00040cc30(long p, long v1, long v2, long v3)
{
    *(WORD *)((BYTE *)p + 0x74) = (short)v1;
    *(WORD *)((BYTE *)p + 0x72) = 0;
    *(BYTE *)((BYTE *)p + 0x36) |= 0x10;
    *(WORD *)((BYTE *)p + 0x76) = (short)v2;
    *(BYTE *)((BYTE *)p + 0x71) = (char)v3;
}

void GlobalTriple000419a60(long b, long w1, long w2)
{
    *(WORD *)(dta_58f150 + (0x969e8c - 0x58f150)) = (short)w1;
    *(WORD *)(dta_58f150 + (0x969e8e - 0x58f150)) = (short)w2;
    BV(0x969e96 - 0x58f150) = (char)b;
    BV(0x969e99 - 0x58f150) = 0;
    BV(0x969e98 - 0x58f150) = 0;
}

void CopyToGlobal0004afac0(long p)
{
    BYTE *d = dta_58f150 + (0x89bbaf - 0x58f150);
    BV(0x89bb87 - 0x58f150) = 1;
    BV(0x89bb81 - 0x58f150) = 3;
    *(LONG *)d = *(LONG *)p;
    *(LONG *)(d + 4) = *(LONG *)((BYTE *)p + 4);
    *(LONG *)(d + 8) = *(LONG *)((BYTE *)p + 8);
    BV(0x89bb88 - 0x58f150) = 0;
    *(LONG *)(d + 0xc) = *(LONG *)((BYTE *)p + 0xc);
}

void StridedSnap0004b47b0(void)
{
    long idx = (long)(char)BV(0x89c6f0 - 0x58f150);
    BYTE *arr = dta_58f150 + (0x89d1c8 - 0x58f150) + idx * 3173;
    LV(0x98f72e - 0x58f150) = 0;
    LV(0x98f732 - 0x58f150) = 0;
    LV(0x98f73a - 0x58f150) = 0;
    LV(0x98f736 - 0x58f150) = 0;
    *(WORD *)(dta_58f150 + (0x98f700 - 0x58f150)) = *(WORD *)(arr + 0x24);
    *(WORD *)(dta_58f150 + (0x98f702 - 0x58f150)) = *(WORD *)(arr + 0x26);
    *(WORD *)(dta_58f150 + (0x98f704 - 0x58f150)) = *(WORD *)(arr + 0x32);
    LV(0x98f6fc - 0x58f150) = (long)(short)*(WORD *)(arr + 0x34) << 3;
}


void StridedBitOr000408e30(long bit, long idx)
{
    *(LONG *)(dta_58f150 + (0x96070e - 0x58f150) + idx * 56) |= 1 << (char)bit;
}

long StridedByteMask0004c2b40(long idx, long sub)
{
    return *(BYTE *)(dta_58f150 + (0x96071e - 0x58f150) + idx * 56 + sub) & 0xf;
}

void IndexedPairRead0004296b0(long base, long out, long idx)
{
    long t = *(LONG *)(*(LONG *)((BYTE *)base + 4) + idx * 4 - 0x80);
    *(LONG *)out = (long)(short)*(WORD *)(t + 4);
    t = *(LONG *)(*(LONG *)((BYTE *)base + 4) + (idx - 0x20) * 4);
    *(LONG *)((BYTE *)out + 4) = (long)(short)*(WORD *)(t + 6);
}

void BytePairInc0004badd0(long v, long out)
{
    unsigned short tmp = (unsigned short)v;
    unsigned short r1, r2;
    tmp &= 0xfefe;
    r1 = (unsigned short)(((tmp & 0xff) + 1) << 8);
    *(WORD *)out = (short)r1;
    r2 = (unsigned short)(((tmp >> 8) + 1) << 8);
    *(WORD *)((BYTE *)out + 2) = (short)r2;
}


void Store000412920(long v)
{
    LV(0x5f13ac - 0x58f150) = v;
}

long StoreRetAddr000428770(long v)
{
    LV(0x59c290 - 0x58f150) = v;
    return (long)(dta_58f150 + (0x65adc8 - 0x58f150));
}

long Get000442f420(void)
{
    return LV(0x59c9b8 - 0x58f150);
}

long Get000444bb70(void)
{
    return LV(0x59cd7c - 0x58f150);
}

void SetOne00044cf70(void)
{
    LV(0x684218 - 0x58f150) = 1;
}

long GetByte0004527f0(void)
{
    return (long)(unsigned char)BV(0x6a9900 - 0x58f150);
}

long Const000455160(void)
{
    return 0x1a;
}

long MemberTest00040bac0(long p)
{
    return (long)(unsigned short)*(WORD *)((BYTE *)p + 0x9c) & 0x10;
}

void StorePair000472c10(long a, long b)
{
    LV(0x75d500 - 0x58f150) = a;
    LV(0x75d504 - 0x58f150) = a + b - 0x46;
}


long Zero000476560(void){ return 0; }
long Zero000480510(void){ return 0; }
long Zero000499900(void){ return 0; }
long Zero0004b25c0(void){ return 0; }
long Zero0004b2690(void){ return 0; }
long Zero0005209f0(void){ return 0; }
long Zero0005648d0(void){ return 0; }
long Zero0005690b0(void){ return 0; }

void ZeroStore00047e270(void)
{
    LV(0x985978 - 0x58f150) = 0;
}

long FlagShift0004998b0(void)
{
    return (LV(0x895da8 - 0x58f150) & 0x4000000) >> 0x1a;
}

void OrByte00049a060(void)
{
    BV(0x68c6c0 - 0x58f150) |= 1;
}

long One0004a9c30(void){ return 1; }
long Two0004f5d20(void){ return 2; }

void Store0004e35b0(long v)
{
    LV(0x5d4884 - 0x58f150) = v;
}

void Store000529730(long v)
{
    LV(0x5e0940 - 0x58f150) = v;
}

long ByteMember0004f2490(long p)
{
    return (long)(unsigned char)*(BYTE *)((BYTE *)p + 0xa2);
}

long MemberTest2000004f2a40(void)
{
    return LV(0x89db05 - 0x58f150) & 0x200;
}

void MemberAnd0004f20f0(long p){ *(LONG *)((BYTE *)p + 0x596) &= ~0x40000; }
void MemberAnd0004f2280(long p){ *(LONG *)((BYTE *)p + 0x596) &= ~0x20000; }
void MemberAnd0004f2a70(long p){ *(LONG *)((BYTE *)p + 0x596) &= ~0x2000; }
void MemberOr0004f2a80(long p){ *(LONG *)((BYTE *)p + 0x596) |= 0x4000; }
void MemberAnd0004f2a90(long p){ *(LONG *)((BYTE *)p + 0x596) &= ~0x4000; }
void MemberOr0004f2aa0(long p){ *(LONG *)((BYTE *)p + 0x596) |= 0x8000; }
void MemberAnd0004f2ab0(long p){ *(LONG *)((BYTE *)p + 0x596) &= ~0x8000; }
void MemberOr0004f2e30(long p){ *(LONG *)((BYTE *)p + 0x596) |= 0x400; }
void MemberAnd0004f52c0(long p){ *(LONG *)((BYTE *)p + 0x596) &= ~0x10; }

void MemberOrByte0004f3b10(long p){ *(BYTE *)((BYTE *)p + 0x7f) |= 1; }

void MemberByteStore0004f3db0(long p, long v)
{
    *(BYTE *)((BYTE *)p + 0x5b2) = (char)v;
}

long MemberTest200004f5270(long p)
{
    return *(LONG *)((BYTE *)p + 0x596) & 0x20;
}

long MemberTest100004f52b0(long p)
{
    return *(LONG *)((BYTE *)p + 0x596) & 0x10;
}

long TestNonzero0004f65d0(void)
{
    return LV(0x89bc76 - 0x58f150) != 0;
}

long Addr000556080(void){ return (long)(dta_58f150 + (0x592d30 - 0x58f150)); }
long Addr000556a10(void){ return (long)(dta_58f150 + (0x592db8 - 0x58f150)); }
long Addr000559990(void){ return (long)(dta_58f150 + (0x5930c0 - 0x58f150)); }

void ZeroTriple000566f90(long p)
{
    *(LONG *)p = 0;
    *(LONG *)((BYTE *)p + 4) = 0;
    *(LONG *)((BYTE *)p + 8) = 0;
}


void MemberOrByte000515690(long a, long p)
{
    *(LONG *)((BYTE *)p + 0x14) |= 0x80000;
    *(BYTE *)((BYTE *)p + 0xb1) = BV(0x5aa508 - 0x58f150);
}

void MemberOrByte0005156f0(long a, long p)
{
    *(LONG *)((BYTE *)p + 0x14) |= 0x8000;
    *(BYTE *)((BYTE *)p + 0xa5) = BV(0x5aa4f8 - 0x58f150);
}

void InitQuad0004ffa60(void)
{
    LV(0xa69090 - 0x58f150) = 0x40;
    LV(0xa69098 - 0x58f150) = 0x240;
    LV(0xa69094 - 0x58f150) = 0x30;
    LV(0xa6909c - 0x58f150) = 0x1b0;
}

void InitQuad0004ffab0(void)
{
    LV(0xa69088 - 0x58f150) = 0x200;
    LV(0xa6908c - 0x58f150) = 0x180;
    LV(0xa69080 - 0x58f150) = 0;
    LV(0xa69084 - 0x58f150) = 0;
}

void InitSix000529610(void)
{
    LV2(0xd05b90 - 0xd05000) = 8;
    LV2(0xd05b94 - 0xd05000) = 1;
    LV2(0xd05b80 - 0xd05000) = 0;
    LV2(0xd05b84 - 0xd05000) = 0;
    LV2(0xd05b88 - 0xd05000) = 0;
    LV2(0xd05b8c - 0xd05000) = 0;
}

void ListInsert00054de40(long a, long b, long c)
{
    *(LONG *)c = *(LONG *)b;
    *(LONG *)((BYTE *)c + 4) = b;
    *(LONG *)(*(LONG *)b + 4) = c;
    *(LONG *)b = c;
}

void MemberTriple0005513b0(long p, long x, long y, long z)
{
    *(LONG *)((BYTE *)p + 0x48) = x;
    *(LONG *)((BYTE *)p + 0x40) = y;
    *(LONG *)((BYTE *)p + 0x44) = z;
}


long MemberTest400000004f20d0(long p)
{
    return *(LONG *)((BYTE *)p + 0x596) & 0x40000;
}

long MemberTest200000004f2260(long p)
{
    return *(LONG *)((BYTE *)p + 0x596) & 0x20000;
}

long GlobalTest10004ff3d0(void)
{
    return (long)(unsigned short)*(WORD *)(dta_58f150 + (0x98e908 - 0x58f150)) & 1;
}

long MemberByteNe0004de700(long p)
{
    return (unsigned char)(*(BYTE *)((BYTE *)p + 0xb2) & 0x3f) != 0;
}

void MemberCopyFlags0004e9e50(long p, long src)
{
    long v = *(LONG *)src;
    long f = *(LONG *)((BYTE *)p + 0xc) | 0x1000;
    *(LONG *)((BYTE *)p + 0x57) = v;
    *(LONG *)((BYTE *)p + 0xc) = f;
    f &= ~0x80;
    *(LONG *)((BYTE *)p + 0xc) = f;
}

void IndexedWords000516b80(long base, long out, long idx)
{
    BYTE *p = (BYTE *)base + idx * 8;
    *(LONG *)out = (long)(unsigned short)*(WORD *)(p - 0xfc);
    *(LONG *)((BYTE *)out + 4) = (long)(unsigned short)*(WORD *)(p - 0xfa);
}

void IndexedWords0005279d0(long base, long out, long idx)
{
    BYTE *p = (BYTE *)base + idx * 8;
    *(LONG *)out = (long)(unsigned short)*(WORD *)(p - 0xfc);
    *(LONG *)((BYTE *)out + 4) = (long)(unsigned short)*(WORD *)(p - 0xfa);
}

void IndexedWords000527a30(long base, long out, long idx)
{
    BYTE *p = (BYTE *)base + idx * 8;
    *(LONG *)out = (long)(unsigned short)*(WORD *)(p - 0xfc);
    *(LONG *)((BYTE *)out + 4) = (long)(unsigned short)*(WORD *)(p - 0xfa);
}


void ZeroTwelve000527c00(void)
{
    long z = 0;
    *(WORD *)(dtb_d05000 + (0xd05b2e - 0xd05000)) = (short)z;
    LV2(0xd05b28 - 0xd05000) = z;
    *(WORD *)(dtb_d05000 + (0xd05b2c - 0xd05000)) = (short)z;
    LV2(0xd05b30 - 0xd05000) = z;
    *(WORD *)(dtb_d05000 + (0xd05b36 - 0xd05000)) = (short)z;
    LV2(0xd05b38 - 0xd05000) = z;
    *(WORD *)(dtb_d05000 + (0xd05b34 - 0xd05000)) = (short)z;
    LV2(0xd05b40 - 0xd05000) = z;
    *(WORD *)(dtb_d05000 + (0xd05b3e - 0xd05000)) = (short)z;
    *(WORD *)(dtb_d05000 + (0xd05b3c - 0xd05000)) = (short)z;
    *(WORD *)(dtb_d05000 + (0xd05b46 - 0xd05000)) = (short)z;
    *(WORD *)(dtb_d05000 + (0xd05b44 - 0xd05000)) = (short)z;
}

void PixelFmt000529650(void)
{
    LV2(0xd05b98 - 0xd05000) = 0x7c00;
    LV2(0xd05b9c - 0xd05000) = 0x3e0;
    LV2(0xd05ba0 - 0xd05000) = 0x1f;
    LV2(0xd05ba8 - 0xd05000) = 0x10;
    LV2(0xd05ba4 - 0xd05000) = 0;
    LV2(0xd05bac - 0xd05000) = 0;
}

void PixelFmt0005296a0(void)
{
    LV2(0xd05b50 - 0xd05000) = 0xff0000;
    LV2(0xd05b54 - 0xd05000) = 0xff00;
    LV2(0xd05b58 - 0xd05000) = 0xff;
    LV2(0xd05b60 - 0xd05000) = 0x18;
    LV2(0xd05b5c - 0xd05000) = 0;
    LV2(0xd05b64 - 0xd05000) = 0;
}

void PixelFmt0005296f0(void)
{
    LV2(0xd05b68 - 0xd05000) = 0xff0000;
    LV2(0xd05b6c - 0xd05000) = 0xff00;
    LV2(0xd05b70 - 0xd05000) = 0xff;
    LV2(0xd05b74 - 0xd05000) = 0xff000000;
    LV2(0xd05b78 - 0xd05000) = 0x20;
    LV2(0xd05b7c - 0xd05000) = 0;
}

void PixelFmt00052a850(void)
{
    LV2(0xd05c18 - 0xd05000) = 0x1f;
    LV2(0xd05c1c - 0xd05000) = 0x3e0;
    LV2(0xd05c20 - 0xd05000) = 0x7c00;
    LV2(0xd05c28 - 0xd05000) = 0x10;
    LV2(0xd05c24 - 0xd05000) = 0;
    LV2(0xd05c2c - 0xd05000) = 0;
}

void PixelFmt00052a8a0(void)
{
    LV2(0xd05c00 - 0xd05000) = 0xff;
    LV2(0xd05c04 - 0xd05000) = 0xff00;
    LV2(0xd05c08 - 0xd05000) = 0xff0000;
    LV2(0xd05c10 - 0xd05000) = 0x18;
    LV2(0xd05c0c - 0xd05000) = 0;
    LV2(0xd05c14 - 0xd05000) = 0;
}


void MemberWordSeq00050bc90(long p, long b, long w1, long w2, long w3, long w4)
{
    *(BYTE *)((BYTE *)p + 0x68) = (char)b;
    *(WORD *)((BYTE *)p + 0x6a) = (short)w1;
    *(WORD *)((BYTE *)p + 0x6e) = (short)w2;
    *(WORD *)((BYTE *)p + 0x70) = (short)w3;
    *(WORD *)((BYTE *)p + 0x72) = (short)w4;
    *(WORD *)((BYTE *)p + 0x6c) = (short)w2;
}

void MemberQuadStore00052c1e0(long p, long a, long b, long c, long d)
{
    *(LONG *)p = a;
    *(LONG *)((BYTE *)p + 4) = b;
    *(LONG *)((BYTE *)p + 8) = c;
    *(LONG *)((BYTE *)p + 0xc) = d;
}

void CopyToGlobal20004afac0(long p)
{
    BYTE *d = dta_58f150 + (0x89bbaf - 0x58f150);
    long v;
    BV(0x89bb87 - 0x58f150) = 1;
    BV(0x89bb81 - 0x58f150) = 3;
    v = *(LONG *)p;
    *(LONG *)d = v;
    v = *(LONG *)((BYTE *)p + 4);
    *(LONG *)(d + 4) = v;
    v = *(LONG *)((BYTE *)p + 8);
    *(LONG *)(d + 8) = v;
    v = *(LONG *)((BYTE *)p + 0xc);
    BV(0x89bb88 - 0x58f150) = 0;
    *(LONG *)(d + 0xc) = v;
}


void callee_48d1f0(void);
void callee_48be30(void);
void callee_49e310(void);

void Thunk00040c910(void)
{
    ((void (*)(void *))callee_48d1f0)(dta_58f150 + (0x5a65f0 - 0x58f150));
}

void Thunk00040eae0(void)
{
    BV(0x89569c - 0x58f150) = 0;
    ((void (*)(long))callee_48be30)(8);
}

void Thunk00040ebb0(void)
{
    ((void (*)(long))callee_48be30)(8);
}

void Thunk00040d590(void)
{
    LV(0x59991c - 0x58f150) = 1;
    ((void (*)(long))callee_49e310)(0);
}


void callee_any(void);

void Wrap3arg00044e850(void)
{
    ((void (*)(long, long, long))callee_any)(0, 0x40, 1);
}

void WrapGlobal00045d8b0(void)
{
    ((void (*)(long))callee_any)(LV(0x749ec0 - 0x58f150));
}

void WrapStore00045b6c0(void)
{
    LV(0x749cdc - 0x58f150) = 0;
    ((void (*)(long))callee_any)(LV(0x749cd8 - 0x58f150));
}

void WrapAddr00047e4f0(void)
{
    ((void (*)(void *))callee_any)(dta_58f150 + (0x985a80 - 0x58f150));
}

void WrapDec00047ed40(long v)
{
    ((void (*)(long))callee_any)(v - 1);
}

void WrapOrFlag0004998c0(void)
{
    ((void (*)(long))callee_any)(1);
    LV(0x895da8 - 0x58f150) |= 0x4000000;
}

void WrapAndFlag0004998e0(void)
{
    ((void (*)(long))callee_any)(0);
    LV(0x895da8 - 0x58f150) &= ~0x4000000;
}

void WrapMember00049da00(long p)
{
    ((void (*)(long))callee_any)(*(LONG *)((BYTE *)p + 0x63));
}

void WrapWordStore000409bb0(long a, long b)
{
    ((void (*)(long))callee_any)(b);
    *(WORD *)((BYTE *)a + 0x85) = (short)0;
}

void WrapPair00040e970(void)
{
    long v = LV(0x749cd8 - 0x58f150);
    LV(0x5d4688 - 0x58f150) = v;
    LV(0x5d468c - 0x58f150) = v;
    BV(0x89569c - 0x58f150) = 1;
    ((void (*)(long))callee_any)(7);
}

void WrapPair00040eac0(void)
{
    long v = LV(0x749cd8 - 0x58f150);
    BV(0x89569c - 0x58f150) = 0;
    LV(0x5d468c - 0x58f150) = v;
    ((void (*)(long))callee_any)(0xa);
}


void ZeroBytesWrap000480e70(void)
{
    long z = 0;
    BV(0x985b56 - 0x58f150) = (char)z;
    BV(0x987a1e - 0x58f150) = (char)z;
    BV(0x988a96 - 0x58f150) = (char)z;
    BV(0x988a76 - 0x58f150) = (char)z;
    BV(0x986bae - 0x58f150) = (char)z;
    BV(0x98c5b6 - 0x58f150) = (char)z;
    ((void (*)(long))callee_any)(4);
}

void WrapTriple00044a030(long p)
{
    long a = (long)(unsigned char)*(BYTE *)((BYTE *)p + 1);
    long w = (long)(unsigned short)*(WORD *)((BYTE *)p + 2);
    ((void (*)(long, long, long))callee_any)(a, w, LV(0x969cf8 - 0x58f150));
}

void WrapTriple0004a41b0(long v)
{
    LV(0x5cd928 - 0x58f150) = 1;
    ((void (*)(void *, long, long))callee_any)(dta_58f150 + (0x98e5c8 - 0x58f150), v, 0x100);
}


void WrapAndFlags0004b26b0(void)
{
    ((void (*)(void))callee_any)();
    LV(0x895da8 - 0x58f150) &= ~0x10;
}

void WrapConst0004c3600(void)
{
    ((void (*)(long))callee_any)(4);
}

void WrapConst0004ff550(void)
{
    ((void (*)(long))callee_any)(4);
}

long WrapBool0004ff430(void)
{
    return !((long (*)(long))callee_any)(2);
}

void WrapFwd000502080(long v)
{
    ((void (*)(long))callee_any)(v);
}

void FloatThunk000509b90(void)
{
    ((void (*)(long, long, long, long))callee_any)(0xf, 0x3f800000, 0x40400000, 0x3f000000);
}

void FloatThunk000509bb0(void)
{
    ((void (*)(long, long, long, long))callee_any)(0x11, 0x3f800000, 0x40a00000, 0x3f800000);
}

void FloatThunk000509bd0(void)
{
    ((void (*)(long, long, long, long))callee_any)(0x16, 0x3f800000, 0x40400000, 0x3f800000);
}

void FloatThunk000509bf0(void)
{
    ((void (*)(long, long, long, long))callee_any)(0xb, 0x3f800000, 0x40800000, 0x3f000000);
}

void WrapFwd30005168c0(long a, long b, long c)
{
    ((void (*)(long, long, long))callee_any)(a, b, c);
}

void WrapFwd30005169e0(long a, long b, long c)
{
    ((void (*)(long, long, long))callee_any)(a, b, c);
}

void WrapFwd3000526280(long a, long b, long c)
{
    ((void (*)(long, long, long))callee_any)(a, b, c);
}

void WrapFwd000526650(long v)
{
    ((void (*)(long))callee_any)(v);
}

void WrapBoolArg0005231c0(long v)
{
    ((void (*)(long))callee_any)((unsigned char)v != 0);
}


void WrapZero3000526ff0(void)
{
    ((void (*)(long, long, long))callee_any)(0, 0, 0);
}

void WrapFwd300052fb70(long a, long b, long c)
{
    ((void (*)(long, long, long))callee_any)(a, b, c);
}

void WrapMix000546e80(long a, long b)
{
    ((void (*)(long, long, long))callee_any)(a, 0, b);
}

void WrapFwd2000546f10(long a, long b)
{
    ((void (*)(long, long))callee_any)(a, b);
}

void WrapFwd200054e6a0(long a, long b, long c)
{
    ((void (*)(long, long))callee_any)(b, c);
}

void WrapFwd100054e6c0(long a, long b)
{
    ((void (*)(long))callee_any)(b);
}

void WrapFwd100055ad50(long v)
{
    ((void (*)(long))callee_any)(v);
}

void WrapConst00055b710(void)
{
    ((void (*)(long))callee_any)(0x19);
}

void WrapMix00055c210(long v)
{
    ((void (*)(long, long))callee_any)(v, LV(0x5e34b4 - 0x58f150));
}


void WrapAndMask00055c7b0(long a, long b)
{
    ((void (*)(long, long))callee_any)(a, b & ~0x80000);
}

void WrapAddr00055d2b0(void)
{
    ((void (*)(void *))callee_any)(dta_58f150 + (0x5e23d0 - 0x58f150));
}

void WrapFwd100055d4d0(long v)
{
    ((void (*)(long))callee_any)(v);
}

void WrapMix00055d5a0(long v)
{
    ((void (*)(long, long, long))callee_any)(v, 1, 0);
}

void WrapConst00055d680(void)
{
    ((void (*)(long))callee_any)(0xd);
}

void WrapConst00055d690(void)
{
    ((void (*)(long))callee_any)(0xd);
}

void WrapConst00055e370(void)
{
    ((void (*)(long))callee_any)(1);
}

long WrapAdd800055e880(void)
{
    return ((long (*)(void))callee_any)() + 8;
}

long WrapAddC00055e890(void)
{
    return ((long (*)(void))callee_any)() + 0xc;
}

void WrapPairConst0005617b0(void)
{
    ((void (*)(long, long))callee_any)(0x10000, 0x30000);
}

void WrapMix000565000(long v)
{
    ((void (*)(long, long, long))callee_any)(v, 0, 4);
}

void WrapConst000565860(void)
{
    ((void (*)(long))callee_any)(0xfd);
}

void WrapConst000566dd0(void)
{
    ((void (*)(long))callee_any)(2);
}

void WrapAddrMix000567240(long a, long b)
{
    ((void (*)(long, long, void *))callee_any)(a, b, dta_58f150 + (0x5e3c60 - 0x58f150));
}

void WrapAddrMix000567260(long a, long b)
{
    ((void (*)(long, long, void *))callee_any)(a, b, dta_58f150 + (0x5e3c78 - 0x58f150));
}


void TwoCall000459ce0(void)
{
    ((void (*)(void *))callee_any)(dta_58f150 + (0x749d30 - 0x58f150));
    ((void (*)(void *))callee_any)(dta_58f150 + (0x749d50 - 0x58f150));
}

void TwoCallCopy00042cea0(void)
{
    ((void (*)(void))callee_any)();
    ((void (*)(void))callee_any)();
    LV(0x5fc9e0 - 0x58f150) = LV(0x749df4 - 0x58f150);
    LV(0x5fc9e4 - 0x58f150) = LV(0x749df8 - 0x58f150);
}


void WrapMemWords000445c20(long p)
{
    long a = (long)(short)*(WORD *)((BYTE *)p + 0x3f);
    long b = (long)(short)*(WORD *)((BYTE *)p + 0x3d);
    ((void (*)(long, long))callee_any)(b, a);
}

void WrapAndMem0004f1b90(long p)
{
    *(LONG *)((BYTE *)p + 0x93d) &= ~0x10000;
    ((void (*)(long))callee_any)(p);
}

void WrapOrByte000508fe0(void)
{
    LV(0x98e908 - 0x58f150) = LV(0x98e908 - 0x58f150) | 0x40;
    ((void (*)(long, long))callee_any)(1, 0);
}

void WrapAddrAnd000525c75(void)
{
    ((void (*)(void *))callee_any)(dta_58f150 + (0x974560 - 0x58f150));
    LV(0x5da074 - 0x58f150) &= ~8;
}

void WrapMemByte0004c2e00(long a, long b)
{
    long c = (long)(char)*(BYTE *)((BYTE *)a + 0x2f);
    ((void (*)(long, long))callee_any)(c, b);
}


void AtexitThunk000526980(void)
{
    ((void (*)(void *))callee_any)((void *)callee_any);
}

void AtexitThunk00052be70(void)
{
    ((void (*)(void *))callee_any)((void *)callee_any);
}


void StoreQuad000419a60(char a, short b, short c)
{
    WV(0x969e8c - 0x58f150) = (short)b;
    WV(0x969e8e - 0x58f150) = (short)c;
    BV(0x969e96 - 0x58f150) = (char)a;
    BV(0x969e99 - 0x58f150) = 0;
    BV(0x969e98 - 0x58f150) = 0;
}

void FlagBytes000419a20(char a)
{
    long z = 0;
    BV(0x969e99 - 0x58f150) = (char)z;
    BV(0x969e98 - 0x58f150) = (char)z;
    BV(0x969e97 - 0x58f150) |= 1;
    WV(0x89c6e3 - 0x58f150) = (short)z;
    BV(0x969e97 - 0x58f150) |= (char)a;
    BV(0x969e94 - 0x58f150) = 1;
    BV(0x969e9c - 0x58f150) = (char)z;
}

void MemOrWord0004f44b0(long p, long q)
{
    *(LONG *)((BYTE *)p + 0x596) |= 0x40;
    *(WORD *)((BYTE *)p + 0x5a6) = WV(0x89b7a5 - 0x58f150);
}

void MemTransfer0004e9e50(long c, long a)
{
    long d = *(LONG *)a;
    long f = *(LONG *)((BYTE *)c + 0xc);
    *(LONG *)((BYTE *)c + 0x57) = d;
    f |= 0x1000;
    *(LONG *)((BYTE *)c + 0xc) = f;
    f &= ~0x80;
    *(LONG *)((BYTE *)c + 0xc) = f;
}

void WordAddCopy000401ac0(short *src, short *dst)
{
    dst[0] += src[0];
    dst[2] += src[1];
    dst[1] += src[2];
}

BYTE *MemberZeroRet0004d1420(char *p)
{
    long z = 0;
    *(WORD *)(p + 0x52e) = (short)z;
    *(p + 0x53a) = (char)z;
    *(LONG *)(p + 0x532) = z;
    *(LONG *)(p + 0x536) = z;
    return (BYTE *)p + 0x532;
}


void CondStore00040fc60(long p)
{
    if (BV(0x89bc61 - 0x58f150) & 1)
        *(LONG *)((BYTE *)p + 0x28) = 1;
    else
        *(LONG *)((BYTE *)p + 0x28) = 0;
}

void CondStore00040fcb0(long p)
{
    if (BV(0x89bc61 - 0x58f150) & 0x40)
        *(LONG *)((BYTE *)p + 0x28) = 1;
    else
        *(LONG *)((BYTE *)p + 0x28) = 0;
}

void CondStore00040fdf0(long p)
{
    if (BV(0x89bc61 - 0x58f150) & 0x80)
        *(LONG *)((BYTE *)p + 0x28) = 1;
    else
        *(LONG *)((BYTE *)p + 0x28) = 0;
}

void CondCopyByte000442ab0(void)
{
    if (BV(0x88f001 - 0x58f150) != 0) {
        char t = BV(0x88f001 - 0x58f150);
        BV(0x88f002 - 0x58f150) = 1;
        BV(0x88f003 - 0x58f150) = 0;
        BV(0x88f000 - 0x58f150) = t;
    }
}

void CounterFill00042c150(void)
{
    long i = 0;
    BYTE *p = dta_58f150 + (0x89ddea - 0x58f150);
    do {
        *p = (char)i;
        p += 0xc65;
        i++;
    } while ((unsigned long)p < (unsigned long)(dta_58f150 + (0x8a0f7e - 0x58f150)));
}

void CondZeroStore000417c00(unsigned short w)
{
    long z = 0;
    LV(0x89c6e3 - 0x58f150) = w;
    if (w != 0) {
        WV(0x969e8c - 0x58f150) = (short)z;
        BV(0x969e96 - 0x58f150) = (char)z;
        WV(0x969e8e - 0x58f150) = (short)z;
        BV(0x969e99 - 0x58f150) = (char)z;
        BV(0x969e98 - 0x58f150) = (char)z;
    }
}

long BitTestRet00040abc0(long c)
{
    long r = 0;
    if (LV(0x96aa86 - 0x58f150) & (1 << (c & 0xff)))
        r = 4;
    return r;
}


void CondByteStore000408d00(long p, char c)
{
    if (c != -1)
        *(BYTE *)((BYTE *)p + 0xaf) = c;
}

void CountdownInit000410b80(void)
{
    long i = 0xf;
    long z;
    do {
        BV(i + 0x5f1254 - 0x58f150) = (char)(i + 0x70);
        BV(i + 0x5f1264 - 0x58f150) = (char)i;
        i--;
    } while (i >= 0);
    z = 0;
    LV(0x5f123c - 0x58f150) = z;
    LV(0x5f1240 - 0x58f150) = z;
    LV(0x5f1374 - 0x58f150) = z;
    LV(0x5f08f4 - 0x58f150) = z;
    LV(0x5f08f8 - 0x58f150) = z;
    LV(0x5f08f0 - 0x58f150) = z;
    LV(0x5f0900 - 0x58f150) = z;
    LV(0x5f0904 - 0x58f150) = z;
    LV(0x5f08fc - 0x58f150) = z;
}


void CondBytePair000442ae0(char a)
{
    if (a == 3)
        BV(0x59dee0 - 0x58f150) = 0;
    BV(0x88f002 - 0x58f150) = a;
}

void CondOrAnd000449060(char a)
{
    if (a != 0)
        BV(0x969bd7 - 0x58f150) |= 0x10;
    else
        BV(0x969bd7 - 0x58f150) &= ~0x10;
}

void CondModeStore000442480(long p)
{
    long z = 0;
    long w = (long)(unsigned short)*(WORD *)((BYTE *)p + 0x24);
    long cur = LV(0x969e8a - 0x58f150);
    if (cur != w) {
        BV(0x969e97 - 0x58f150) &= ~2;
        WV(0x969e8a - 0x58f150) = (short)w;
        BV(0x969e94 - 0x58f150) = (char)z;
    }
}


void ListWalkClear0004f27a0(void)
{
    long p = LV(0x89da49 - 0x58f150);
    while (p != 0) {
        *(BYTE *)((BYTE *)p + 0x7a) &= 0x7f;
        p = *(LONG *)((BYTE *)p + 8);
    }
}

void CountedFlagOr0004c47f0(void)
{
    long i;
    long base;
    long z = 0;
    for (i = 0, base = LV(0x5d9e40 - 0x58f150); i < LV(0x5d9e3c - 0x58f150); i++, base += 8)
        *(LONG *)*(LONG *)((BYTE *)base + 4) |= 3;
    base = LV(0x5d9e40 - 0x58f150);
    *(LONG *)*(LONG *)((BYTE *)base + 4) &= ~3;
    base = LV(0x5d9e40 - 0x58f150);
    *(LONG *)*(LONG *)((BYTE *)base + 0x10c) &= ~3;
    base = LV(0x5d9e40 - 0x58f150);
    *(LONG *)((BYTE *)*(LONG *)((BYTE *)base + 4) + 0xc) = z;
}

void ByteScan0004f4ff0(long p, long c)
{
    long i = 0;
    while (i < 3) {
        if ((long)(unsigned char)*(BYTE *)((BYTE *)p + i) == c) {
            *(BYTE *)((BYTE *)p + i) = 0;
            break;
        }
        i++;
    }
}


long ScanLen00055b680(short *str)
{
    short *p = str;
    while (*p++)
        ;
    return p - str - 1;
}


void SearchIdx00040d5e0(long p)
{
    long i;
    long n;
    *(LONG *)((BYTE *)p + 0x30) = 0;
    n = *(LONG *)((BYTE *)p + 0x28);
    for (i = 0; i < n; i++) {
        if (*(LONG *)(*(LONG *)((BYTE *)p + 0x2c) + i * 4) == LV(0x8957a1 - 0x58f150)) {
            *(LONG *)((BYTE *)p + 0x30) = i;
            break;
        }
    }
}

void SearchIdx00040d6a0(long p)
{
    long i;
    long n;
    *(LONG *)((BYTE *)p + 0x30) = 0;
    n = *(LONG *)((BYTE *)p + 0x28);
    for (i = 0; i < n; i++) {
        if (*(LONG *)(*(LONG *)((BYTE *)p + 0x2c) + i * 4) == LV(0x8957a9 - 0x58f150)) {
            *(LONG *)((BYTE *)p + 0x30) = i;
            break;
        }
    }
}

void SearchIdx00040d700(long p)
{
    long i;
    long n;
    *(LONG *)((BYTE *)p + 0x30) = 0;
    n = *(LONG *)((BYTE *)p + 0x28);
    for (i = 0; i < n; i++) {
        if (*(LONG *)(*(LONG *)((BYTE *)p + 0x2c) + i * 4) == LV(0x8957ad - 0x58f150)) {
            *(LONG *)((BYTE *)p + 0x30) = i;
            break;
        }
    }
}

long SearchGlobal000412930(long v)
{
    long i = 0;
    long arr;
    arr = LV(0x5f13bc - 0x58f150) + 0x28;
    for (; i < LV(0x5f13b8 - 0x58f150); i++) {
        if (*(LONG *)arr == v)
            break;
        arr += 0x34;
    }
    return 0;
}


long ListWalkCount000418d70(long p)
{
    long count = 0;
    long head = *(LONG *)((BYTE *)p + 0x881);
    while (head != 0) {
        if (*(BYTE *)((BYTE *)head + 0x7a) & 0x80)
            count++;
        head = *(LONG *)((BYTE *)head + 8);
    }
    return count;
}

long ScanStride600044c620(long v)
{
    long i = 1;
    long p = 0x684222 - 0x58f150 + (long)dta_58f150;
    while (i <= LV(0x684508 - 0x58f150)) {
        if (*(LONG *)p == v)
            return i;
        p += 6;
        i++;
    }
    return 0;
}


void ListWalkMask0004f2520(long p, long v)
{
    long node = *(LONG *)((BYTE *)p + 0x881);
    while (node != 0) {
        if ((long)(unsigned char)*(BYTE *)((BYTE *)node + 0xaf) == v) {
            *(BYTE *)((BYTE *)node + 0xaf) = 0;
            *(BYTE *)((BYTE *)node + 0x7f) &= ~1;
            *(LONG *)((BYTE *)node + 0x14) &= ~0x2000;
        }
        node = *(LONG *)((BYTE *)node + 8);
    }
}

long ScanPair0004f5020(unsigned char *p)
{
    long i;
    for (i = 0; i < 3; i++) {
        if (p[i] == 6 || p[i] == 0x13)
            return p[i];
    }
    return 0;
}

long ListFind00054de60(long pp, long v)
{
    long node = *(LONG *)pp;
    while (*(LONG *)node != 0) {
        if (node == v)
            return 1;
        node = *(LONG *)node;
    }
    return 0;
}


long ListWalkCount0004f21f0(long p)
{
    long count = 0;
    long head = *(LONG *)((BYTE *)p + 0x881);
    while (head != 0) {
        if (*(BYTE *)((BYTE *)head + 0x2c) == 0x17)
            count++;
        head = *(LONG *)((BYTE *)head + 8);
    }
    return count;
}

long ScanTable0005645c0(long v)
{
    long i = 0;
    long p = (long)(dta_58f150 + (0x5e3590 - 0x58f150));
    do {
        if (*(LONG *)p == v)
            return LV(0x5e3594 - 0x58f150);
        p += 8;
        i++;
    } while ((unsigned long)p < (unsigned long)(dta_58f150 + (0x5e3668 - 0x58f150)));
    return 0;
}

long zztrail200000000(void)
{
    return 0xbeef;
}

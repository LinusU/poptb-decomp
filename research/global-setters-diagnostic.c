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

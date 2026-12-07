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

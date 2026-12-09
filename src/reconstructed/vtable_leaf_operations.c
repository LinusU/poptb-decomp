typedef unsigned char BYTE;

extern BYTE dta_58f150[];

struct InnerObject {
    virtual long V0();
    virtual long V1();
    virtual long V2();
    virtual long V3();
    virtual long Method10();
};

struct OuterLayout {
    unsigned char gap[4];
    InnerObject *inner;
    unsigned char gap2[8];
    long field10;
};

long __fastcall TailInner10(OuterLayout *object,long unused)
{
    return object->inner->Method10();
}

long __fastcall GetObjectField10(OuterLayout *object)
{
    return object->field10;
}

long GetConstantObjectAddress(void)
{
    return (long)(dta_58f150+(0x593120-0x58f150));
}

long __stdcall ReturnZero8(long first,long second)
{
    return 0;
}

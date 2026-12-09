typedef unsigned char BYTE;
typedef unsigned short WORD;
typedef long LONG;

extern BYTE dta_58f150[];
#define DB(address) (*(BYTE *)(dta_58f150+((address)-0x58f150)))
#define DW(address) (*(WORD *)(dta_58f150+((address)-0x58f150)))

void StoreCommandTriple(BYTE first,LONG second,LONG third)
{
    DB(0x969e96)=first;
    DW(0x969e8c)=(WORD)second;
    DW(0x969e8e)=(WORD)third;
    DB(0x969e99)=0;
    DB(0x969e98)=0;
}

long __stdcall IndexedRecordAddress(long index)
{
    return (long)(dta_58f150+(0x98ea30-0x58f150)+index*12);
}

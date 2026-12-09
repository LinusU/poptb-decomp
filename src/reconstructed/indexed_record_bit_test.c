typedef unsigned char BYTE;
typedef unsigned short WORD;

extern BYTE dta_58f150[];
#define WV(address) (*(WORD *)(dta_58f150+((address)-0x58f150)))

long TestIndexedRecordFlag(long index)
{
    return WV(0x5a219c+index*30)&0x100;
}

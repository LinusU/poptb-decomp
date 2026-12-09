typedef unsigned char BYTE;
typedef long LONG;

extern BYTE dta_58f150[];
#define BV(address) (dta_58f150[(address)-0x58f150])

LONG __fastcall DecodeIndexedColor(LONG object,LONG unused,BYTE index)
{
    long scaled;
    BYTE third;

    *(BYTE *)(object+4)=index;
    scaled=(long)index*4;
    *(BYTE *)(object+2)=BV(0xd05528+scaled);
    *(BYTE *)(object+1)=BV(0xd05529+scaled);
    third=BV(0xd0552a+scaled);
    *(BYTE *)(object+3)=0xff;
    *(BYTE *)(object+0)=third;
    return object;
}

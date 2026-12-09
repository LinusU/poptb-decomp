typedef unsigned char BYTE;
typedef long LONG;

extern BYTE dta_58f150[];
#define LV(address) (*(LONG *)(dta_58f150+((address)-0x58f150)))

void InitializeD077Records(void)
{
    long index=0;
    BYTE *record=(BYTE *)LV(0xd077ac);
    do {
        *(LONG *)record=1;
        record[7]=(BYTE)index;
        record[6]=(BYTE)index;
        record+=8;
        index++;
    } while(index<0x100);
    LV(0xd077a8)=0x100;
}

void ConfigureD077Bits(long bits)
{
    LONG value;

    LV(0xd077a0)=bits;
    LV(0xd077b0)=(LONG)(0xffffffffUL>>(0x20-bits));
    value=1<<bits;
    LV(0xd077b8)=value;
    if(bits==0xc) {
        value--;
        LV(0xd077b8)=value;
    }
}

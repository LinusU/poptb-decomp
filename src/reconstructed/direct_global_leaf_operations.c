typedef unsigned char BYTE;
typedef unsigned short WORD;
typedef long LONG;

extern BYTE dta_58f150[];
#define LV(address) (*(LONG *)(dta_58f150+((address)-0x58f150)))
#define WV(address) (*(WORD *)(dta_58f150+((address)-0x58f150)))
#define BV(address) (dta_58f150[(address)-0x58f150])

long ReadSignedWord89ce7a(void)
{
    return (short)WV(0x89ce7a);
}

void SetByte89ce81MinusOne(void)
{
    BV(0x89ce81)=0xff;
}

void ClearDword96a860Bit0(void)
{
    LV(0x96a860)&=~1;
}

void UpdateByteCountdownAndWord(void)
{
    BV(0x895fb0)=0;
    if(BV(0x895fb1)!=0)BV(0x895fb1)--;
    WV(0x98db2c)=0;
}

void ScanStridedRecordBits(void)
{
    long count=0;

    if((BV(0x5a8868)&1)==0){
        BYTE *record=dta_58f150+(0x5a8868-0x58f150);
        do{
            record+=0x12;
            count++;
        }while((*record&1)==0);
    }
    BV(0x895de1)=(BYTE)count;
}

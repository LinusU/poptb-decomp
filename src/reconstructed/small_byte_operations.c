typedef unsigned char BYTE;
extern BYTE dta_58f150[];
#define BB(address) *(BYTE *)(dta_58f150+((address)-0x58f150))
#pragma pack(1)
struct CounterRecord { BYTE pad39[0x39]; BYTE field39; };
#pragma pack()
unsigned char TestPairedByteMode(void)
{
 if(BB(0x88f000)==2 && BB(0x96ead4)!=0) return 1;
 return 0;
}
unsigned long LookupHighNibble(unsigned long index,unsigned long base)
{
 return ((unsigned char *)(base+0x96071e))[index*56]>>4;
}
void IncrementWrappingByte(struct CounterRecord *record)
{
 record->field39++;
 if((signed char)BB(0x5a9f45)<=(long)record->field39) record->field39=0;
}

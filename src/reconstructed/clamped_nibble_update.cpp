typedef unsigned char BYTE;
extern BYTE dta_58f150[];
#define BABS(address) *(BYTE *)(dta_58f150+((address)-0x58f150))
void UpdateClampedLowNibble(long index,long base,long value)
{
 BYTE *target;
 if(value>15)value=15;
 target=(BYTE *)base+index*56+0x96071e;
 *target&=0xf0;
 *target|=(BYTE)value;
}

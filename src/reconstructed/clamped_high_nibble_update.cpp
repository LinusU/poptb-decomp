typedef unsigned char BYTE;
void SetClampedHighNibble(long index,long base,long value)
{
 BYTE *target;
 BYTE nibble;
 if(value>15)value=15;
 target=(BYTE *)base+index*56+0x96071e;
 nibble=(BYTE)value;
 nibble<<=4;
 *target&=0x0f;
 *target|=nibble;
}

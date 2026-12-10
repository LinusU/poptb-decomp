typedef unsigned char BYTE;
void DecrementHighNibble(long index,long base)
{
 long high=0;
 BYTE *target=(BYTE *)base+index*56+0x96071e;
 BYTE highByte;
 high=*target>>4;
 if(high!=0) {
  high--;
  if(high>15)high=15;
  highByte=(BYTE)high;
  highByte<<=4;
  *target&=0x0f;
  *target|=highByte;
 }
}

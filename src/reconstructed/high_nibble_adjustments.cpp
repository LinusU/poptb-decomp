typedef unsigned char BYTE;
void IncrementHighNibble(long index,long base)
{
 BYTE *target=(BYTE *)base+index*56+0x96071e;
 long high=(*target>>4)+1;
 BYTE highByte;
 if(high>15)high=15;
 highByte=(BYTE)high;
 highByte<<=4;
 *target&=0x0f;
 *target|=highByte;
}

extern unsigned char image_data[];
void *SelectEntry5050(unsigned short *pair)
{
 unsigned char bytes[2];
 bytes[0]=pair[0]>>8;
 bytes[1]=pair[1]>>8;
 unsigned short combined=*(unsigned short *)bytes;
 unsigned int bits=(combined&0xfe00) | (combined&0xfe)*2;
 return (void *)&image_data[0x8a03e4-0x402000+bits*4];
}

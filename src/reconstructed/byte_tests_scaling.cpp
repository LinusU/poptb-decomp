extern unsigned char image_data[];

int TestByte1or2(void)
{
 return image_data[0x98e910-0x402000]==1||image_data[0x98e910-0x402000]==2;
}

int TestByteCor10(void)
{
 return image_data[0x89c6e7-0x402000]==0xc||image_data[0x89c6e7-0x402000]==0x10;
}

int TestByteCompound(void)
{
 return image_data[0x89c6e7-0x402000]==0xc&&!image_data[0x89c6e8-0x402000]||image_data[0x89c6e7-0x402000]==0x10;
}

int TestEitherNonzero(void)
{
 return image_data[0x988a96-0x402000]!=0||image_data[0x98c5b6-0x402000]!=0;
}

void ScaleFromStoredWord(void *object)
{
 *(int *)((char *)object+0x34)=(*(short *)&image_data[0x89d16f-0x402000]-0x4c)*150;
}

extern unsigned char image_data[];

void SetSubMode0(void)
{
 void **obj=*(void ***)&image_data[0x5d9e40-0x402000];
 *(int *)((char *)obj[1]+0xc)=0;
}

void ClearTableF440(void)
{
 int i;
 int *table=(int *)&image_data[0x98f440-0x402000];
 for (i=0;i<64;i++)
  table[i]=0;
}

void ClearTableF140(void)
{
 int i;
 int *table=(int *)&image_data[0x98f140-0x402000];
 for (i=0;i<64;i++)
  table[i]=0;
}

int TestByte9orF(void)
{
 return image_data[0x89c6e7-0x402000]==9||image_data[0x89c6e7-0x402000]==0xf;
}

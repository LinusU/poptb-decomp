extern unsigned char image_data[];

void SetSubMode1(void)
{
 void **obj=*(void ***)&image_data[0x5d9e40-0x402000];
 *(int *)((char *)obj[1]+0xc)=1;
}

void SetSubMode2(void)
{
 void **obj=*(void ***)&image_data[0x5d9e40-0x402000];
 *(int *)((char *)obj[1]+0xc)=2;
}

void SetSubMode3(void)
{
 void **obj=*(void ***)&image_data[0x5d9e40-0x402000];
 *(int *)((char *)obj[1]+0xc)=3;
}

void SetField28Mode0(void *object)
{
 if (image_data[0x895db0-0x402000]) {
  *(int *)((char *)object+0x28)=1;
  return;
 }
 *(int *)((char *)object+0x28)=0;
}

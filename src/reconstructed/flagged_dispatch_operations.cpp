extern unsigned char image_data[];
extern void TAe0(int);
extern void TBe0(unsigned char,int);
void Op8eab0(int x)
{
 TAe0(2);
 if (*(char *)&image_data[0x6841e7-0x402000]!=(char)0xff)
  TBe0(*(unsigned char *)&image_data[0x6841e7-0x402000],x);
}
void Op8eae0(int x)
{
 TAe0(3);
 if (*(char *)&image_data[0x6841e7-0x402000]!=(char)0xff)
  TBe0(*(unsigned char *)&image_data[0x6841e7-0x402000],x);
}

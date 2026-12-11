extern unsigned char image_data[];
extern void T15E010(int);
extern void T167720();
extern void T15E080(int);
void Op1676E0()
{
 if (*(int *)&image_data[0x5e3cbc-0x402000]==0)
 {
  T15E010(0xb);
  if (*(int *)&image_data[0x5e3cbc-0x402000]==0)
  {
   T167720();
   (*(int *)&image_data[0x5e3cbc-0x402000])++;
  }
  T15E080(0xb);
 }
}

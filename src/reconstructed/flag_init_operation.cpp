extern unsigned char image_data[];
extern void T7e5(int,int,int);
void Op7e500()
{
 if (*(char *)&image_data[0x5fc9f4-0x402000]&4)
  return;
 *(int *)&image_data[0x5fc9f4-0x402000]|=4;
 *(int *)&image_data[0x985ab0-0x402000]=1;
 T7e5(0,0,0);
}

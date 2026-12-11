extern unsigned char image_data[];
extern void TBE0a(int,int);
extern void TBE0b(int,int);
extern void TBE0c(int,int);
void Op151BE0(int p1,int p2,int p3)
{
 int f=*(int *)(p1+0x60);
 if (!(f&1) || !(f&4)) {
  TBE0a(p1,(int)&image_data[0x5e1940-0x402000]);
  if (!p2) return;
 }
 *(int *)(p1+0x60) |= 0x18;
 if (p3)
  TBE0b(p1,(int)&image_data[0x5e1924-0x402000]);
 TBE0c(p1,p3);
}

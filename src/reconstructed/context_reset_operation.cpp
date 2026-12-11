extern unsigned char image_data[];
struct Cf570 {
 void M(int,int,int,int);
};
typedef void (Cf570::*PMF)(int,int,int,int);
extern "C" void *memset(void *,int,unsigned);
void OpF570(int p)
{
 if (p==0 && *(short *)&image_data[0x894e2a-0x402000]!=0) {
  Cf570 *o=*(Cf570 **)&image_data[0x599c38-0x402000];
  PMF f=*(PMF volatile *)&image_data[0xd0c9b8-0x402000];
  (o->*f)(-1,(int)&image_data[0x894e2a-0x402000],0,0);
 }
 memset(&image_data[0x894e2a-0x402000],0,0x80);
}

extern unsigned char image_data[];
struct Obj12e {
 int f0,f4,f8;
 Obj12e(void *,int);
 void Lock(int);
 ~Obj12e();
};
void OpFD260()
{
 if (*(int *)&image_data[0x5d54d8-0x402000]==0) {
  if (*(int *)&image_data[0x5d5734-0x402000]==0) {
   Obj12e x((void *)&image_data[0xa68f78-0x402000],0);
   x.Lock(1);
   x.f8=1;
  }
  ++*(int *)&image_data[0x5d5734-0x402000];
 }
}

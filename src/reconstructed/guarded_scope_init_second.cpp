extern unsigned char image_data[];
struct Obj12e {
 int f0,f4,f8;
 Obj12e(void *,int);
 void Op();
 ~Obj12e();
};
void OpFD510()
{
 if (*(int *)&image_data[0x5d54d8-0x402000]==0) {
  if (--(*(int *)&image_data[0x5d5734-0x402000])==0) {
   Obj12e x((void *)&image_data[0xa68f78-0x402000],1);
   x.Op();
  }
 }
}

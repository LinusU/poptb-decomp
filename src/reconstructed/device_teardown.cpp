extern unsigned char image_data[];
typedef int (__stdcall *FPmsg)(int,int,int,int);
extern void T15ad50x(int);
struct Obj16e {
 short w0;
 short pad2;
 int pad[7];
 int f20;
 void V1();
 void M2();
 void M();
};
struct Sub16e {
 void Msub();
};
void Obj16e::M()
{
 if (w0) {
  V1();
  M2();
  (*(FPmsg volatile *)&image_data[0xd0c8f0-0x402000])((unsigned short)w0,0x804,0,0);
  w0=0;
  if (f20) {
   ((Sub16e *)f20)->Msub();
   if (f20) {
    T15ad50x(f20);
    f20=0;
   }
  }
 }
}

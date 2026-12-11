extern unsigned char image_data[];
struct Obj12e {
 int f0,f4,f8;
 Obj12e(void *,int);
 void Op();
 ~Obj12e();
};
struct Host12e {
 void Op3(void *);
 void M2();
};
void Host12e::M2()
{
 Obj12e x((void *)((char *)this+0xf0),1);
 if (*(int *)((char *)this+0xe0)!=0) {
  Op3((void *)&image_data[0xd05de8-0x402000]);
  *(int *)((char *)this+0xe4)=1;
 }
 x.Op();
}

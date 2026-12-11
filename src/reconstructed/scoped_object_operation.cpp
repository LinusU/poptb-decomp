extern unsigned char image_data[];
struct Obj12e {
 int f0,f4,f8;
 Obj12e(void *,int);
 void Op();
 ~Obj12e();
};
struct Host12e {
 void M();
};
void Host12e::M()
{
 Obj12e x((void *)((char *)this+0xf0),1);
 x.Op();
}

extern unsigned char image_data[];
extern void T78a(int);
extern void T78b(int);
void Op78c30(int p)
{
 if (!(*(char *)(p+0xe)&0x10)) {
  T78a(p);
  *(char *)(p+0x2c)=0x4b;
  T78b(p);
 }
 *(char *)(p+0x2d)=0;
 *(int *)(p+0xc)|=0x40000000;
}
struct ObjB22 {
 void *M(int);
};
int OpB2200(int dummy, int out)
{
 *(int *)&image_data[0x5cdf90-0x402000]=0;
 int r=(int)((ObjB22 *)*(int *)&image_data[0xafc2f4-0x402000])->M(0);
 *(int *)out=*(int *)r;
 *(int *)(out+4)=*(int *)(r+4);
 *(int *)(out+8)=*(int *)(r+8);
 return 0;
}

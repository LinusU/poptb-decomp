extern unsigned char image_data[];
struct ObjB25 {
 int M1(int);
 int M2(int);
};
extern int __stdcall TB12a(int,int,int);
int OpB2540()
{
 *(int *)&image_data[0x5cdf8c-0x402000]=0;
 ((ObjB25 *)*(int *)&image_data[0xafc2f4-0x402000])->M1(1);
 int r=TB12a(0,0,1);
 r=((ObjB25 *)*(int *)&image_data[0xafc2f4-0x402000])->M2(r);
 return (unsigned)r>=1 ? -1 : 0;
}

extern unsigned char image_data[];
extern int __stdcall TB2f4x(char *,int);
extern int __stdcall TB12a2x(int);
struct ObjB24 {
 void M0(int);
 int M2(int);
};
int OpB24F0()
{
 ObjB24 *o=*(ObjB24 **)&image_data[0xafc2f4-0x402000];
 *(int *)&image_data[0x5cdf8c-0x402000]=0;
 o->M0(1);
 int a=TB2f4x((char *)&image_data[0x590248-0x402000],1);
 int g=TB12a2x(a);
 int r=(*(ObjB24 **)&image_data[0xafc2f4-0x402000])->M2(g);
 return (unsigned)r>=1 ? -1 : 0;
}

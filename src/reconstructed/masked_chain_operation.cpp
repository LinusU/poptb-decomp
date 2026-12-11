extern unsigned char image_data[];
extern int __stdcall TB2f4(char *,int);
extern int __stdcall TB12a2(int);
struct ObjB06 {
 int M2(int);
 int M();
};
int ObjB06::M()
{
 int a=TB2f4((char *)&image_data[0x590248-0x402000],1);
 int r=TB12a2(a);
 r=M2(r);
 return (unsigned)r>=1 ? r : 0;
}

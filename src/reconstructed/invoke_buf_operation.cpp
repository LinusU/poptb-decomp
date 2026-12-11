extern int T126500(char *a, int b, int c);
typedef int (__stdcall *FP126500)(char *a);
extern unsigned char image_data[];
int InvokeBuf126500(int p1)
{
 char buf[260];
 T126500(buf,0x104,p1);
 int r=(*(FP126500 *)&image_data[0xd0c7bc-0x402000])(buf);
 return (r==0) ? -1 : 0;
}

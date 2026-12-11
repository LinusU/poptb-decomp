extern int TA650(char *);
extern unsigned char image_data[];
typedef int (__stdcall *FP650)(int,int,int,int,char *,int,int,int);
int Op15b650(int a)
{
 char buf[0x14];
 (*(FP650 volatile *)&image_data[0xd0c6b0-0x402000])(0,0,a,-1,buf,0x14,0,0);
 return TA650(buf);
}

extern unsigned char image_data[];
extern void T1009(int,int);
void Op1009B0()
{
 int a=(int)*(short *)&image_data[0x89c6cf-0x402000];
 int b=(int)*(short *)&image_data[0x89c6d1-0x402000];
 T1009((short)(a/2),(short)(b/2));
}
extern void TA60a(int);
extern int TA60b(int,int,int,int);
extern void TA60c(int);
int Op15AD60(int a,int b,int c,int x)
{
 TA60a(x);
 int r=TA60b(a,b,c,x);
 TA60c(x);
 return r;
}

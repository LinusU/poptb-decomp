extern void T0D0L(int);
extern int T0D0M(int,int,int);
extern void T0D0U(int);
int Op1850D0(int a,int b)
{
 T0D0L(0xc);
 int r=T0D0M(0,a,b);
 T0D0U(0xc);
 return r;
}

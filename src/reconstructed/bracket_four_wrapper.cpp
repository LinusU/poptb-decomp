extern void TB21a(int);
extern int TB21b(int,int,int,int);
extern void TB21c(int);
int Op15B210(int a,int b,int c,int x)
{
 TB21a(x);
 int r=TB21b(a,b,c,x);
 TB21c(x);
 return r;
}

extern void TAF0a(int);
extern int TAF0b(int,int,int);
extern void TAF0c(int);
int Op15AEF0(int x,int y,int z)
{
 TAF0a(x);
 int r=TAF0b(x,y,z);
 TAF0c(x);
 return r;
}

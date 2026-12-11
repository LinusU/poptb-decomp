extern void TC20a(int);
extern int TC20b(int,int,int*);
extern void TC20c(int);
int Op15BC20(int x,int y,int z)
{
 TC20a(x);
 int r=TC20b(x,y,&z);
 TC20c(x);
 return r;
}

extern void TE40a(int);
extern int TE40b(int);
extern int TE40c(int,int,int*);
extern int TE40d(int,int);
extern void TE40e(int);
int Op15BE40(int p1,int p2,int p3)
{
 TE40a(p1);
 int ra=TE40b(p1);
 int rb=TE40c(p1,p2,&p3);
 TE40d(ra,p1);
 TE40e(p1);
 return rb;
}

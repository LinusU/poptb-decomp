extern int T4D0a(int);
extern int T4D0b(int,int,int);
extern int T4D0c(int,int,int,int,int,int,int);
void OpF44D0(int p1,int p2)
{
 int r1=T4D0a(p1);
 if (r1!=-1) {
  if (T4D0b(p1,4,0)) {
   T4D0c(p1,r1,4,p2,0,0,0);
  }
 }
}

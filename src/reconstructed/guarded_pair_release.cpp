struct OB1 {
 char pad[0x2f];
 char f2f;
};
extern void TB130a(int);
extern void TB130e(int);
extern int TB130c(char,int,int);
void OpB130(OB1 *p1,OB1 *p2)
{
 if (p1) {
  TB130a((int)p1);
  TB130e((int)p1);
 }
 if (p2) {
  TB130c(p2->f2f,7,1);
  TB130e((int)p2);
 }
}

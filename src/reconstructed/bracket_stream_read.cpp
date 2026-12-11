struct O4E {
 char *f0;
 int f4;
};
extern void T4E0a(O4E*);
extern int T4E0b(O4E*);
extern void T4E0c(O4E*);
int Op15D4E0(O4E *o)
{
 T4E0a(o);
 int r;
 if (--o->f4 >= 0) {
  char *p=o->f0;
  r=(unsigned char)*p;
  o->f0=p+1;
 } else
  r=T4E0b(o);
 T4E0c(o);
 return r;
}

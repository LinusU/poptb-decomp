extern char T9beb0(char *);
char Scan9bdf0(char *p)
{
 char r=1;
 while (*(unsigned char *)p!=0x21) {
   char *q=p;
   p+=0x120;
   if (!T9beb0(q))
     r=0;
 }
 return r;
}

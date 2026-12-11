extern int *T1628C0();
int Op15D520()
{
 int *o=T1628C0();
 unsigned seed=(unsigned)o[5]*214013+2531011;
 o[5]=(int)seed;
 return (int)((seed & 0x7fff0000)>>16);
}

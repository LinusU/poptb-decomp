extern void T1(); extern void T2(); extern void T3(); extern void T4(); extern void T5();
extern void T6(int);
extern unsigned char image_data[];
void Op1009e0()
{
 unsigned char *flg=(unsigned char *)&image_data[0x89c6f3-0x402000];
 if (*flg!=0) {
   *flg=0;
   T1(); T2(); T3(); T4(); T5();
 }
 T6(1);
}

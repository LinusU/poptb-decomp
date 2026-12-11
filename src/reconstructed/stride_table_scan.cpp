extern unsigned char image_data[];
extern void T49a(int);
extern void T49b(int,int,int);
extern void T49c(int);
void Op49000()
{
 *(unsigned char *)&image_data[0x969bd7-0x402000] &= 0xfe;
 T49a(1);
 int x=*(signed char *)&image_data[0x89c6f0-0x402000];
 char *p=(char *)&image_data[0x89d1fc-0x402000]+x*3173;
 if (*(short *)p) {
  *(short *)p=0;
  T49b(0xc,0,0);
 }
 T49c(0x40);
}

extern unsigned char image_data[];
extern void T983(int,int,int);
void Op98370()
{
 char *p=(char *)&image_data[0x8a03e4-0x402000];
 int n=0x4000;
 do {
  *(short *)(p+4)=0x64;
  p+=0x10;
 } while (--n);
 T983(0,0x40,1);
}
extern void T8ed(int);
#pragma pack(1)
struct Nod8ed {
 char pad[0x1c];
 short key;
 char pad2[0xb];
 Nod8ed *next;
};
#pragma pack()
void Op8ed50(short x)
{
 Nod8ed *n=*(Nod8ed **)&image_data[0x683b74-0x402000];
 while (n) {
  if (n->key==x) {
   int idx=((int)n-(int)&image_data[0x683b92-0x402000])/0x2d;
   T8ed(idx);
  }
  n=n->next;
 }
}

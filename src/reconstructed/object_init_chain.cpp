extern unsigned char image_data[];
struct Sub230 {
 void Op();
};
#pragma pack(push,1)
struct B230 {
 int f0;
 char pad4[0x18];
 char f1c,f1d,f1e,f1f,f20;
 char pad21[3];
 char emb24[0x34];
 int f58;
 char pad5c[0x10];
 char f6c,f6d,f6e,f6f,f70;
 char pad71[3];
 char emb74[0x34];
 int fa8;
 B230 *M();
 void T();
};
#pragma pack(pop)
B230 *B230::M()
{
 f1f=0;
 f1c=0;
 f1d=0;
 f1e=0;
 f20=0;
 ((Sub230 *)emb24)->Op();
 f58=0;
 f6f=0;
 f6c=0;
 f6d=0;
 f6e=0;
 f70=0;
 ((Sub230 *)emb74)->Op();
 fa8=0;
 f0=(int)&image_data[0x58f690-0x402000];
 T();
 return this;
}

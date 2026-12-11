extern unsigned char image_data[];
struct Sub16cA {
 void Op();
};
struct Sub16cB {
 void Op();
};
struct Sub16cC {
 void Op();
};
#pragma pack(push,1)
struct Obj16c {
 int f0,f4,f8,fc,f10,f14;
 int pad18[2];
 int f20;
 int pad24[2];
 int f2c,f30,f34;
 char emb38[0x18];
 char emb50[0x20];
 char emb70[0xc];
 int f7c,f80,f84,f88;
 Obj16c *M();
};
#pragma pack(pop)
Obj16c *Obj16c::M()
{
 ((Sub16cA *)emb38)->Op();
 ((Sub16cB *)emb50)->Op();
 ((Sub16cC *)emb70)->Op();
 f80=1;
 f30=0x64;
 f0=0;
 f4=0;
 f8=0;
 f10=0;
 f14=0;
 fc=0;
 f7c=0;
 f2c=0;
 f20=0;
 f88=0;
 f34=0x3f800000;
 f84=0;
 return this;
}

extern unsigned char image_data[];
struct EmbCCC0 { int x[4]; EmbCCC0(); };
struct Emb1630 { int x[6]; Emb1630(); };
struct Emb1780 { int x[4]; Emb1780(); };
#pragma pack(push,1)
struct Obj16e0 {
 int f0,f4,f8,fc;
 EmbCCC0 emb10;
 int f20,f24,f28,f2c;
 int pad30;
 Emb1630 e34,e4c,e64;
 Emb1780 e7c;
 int f8c,f90;
 Obj16e0();
};
#pragma pack(pop)
Obj16e0::Obj16e0()
{
 f0=0xa;
 f2c=0;
 f8=0;
 f4=0;
 f24=0;
 f90=0;
 f20=0;
 f8c=0x64;
 f28=0x3f800000;
}

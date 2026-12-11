extern unsigned char image_data[];
struct Emb14e {
 int x;
 Emb14e();
 ~Emb14e();
};
#pragma pack(push,1)
struct Obj14e {
 int vt;
 int f4;
 Emb14e emb8;
 int fc;
 Obj14e();
};
struct Obj159b : Obj14e {
 int f10;
 Obj159b();
};
#pragma pack(pop)
Obj159b::Obj159b()
{
 vt=(int)&image_data[0x593098-0x402000];
 f10=-1;
}

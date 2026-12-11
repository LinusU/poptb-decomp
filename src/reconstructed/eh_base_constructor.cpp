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
#pragma pack(pop)
Obj14e::Obj14e()
{
 vt=(int)&image_data[0x591d90-0x402000];
 f4=0;
 fc=0;
}

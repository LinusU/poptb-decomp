extern unsigned char image_data[];
struct Base184 {
 int vt,f4;
 Base184();
 ~Base184();
};
struct Emb8c {
 int x[6];
 Emb8c();
};
#pragma pack(push,1)
struct Obj16ce : Base184 {
 Emb8c emb8;
 int f20,f24;
 int pad28;
 int f2c;
 int f30;
 Obj16ce();
};
#pragma pack(pop)
Obj16ce::Obj16ce()
{
 vt=(int)&image_data[0x593e38-0x402000];
 f20=0;
 f24=0;
 f2c=0x3f800000;
 f30=0;
}

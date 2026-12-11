extern unsigned char image_data[];
struct Base171 {
 int vt;
 int x[8];
 Base171();
 ~Base171();
};
#pragma pack(push,1)
struct Obj16eb : Base171 {
 int f24;
 int pad28[2];
 int f30;
 Obj16eb();
};
#pragma pack(pop)
Obj16eb::Obj16eb()
{
 vt=(int)&image_data[0x593ea8-0x402000];
 f30=0;
 f24=0;
}

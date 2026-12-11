extern unsigned char image_data[];
struct Base171 {
 int vt;
 Base171();
 ~Base171();
};
#pragma pack(push,1)
struct Obj16f3 : Base171 {
 int f4;
 int pad8;
 int fc;
 int pad10[0x14];
 int f60;
 Obj16f3();
};
#pragma pack(pop)
Obj16f3::Obj16f3()
{
 vt=(int)&image_data[0x593f38-0x402000];
 fc=0;
 f4=0;
 f60=0;
}

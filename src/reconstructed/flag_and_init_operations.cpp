extern unsigned char image_data[];
#define G32(a) (*(int *)&image_data[(a)-0x402000])
extern void T2cd90(int a);
void SetFlag2cd90(unsigned char mode)
{
 if (mode!=0) {
   G32(0x895da8)|=0x8000;
   T2cd90(0);
 } else {
   G32(0x895da8)&=0xffff7fff;
   T2cd90(0);
 }
}

extern void T2d0f0(int a, int b, int c, int d);
#define G8(a) (*(unsigned char *)&image_data[(a)-0x402000])
struct Obj2d0f0 {
 int f0;
 int f4;
 int f8;
 int fc;
 void Init2d0f0(int a, int b, int c, int d);
};
void Obj2d0f0::Init2d0f0(int a, int b, int c, int d)
{
 f0=a;
 f4=b;
 f8=c;
 fc=d;
 T2d0f0(a,c,d,b);
 G32(0xd1c004)=0;
 G8(0xd1c008)=0xff;
}

struct Vt287c0 {
 void *slots[0x5c/4];
 void *fn23;
};
struct Obj287c0 {
 Vt287c0 *vt;
};
struct Root287c0 {
 char pad[0x648];
 Obj287c0 *member;
};
typedef void (__stdcall *Fn23)(Obj287c0 *self, int a, int b);
void Invoke287c0(int a, int b)
{
 Root287c0 *root=*(Root287c0 **)&image_data[0xafc2f4-0x402000];
 Obj287c0 *obj=root->member;
 ((Fn23)obj->vt->fn23)(obj,a,b);
}

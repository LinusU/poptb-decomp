#pragma pack(push,1)
struct ObjF6440 {
 char pad[0x596];
 int flags;
 char pad2[0x5b3-0x59a];
 unsigned char counter;
};
#pragma pack(pop)
void UpdateF6440(ObjF6440 *obj, int p2)
{
 int d=(p2-(int)obj-0x36)/0x52;
 if (d==obj->counter) {
   obj->flags&=~2;
   obj->counter=0xa;
 }
}

typedef int (__stdcall *FP12bdd0)(int a, int b);
extern unsigned char image_data[];
struct Obj12bd {
 int vtbl;
 int result;
 int Lock(int mode);
};
int Obj12bd::Lock(int mode)
{
 if (mode!=0)
   result=((*(FP12bdd0 *)&image_data[0xd0c6cc-0x402000])(vtbl,-1)==0);
 else
   result=((*(FP12bdd0 *)&image_data[0xd0c6cc-0x402000])(vtbl,5)==0);
 return result;
}

extern int T126480(char *a, int b, int c);
typedef int (__stdcall *FP126480)(char *a);
int InvokeBuf126480(int p1)
{
 char buf[260];
 T126480(buf,0x104,p1);
 int r=(*(FP126480 *)&image_data[0xd0c7a8-0x402000])(buf);
 return (r==-1) ? 0 : 1;
}

struct IFace178 {
 virtual int slot0();
 virtual int slot1();
 virtual int slot2();
 virtual int slot3();
 virtual int slot4();
};
struct Obj178570 {
 char pad[0x14];
 IFace178 *f14;
 int pad2;
 IFace178 *f1c;
 void Release();
};
extern void T178570(void *o);
void Obj178570::Release()
{
 if (f14!=0) {
   f14->slot3();
   f14=0;
 }
 if (f1c!=0)
   f1c->slot0();
 T178570(this);
}

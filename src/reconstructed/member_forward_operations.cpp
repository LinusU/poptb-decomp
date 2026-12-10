extern unsigned char image_data[];

extern void T160a(int first, int second);
void ConditionalForward160(int first, int second)
{
 if (first!=-1)
   T160a(first,second);
}

struct SubCE {
 void MemberOp(int arg);
};
struct ObjCE {
 char pad14[0x14];
 int flags14;
 char pad18[0x20];
 SubCE sub38;
 void Operation(int arg);
};
void ObjCE::Operation(int arg)
{
 sub38.MemberOp(arg);
 flags14 |= 1;
}

struct ObjE3 {
 char pad[0x20];
 void *f20;
 int QueryStatus();
};
extern int __fastcall T16e3(void *object);
int ObjE3::QueryStatus()
{
 if (f20==0)
   return 0x190;
 int r=T16e3(f20);
 return r==0 ? -1 : 0;
}

extern int __fastcall T1172(void *object);
int FilterResult117()
{
 int r=T1172(*(void **)&image_data[0xafc2f4-0x402000]);
 if (r!=-0x7789fe3e) {
   if (r<0)
     return r;
 }
 return 0;
}

extern void T126a();
extern void __fastcall T126b(void *object);
extern void __fastcall T126c(void *object);
void InitPair126()
{
 T126a();
 T126b(&image_data[0xd0595c-0x402000]);
 T126c(&image_data[0xd05940-0x402000]);
}

extern int T146f(int a, int b, int c);
void StoreTripleResult(void *object)
{
 int r=T146f(0,0,0);
 *(int *)((char *)object+0x108)=r;
}

struct Obj173 {
 void *vtable;
 char pad[0x30];
 int field34;
 Obj173();
};
extern Obj173 *__fastcall BaseCtor173(Obj173 *self);
Obj173::Obj173()
{
 BaseCtor173(this);
 vtable=(void *)&image_data[0x594180-0x402000];
 field34=0;
}

extern void T1294(void *object);
struct HolderH {
 void *field0;
 void ReleaseH();
};
void HolderH::ReleaseH()
{
 void *p=field0;
 if (p!=0) {
   T1294(p);
   field0=0;
 }
}

extern void T2b91();
void ZeroFillRegion()
{
 int *p=(int *)&image_data[0x8979d3-0x402000];
 for (int i=0;i<0x5e2;i++)
   p[i]=0;
 *(int *)&image_data[0x89d184-0x402000]=0;
 T2b91();
}

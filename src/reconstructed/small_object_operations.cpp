extern unsigned char image_data[];

extern void T14df(short first, int second);
extern void Teefd(void *object);
extern void T92fd(void *object);
extern int T297c(char *name, void *object);

void __stdcall FwdBytePair(char c)
{
 T14df(c,4);
}

struct Item16;
extern void __fastcall T16f(Item16 *item);
struct Obj16f {
 char pad[0x28];
 void *items;
};
void __fastcall FwdIndexed16(Obj16f *self, int unused_edx, int index)
{
 T16f((Item16 *)((char *)self->items+(index<<4)));
}

void CallWhenFlagged(void *object)
{
 if (*(int *)((char *)object+0xc) & 0x482004)
   Teefd(object);
}

void CallWhenNonzero92()
{
 if (*(int *)&image_data[0x89bc62-0x402000]!=0)
   T92fd(*(void **)&image_data[0x89bc62-0x402000]);
}

int LookupNamed(void *object)
{
 if (object==0)
   return 0;
 return T297c((char *)&image_data[0x59c328-0x402000],object);
}

struct Releasable {
 virtual void ReleaseOp(int mode);
};
struct Holder {
 Releasable *field0;
 void ReleaseField();
};
void Holder::ReleaseField()
{
 if (field0!=0) {
   field0->ReleaseOp(1);
   field0=0;
 }
}

extern void __fastcall T12e(void *object);
struct HolderD {
 char pad[4];
 void *field4;
 void ReleaseDirect();
};
void HolderD::ReleaseDirect()
{
 if (field4!=0) {
   T12e(field4);
   field4=0;
 }
}

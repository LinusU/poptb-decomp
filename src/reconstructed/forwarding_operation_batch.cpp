extern unsigned char image_data[];

extern void T14df60(void *a, void *b, void *c);
void __stdcall Fwd3Args60(void *a, void *b, void *c)
{
 T14df60(a,b,c);
}

extern void T14dfb0(void *a, void *b, void *c);
void __stdcall Fwd3ArgsB0(void *a, void *b, void *c)
{
 T14dfb0(a,b,c);
}

extern void T59ce0(void *config);
void ConfigurePair59c()
{
 T59ce0((void *)&image_data[0x749d30-0x402000]);
 T59ce0((void *)&image_data[0x749d50-0x402000]);
}

struct Obj16e3 {
 int Query();
 void Act();
};
void __stdcall UseObject16e3(void *a, void *b, void *object, void *d, void *e)
{
 if (((Obj16e3 *)object)->Query()!=0)
   ((Obj16e3 *)object)->Act();
}

struct Obj178 {
 void *vtable;
 char pad[0x30];
 void *field34;
 Obj178(int mode);
};
extern void __fastcall BaseInit178(void *object);
Obj178::Obj178(int mode)
{
 BaseInit178(this);
 vtable=(void *)&image_data[0x594b90-0x402000];
 field34=(void *)mode;
}

struct Obj14b {
 char pad[0x68];
 int flags68;
 char pad2[0x11b-0x6c];
 char byte11b;
};
int TestAndOr14b(void *object)
{
 Obj14b *obj=(Obj14b *)object;
 if (obj->byte11b!=0) {
   obj->flags68|=2;
   return 7;
 }
 return 1;
}

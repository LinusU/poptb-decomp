extern unsigned char image_data[];

extern void Fallback151(void *object, void *arg);
struct DObj {
 char pad[0x44];
 void (*cb)(void *, void *);
};
void DispatchOrFallback(void *object, void *arg)
{
 if (((DObj *)object)->cb!=0)
   ((DObj *)object)->cb(object,arg);
 else
   Fallback151(object,arg);
}

struct VObj38 {
 virtual void f0();
 virtual void f1();
 virtual void f2();
 virtual void f3();
 virtual void f4();
 virtual void f5();
 virtual void f6();
 virtual void f7();
 virtual void f8();
 virtual void f9();
 virtual void f10();
 virtual void f11();
 virtual void f12();
 virtual void f13();
 virtual void Op14(void *a, void *b, void *c);
};
void ForwardVirtual3(void *a, void *b, void *c)
{
 (*(VObj38 **)&image_data[0xd05af0-0x402000])->Op14(a,b,c);
}

struct Obj283 {
 void *vtable;
 Obj283();
};
extern Obj283 *__fastcall BaseCtorA(Obj283 *self);
extern Obj283 *__fastcall MemberInitB(Obj283 *self);
Obj283::Obj283()
{
 vtable=(void *)&image_data[0x58f190-0x402000];
 BaseCtorA(this);
 vtable=(void *)&image_data[0x58f198-0x402000];
 MemberInitB(this);
}

extern void T14df0(void *a, void *b, void *c);
void __stdcall Forward3Args(void *a, void *b, void *c)
{
 T14df0(a,b,c);
}

extern void T101be(void *object);
struct Obj101 {
 char pad[0x76];
 unsigned short low5:5;
 unsigned short flag:1;
 unsigned short rest:10;
};
void ClearBitAndCall(void *object)
{
 if (((Obj101 *)object)->flag) {
   ((Obj101 *)object)->flag=0;
   T101be(object);
 }
}

extern void __fastcall T126d5(void *object);
extern void __fastcall T126d6(void *object);
void StaticInit126d()
{
 *(int *)&image_data[0x5e08f0-0x402000]=0;
 T126d5(&image_data[0xd059b4-0x402000]);
 T126d6(&image_data[0xd05940-0x402000]);
}

extern unsigned char image_data[];

struct Obj12b {
 void *vtable;
 int count;
 void *field8;
 void Reinit();
};
extern void T12b780(void *field);
void Obj12b::Reinit()
{
 void *f=field8;
 vtable=(void *)&image_data[0x591b40-0x402000];
 T12b780(f);
}

struct ObjB08 {
 virtual void v0();
 virtual void v1();
 virtual void v2();
 virtual void v3();
 virtual void v4();
 virtual void v5();
 virtual void v6();
 virtual void v7();
 virtual void v8();
 virtual void v9();
 virtual void v10();
 virtual void v11();
 void Forward();
 void InvokePair();
};
void ObjB08::InvokePair()
{
 v11();
 Forward();
}

struct Obj128 {
 int head;
 void ConditionalInvoke();
};
extern void T1282d0(void *first, void *object);
void Obj128::ConditionalInvoke()
{
 if (head!=0)
   T1282d0(0,this);
}

struct Obj155 {
 char pad[0x404];
 void *field404;
 void ForwardIfPresent();
};
extern void __stdcall T155410(void *object);
void Obj155::ForwardIfPresent()
{
 if (field404!=0)
   T155410(field404);
}

struct Obj16e {
 void First();
 void Second();
 void InvokeBoth();
};
void Obj16e::InvokeBoth()
{
 First();
 Second();
}

struct Obj12a {
 void Operation();
 void *Chain();
};
void *Obj12a::Chain()
{
 Operation();
 return this;
}

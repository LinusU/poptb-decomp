extern unsigned char image_data[];

struct Obj28a {
 void *vtable;
 Obj28a();
};
extern Obj28a *__fastcall BaseCtor28a(Obj28a *self);
extern Obj28a *__fastcall MemberInit28a(Obj28a *self);
Obj28a::Obj28a()
{
 vtable=(void *)&image_data[0x58f190-0x402000];
 BaseCtor28a(this);
 vtable=(void *)&image_data[0x58f188-0x402000];
 MemberInit28a(this);
}

struct ObjF18 {
 int Handle(void *first, void *second);
};
char GuardedForwardF18(void *first, void *second)
{
 ObjF18 *obj=*(ObjF18 **)&image_data[0x5f0550-0x402000];
 if (obj==0)
   return 0;
 return obj->Handle(first,second);
}

extern int Query6c3();
extern void T6c31a(void *object);
extern void T6c31b(void *object);
void DispatchByQuery6c3(void *object)
{
 int r=Query6c3();
 if (r!=0)
   T6c31a(object);
 else
   T6c31b(object);
}

int TestShiftedBits(void *object, void *other)
{
 int mask=1;
 mask=mask << (*(char *)((char *)object+0xc22)+4);
 return (mask & (unsigned char)*(char *)((char *)other+0xf))!=0 ? 1 : 0;
}

struct Obj12e {
 char pad[4];
 void *field4;
 void Operation(void *arg);
};
extern void __fastcall T12e20(void *object);
struct VObj18 {
 virtual void f0();
 virtual void f1();
 virtual void f2();
 virtual void f3();
 virtual void f4();
 virtual void f5();
 virtual void Op6(void *arg);
};
void Obj12e::Operation(void *arg)
{
 T12e20(arg);
 void *p=field4;
 if (p!=0) {
   ((VObj18 *)arg)->Op6(p);
 }
 field4=arg;
}

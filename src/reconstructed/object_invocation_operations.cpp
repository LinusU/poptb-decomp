#pragma pack(1)
class TableObject {
public:
 virtual void Method0();
 virtual void Method4(long,long);
};
class InnerObject {
public:
 virtual void Method0();virtual void Method1();virtual void Method2();virtual void Method3();
 virtual void Method4();virtual void Method5();virtual void Method6();virtual void Method7();
 virtual long Method20(long,long,long);
};
class OuterQuad { unsigned long fields[5]; public: long InvokeInner20(long,long,long); };
class VirtualInner {
public:
 virtual void Method0();virtual void Method1();virtual void Method2();virtual void MethodC(long,long);virtual void Method4();
 virtual long Method14();
};
struct SyncObject { void *table; VirtualInner *field4; unsigned long field8; unsigned long fieldc; unsigned long field10; };
#pragma pack()
long __stdcall InvokeTable4Zero(long first,long second,TableObject *object)
{
 object->Method4(first,second);
 return 0;
}
long OuterQuad::InvokeInner20(long first,long second,long third)
{
 InnerObject *inner=(InnerObject *)fields[5];
 return inner->Method20(first,second,third);
}
void __fastcall SynchronizeField10(SyncObject *object)
{
 if(object->field4->Method14()!=object->field10) object->field4->MethodC(object->field10,0);
}

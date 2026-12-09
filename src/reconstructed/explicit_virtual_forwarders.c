struct ExplicitVirtualBase {
 virtual long V0();
 virtual long V1();
 virtual long V2();
 virtual long V3();
 virtual long V4();
 virtual long Target14();
 virtual long V6();
 virtual long V7();
 virtual long V8();
 virtual long V9();
 virtual long Target28();
 virtual long Target2c();
};
long __stdcall InvokeGuardedVirtual14(ExplicitVirtualBase *object)
{
 if(object==0)return 0x130;
 return object->Target14();
}
long __stdcall InvokeVirtual28(ExplicitVirtualBase *object)
{
 return object->Target28();
}
long __stdcall InvokeVirtual2c(ExplicitVirtualBase *object)
{
 return object->Target2c();
}

struct VtableTailObject {
 unsigned long vtable;
 void Initialize(void);
};
void __fastcall BaseInitialize(VtableTailObject *object);
void VtableTailObject::Initialize(void)
{
 vtable=0x58f0c0;
 BaseInitialize(this);
}

struct TwoVtableObject {
 unsigned long vtable;
 TwoVtableObject *Initialize(void);
};
void __fastcall BaseInitialize(TwoVtableObject *object);
TwoVtableObject *TwoVtableObject::Initialize(void)
{
 vtable=0x58f190;
 BaseInitialize(this);
 vtable=0x58f860;
 return this;
}

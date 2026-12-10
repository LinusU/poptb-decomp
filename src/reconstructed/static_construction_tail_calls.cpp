struct StaticObject;
void __fastcall InvokeStaticObjectOperation(StaticObject *object);
void InvokeStaticConstructionA(void)
{
 InvokeStaticObjectOperation((StaticObject *)0x9910e8);
}
void InvokeStaticConstructionB(void)
{
 InvokeStaticObjectOperation((StaticObject *)0x9bc1d8);
}
void InvokeStaticConstructionC(void)
{
 InvokeStaticObjectOperation((StaticObject *)0x991078);
}
void InvokeStaticConstructionD(void)
{
 InvokeStaticObjectOperation((StaticObject *)0x9bc1c0);
}

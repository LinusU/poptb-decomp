struct StaticObject;
void __fastcall InvokeStaticObjectConstructor(StaticObject *object);
void InvokeNearStaticConstructor(void)
{
 InvokeStaticObjectConstructor((StaticObject *)0xd05e58);
}

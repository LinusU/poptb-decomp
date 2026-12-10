struct StaticObject;
void __fastcall InvokeStaticObjectDestructor(StaticObject *object);
void InvokeNearStaticDestructor(void)
{
 InvokeStaticObjectDestructor((StaticObject *)0xd05e58);
}

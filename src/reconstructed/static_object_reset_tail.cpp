struct StaticObject;
extern unsigned char image_data[];
void __fastcall InvokeStaticObjectOperation(StaticObject *object);
void ResetAndInvokeStaticObject(void)
{
 *(unsigned long *)(image_data+(0x59c294-0x402000))=0;
 InvokeStaticObjectOperation((StaticObject *)0x65ca38);
}

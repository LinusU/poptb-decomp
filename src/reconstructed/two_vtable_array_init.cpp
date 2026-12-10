struct TwoVtableObject { unsigned long vtable; TwoVtableObject *Initialize(void); };
void InitializeTwoVtableArray(void)
{
 int index;TwoVtableObject *object=(TwoVtableObject *)0xa43b20;for(index=0x1ff;index>=0;--index){object->Initialize();object=(TwoVtableObject *)((char *)object+0x64);}
}

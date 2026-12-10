struct FieldInitializedObject {
 void InvokeBaseInitialization(long value);
 FieldInitializedObject *InitializeWithFields(long first,long second);
};
FieldInitializedObject *FieldInitializedObject::InitializeWithFields(long first,long second)
{
 InvokeBaseInitialization(second);
 *(void **)this=(void *)0x594868;
 *(long *)((char *)this+0x44)=first;
 return this;
}

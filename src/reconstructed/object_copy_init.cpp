struct CopyInitializedObject {
 void InvokeBaseInitialization();
 CopyInitializedObject *InitializeFromFields(const void *source);
};
CopyInitializedObject *CopyInitializedObject::InitializeFromFields(const void *source)
{
 InvokeBaseInitialization();
 *(void **)this=(void *)0x594658;
 *(long *)((char *)this+0x34)=*(long *)((const char *)source+0x20);
 *(long *)((char *)this+0x38)=*(long *)((const char *)source+0x24);
 return this;
}

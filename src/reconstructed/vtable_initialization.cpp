struct InitializedObject {
 void InvokeBaseInitialization();
 InitializedObject *InitializeVtable();
};
InitializedObject *InitializedObject::InitializeVtable()
{
 InvokeBaseInitialization();
 *(void **)this=(void *)0x594bf8;
 return this;
}

struct DerivedTableObject {
 void InvokeBaseTableInitialization();
 DerivedTableObject *InitializeDerivedTable();
};
DerivedTableObject *DerivedTableObject::InitializeDerivedTable()
{
 InvokeBaseTableInitialization();
 *(void **)this=(void *)0x594ca8;
 *(long *)((char *)this+0x30)=0;
 *(long *)((char *)this+0x38)=0;
 return this;
}

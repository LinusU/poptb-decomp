struct ValueTableObject {
 void InvokeBaseTableInitialization();
 ValueTableObject *InitializeValueTable();
};
ValueTableObject *ValueTableObject::InitializeValueTable()
{
 InvokeBaseTableInitialization();
 *(void **)this=(void *)0x5945f0;
 *(long *)((char *)this+0x2c)=9999;
 *(long *)((char *)this+0x30)=0;
 return this;
}

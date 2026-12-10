struct ExtendedTableObject {
 void InvokeBaseTableInitialization();
 ExtendedTableObject *InitializeExtendedTable();
};
ExtendedTableObject *ExtendedTableObject::InitializeExtendedTable()
{
 InvokeBaseTableInitialization();
 *(void **)this=(void *)0x594508;
 *(long *)((char *)this+0x30)=0;
 *(long *)((char *)this+0x34)=0;
 *(long *)((char *)this+0x2c)=0;
 *(long *)((char *)this+0x14)=0;
 return this;
}

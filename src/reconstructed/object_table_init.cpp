struct TableObject {
 void InvokeBaseConstructor();
 TableObject *InitializeTableObject();
};
TableObject *TableObject::InitializeTableObject()
{
 InvokeBaseConstructor();
 *(void **)this=(void *)0x594c30;
 *(long *)((char *)this+0x20)=0;
 *(long *)((char *)this+0x28)=0;
 *(long *)((char *)this+0x24)=0;
 return this;
}

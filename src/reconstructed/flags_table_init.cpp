struct FlagsTable {
 void InvokeTableObjectInitialization();
 FlagsTable *InitializeFlagsTable();
};
FlagsTable *FlagsTable::InitializeFlagsTable()
{
 InvokeTableObjectInitialization();
 *(void **)this=(void *)0x5946c0;
 *(volatile long *)((char *)this+0x2c)=0;
 *(volatile long *)((char *)this+0x30)=0;
 *(volatile short *)((char *)this+0x40)=0;
 *(volatile long *)((char *)this+0x34)=0;
 *(volatile long *)((char *)this+0x38)=0;
 *(volatile long *)((char *)this+0x3c)=0;
 return this;
}

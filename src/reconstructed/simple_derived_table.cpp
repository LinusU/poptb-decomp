struct SimpleDerivedTable {
 void InvokeTableObjectInitialization();
 SimpleDerivedTable *InitializeSimpleDerivedTable();
};
SimpleDerivedTable *SimpleDerivedTable::InitializeSimpleDerivedTable()
{
 InvokeTableObjectInitialization();
 *(void **)this=(void *)0x594728;
 *(long *)((char *)this+0x2c)=0;
 return this;
}

struct IndexedFlagsTable {
 void InvokeFlagsTableInitialization();
 IndexedFlagsTable *InitializeIndexedFlagsTable(void *source);
};
IndexedFlagsTable *IndexedFlagsTable::InitializeIndexedFlagsTable(void *source)
{
 unsigned char *bytes=(unsigned char *)source;
 InvokeFlagsTableInitialization();
 *(void **)this=(void *)0x594798;
 *(volatile long *)((char *)this+0x38)=0;
 *(volatile void **)((char *)this+0x34)=bytes+0x28;
 *(volatile long *)((char *)this+0x3c)=*(long *)(bytes+4);
 *(volatile short *)((char *)this+0x40)=*(short *)(bytes+0x18);
 *(volatile unsigned char *)((char *)this+0x42)=bytes[0x1a];
 *(volatile unsigned char *)((char *)this+0x43)=bytes[0x1b]&1;
 return this;
}

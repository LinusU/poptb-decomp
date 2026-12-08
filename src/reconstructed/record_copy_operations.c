#pragma pack(push,1)
struct SixDwords {
    unsigned long first;
    unsigned long second;
    unsigned long third;
    unsigned long fourth;
    unsigned long fifth;
    unsigned long sixth;
};

struct IndexedCopyObject {
    unsigned long *records;
    unsigned long *CopyIndexedRecord(unsigned long *output,long index);
};

struct RecordCopyObject {
    unsigned char observed_prefix[0x20];
    unsigned long field20;
    unsigned long field24;
    unsigned char *InitializeCopy(unsigned char *input);
};
#pragma pack(pop)

unsigned long *IndexedCopyObject::CopyIndexedRecord(unsigned long *output,long index)
{
    unsigned long *record=(unsigned long *)((unsigned char *)records+index*148+0x28);
    *(struct SixDwords *)output=*(struct SixDwords *)record;
    return output;
}

unsigned char *CopyFortyByteRecord(unsigned char *output,unsigned char *input)
{
    unsigned long *destination=(unsigned long *)output;
    destination[0]=*(unsigned long *)(input+0x18);
    destination[1]=*(unsigned long *)(input+0x1c);
    destination[2]=*(unsigned long *)(input+0x20);
    destination[3]=*(unsigned long *)(input+0x24);
    *(struct SixDwords *)(destination+4)=*(struct SixDwords *)(input+0x28);
    return output;
}

unsigned char *RecordCopyObject::InitializeCopy(unsigned char *input)
{
    unsigned char *output=(unsigned char *)this;
    unsigned long *destination=(unsigned long *)output;
    *(unsigned long *)(output+0x20)=0;
    *(unsigned long *)(output+0x24)=0;
    destination[0]=*(unsigned long *)(input+0x18);
    destination[1]=*(unsigned long *)(input+0x1c);
    destination[2]=*(unsigned long *)(input+0x20);
    destination[3]=*(unsigned long *)(input+0x24);
    *(struct SixDwords *)(destination+4)=*(struct SixDwords *)(input+0x28);
    return output;
}

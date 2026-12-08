void *memcpy(void*,const void*,unsigned int);
char *strcpy(char*,const char*);
#pragma intrinsic(memcpy,strcpy)
void __stdcall CopyRecordWithString(unsigned char *destination,unsigned char *source)
{
    *(unsigned long *)destination=*(unsigned long *)(source+0x20);
    *(unsigned long *)(destination+0x4)=*(unsigned long *)source;
    memcpy(destination+0x8,source+0x14,8);
    memcpy(destination+0x10,source+0xc,8);
    memcpy(destination+0x18,source+0x4,8);
    strcpy(*(char **)(destination+0x20),(char*)source+0x2c);
}

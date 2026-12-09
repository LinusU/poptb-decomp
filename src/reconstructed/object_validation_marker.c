struct ValidateVirtual {
    virtual long V0();virtual long V1();virtual long V2();virtual long V3();virtual long V4();virtual long V5();virtual long V6();virtual long V7();virtual long V8();virtual long V9();virtual long V10();virtual long V11();
    virtual long Method30(long value);
};

struct ChildObject {
    unsigned char gap[0x1c];
    unsigned long limit;
};

struct ValidateObject {
    unsigned char gap[0xc];
    ChildObject *child;
};

long __fastcall ValidateAndMark(ValidateObject *object,long unused,long *output,unsigned long position,long flag)
{
    ChildObject *child=object->child;

    if(child!=0&&child->limit>=position) {
        if(((ValidateVirtual *)object)->Method30(flag)!=0)return -1;
        object=(ValidateObject *)*output;
        *(unsigned char *)((long)object+0x1b)|=0x40;
        return 0;
    }
    return -1;
}

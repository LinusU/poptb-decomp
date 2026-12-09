struct Method18Base {
    virtual long V0();virtual long V1();virtual long V2();virtual long V3();virtual long V4();virtual long V5();
    virtual void Method18(long old);
};
struct Method2cBase {
    virtual long V0();virtual long V1();virtual long V2();virtual long V3();virtual long V4();virtual long V5();virtual long V6();virtual long V7();virtual long V8();virtual long V9();virtual long V10();
    virtual void Method2c(long old);
};
struct ChildSlot {
    unsigned char gap[4];
    void *child;
};
void __fastcall ReplaceChild18(ChildSlot *object,int unused,Method18Base *value)
{
    if(object->child!=0)value->Method18((long)object->child);
    object->child=value;
}
void __fastcall ReplaceChild2c(ChildSlot *object,int unused,Method2cBase *value)
{
    if(object->child!=0)value->Method2c((long)object->child);
    object->child=value;
}
struct FlagInput {
    unsigned long first;
    unsigned long second;
    unsigned char gap[0xc];
    unsigned char flags;
};
struct FlagOutput {
    unsigned char gap[0x2c];
    unsigned long field2c;
    unsigned long field30;
};
long __fastcall CopyFlaggedFields(FlagOutput *object,int unused,FlagInput *input)
{
    if((input->flags&0x80)!=0)object->field2c=input->first;
    if((input->flags&8)!=0)object->field30=input->second;
    return 0;
}

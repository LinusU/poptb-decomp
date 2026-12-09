struct ReadBase {
    virtual long V0();
    virtual long Read4(void *buffer,long count);
};
struct StreamState {
    unsigned char gap[4];
    ReadBase *input;
    unsigned char gap2[8];
    unsigned long end;
    unsigned long position;
};
long __fastcall ReadVirtualStream(StreamState *object,int unused,void *buffer,unsigned long amount)
{
    unsigned long count=object->end-object->position;
    long result=0;

    if(count>=amount)count=amount;
    if(count!=0)result=object->input->Read4(buffer,count);
    object->position+=result;
    return result;
}
struct ResetBase {
    virtual long Method0(long first,long second);
};
struct ResetObject {
    unsigned char gap[4];
    unsigned long field4;
    unsigned char gap2[0xc];
    unsigned long field14;
    unsigned char gap3[8];
    ResetBase *inner;
    unsigned char gap4[4];
    unsigned long field28;
    unsigned long field2c;
};
long __fastcall ResetInnerObject(ResetObject *object)
{
    ResetBase *inner=object->inner;

    if(inner==0)return 0;
    object->field2c=object->field14;
    object->field14=0;
    inner->Method0(object->field4,object->field28);
    return object->field14>=1;
}

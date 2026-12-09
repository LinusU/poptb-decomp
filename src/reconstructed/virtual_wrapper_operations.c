struct InnerObject {
    virtual long V0();
    virtual long Method4(long first,long second);
    virtual long V2();
    virtual long MethodC(long first,long second);
};

struct OuterLayout {
    unsigned char gap[4];
    InnerObject *inner;
    unsigned char gap2[8];
    long field10;
};

struct OuterVirtual {
    virtual long V0();
    virtual long V1();
    virtual long Method8(long first,long second);
};

long __fastcall InvokeInner4(OuterLayout *object,long unused,long first,long second)
{
    long result=object->inner->Method4(first,second);
    object->field10+=result;
    return result;
}

long __fastcall InvokeOuter8(OuterLayout *object,long unused,long first,long second)
{
    long result=((OuterVirtual *)object)->Method8(first,second);
    object->field10+=result;
    return result;
}

long __fastcall InvokeInnerC(OuterLayout *object,long unused,long first,long second)
{
    long result=object->inner->MethodC(first,second);
    object->field10=result;
    return result;
}

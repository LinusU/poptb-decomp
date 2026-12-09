struct QueryVirtual {
    virtual long V0();virtual long V1();virtual long V2();virtual long V3();virtual long V4();virtual long V5();
    virtual long Method18(long *data,long value,long flag);
};

long __fastcall QueryObjectData(QueryVirtual *object,int unused,long value)
{
    long data[11];

    data[0]=(long)&data[1];
    if(object->Method18(data,value,0)!=0)return 0;
    return data[0]+8;
}

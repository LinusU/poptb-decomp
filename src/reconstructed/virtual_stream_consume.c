struct StreamVirtual {
    virtual long V0();virtual long V1();virtual long V2();virtual long V3();virtual long V4();virtual long V5();virtual long V6();virtual long V7();virtual long V8();virtual long V9();virtual long V10();virtual long V11();virtual long V12();virtual long V13();virtual long V14();virtual long V15();virtual long V16();virtual long V17();virtual long V18();virtual long V19();virtual long V20();virtual long V21();virtual long V22();virtual long V23();virtual long V24();virtual long V25();virtual long V26();
    virtual long Method6c(long source,long count);
};

struct StreamLayout {
    unsigned char gap[0x38];
    unsigned long position;
    unsigned char gap2[0xc];
    unsigned long end;
};

long __fastcall ConsumeVirtualStream(StreamLayout *object,long unused,long source,long amount,unsigned long *consumed)
{
    unsigned long count=object->end-object->position;

    count=count<(unsigned long)amount?count:(unsigned long)amount;
    *consumed=count;
    ((StreamVirtual *)object)->Method6c(source,count);
    object->position+=*consumed;
    return object->position>=object->end;
}

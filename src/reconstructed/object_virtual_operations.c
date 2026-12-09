struct PairBase {
    virtual long V0();
    virtual long V1();
    virtual long V2();
    virtual long V3();
    virtual long V4();
    virtual long V5();
    virtual long V6();
    virtual long V7();
    virtual long V8();
    virtual long V9();
    virtual long V10();
    virtual long Target2c(long value);
    virtual long V12();
    virtual long V13();
    virtual long V14();
    virtual long V15();
    virtual long V16();
    virtual long V17();
    virtual long V18();
    virtual long V19();
    virtual long V20();
    virtual long V21();
    virtual long V22();
    virtual long V23();
    virtual PairBase *GetObject();
};

struct PairLayout {
    unsigned char gap[4];
    long field4;
};

long __fastcall StoreAndInvokeVirtualPair(PairLayout *object,long unused,long value)
{
    object->field4=value;
    PairBase *next=((PairBase *)object)->GetObject();
    return next->Target2c(value);
}

struct InnerLock {
    virtual long Method0(long object,long size);
};

struct DeviceLayout {
    unsigned char gap[0x11bc];
    long inner;
    unsigned char gap2[0x2404-0x11c0];
    unsigned short word2404;
    unsigned short word2406;
    unsigned char gap3[0x440c-0x2408];
    InnerLock *target;
};

long __fastcall ResetDeviceWords(DeviceLayout *object,long unused)
{
    object->word2406=0;
    object->word2404=0;
    return object->target->Method0(object->inner,0x2000);
}

struct OwnedObject {
    virtual long V0();
    virtual long V1();
    virtual long V2();
    virtual long MethodC();
};

struct CleanupVirtual {
    virtual long V0();
    virtual long V1();
    virtual long V2();
    virtual long V3();
    virtual long Method10();
};

struct CleanupLayout {
    unsigned char gap[0x14];
    long field14;
    unsigned char gap2[0x14];
    OwnedObject *inner;
};

long __fastcall CleanupObject(CleanupLayout *object,long unused)
{
    OwnedObject *inner=object->inner;

    if(inner!=0) {
        inner->MethodC();
        object->inner=0;
    }
    if(object->field14!=0) {
        ((CleanupVirtual *)object)->Method10();
        return 0;
    }
    return 1;
}

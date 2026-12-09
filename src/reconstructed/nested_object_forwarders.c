struct InnerVirtual {
    virtual long V0();virtual long V1();virtual long V2();virtual long V3();
    virtual long V4();virtual long V5();virtual long V6();virtual long V7();
    virtual long V8();virtual long V9();virtual long V10();virtual long V11();
    virtual long V12();virtual long V13();virtual long V14();virtual long Target3c(long);
};

struct InnerUpper {
    long TargetUpper(long value);
};

struct InnerLower {
    long TargetLower(long value);
};

struct OuterVirtual {
    unsigned char gap[0x24];
    InnerVirtual *inner;
    long ForwardVirtual3c(long value);
};

struct OuterDirect {
    unsigned char gap[0x20];
    InnerUpper *upper;
    long ForwardUpper(long value);
};

struct OuterLowerDirect {
    unsigned char gap[0x20];
    InnerLower *lower;
    long ForwardLower(long value);
};

long OuterVirtual::ForwardVirtual3c(long value)
{
    return inner->Target3c(value);
}

long OuterDirect::ForwardUpper(long value)
{
    return upper->TargetUpper(value);
}

long OuterLowerDirect::ForwardLower(long value)
{
    return lower->TargetLower(value);
}

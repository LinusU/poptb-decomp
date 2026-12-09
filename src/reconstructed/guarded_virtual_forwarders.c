struct InnerObject {
    virtual long V0();
    virtual long Method4(long a,long b,long c,long d);
    virtual long Method8(long a,long b);
    virtual long MethodC(long a);
    virtual long Method10(long a,long b);
    virtual long Method14(long a,long b,long c);
    virtual long Method18();
    virtual long Method1c(long a,long b);
    virtual long Method20(long a);
    virtual long Method24(long a);
    virtual long Method28(long a,long b);
};

struct OuterLayout {
    unsigned char gap[4];
    InnerObject *inner;
};

#define GUARDED_INNER2(name,member) long __fastcall name(OuterLayout *object,long unused,long a,long b){InnerObject *inner=object->inner;if(inner==0)return -1;return inner->member(a,b);}
#define GUARDED_INNER1(name,member) long __fastcall name(OuterLayout *object,long unused,long a){InnerObject *inner=object->inner;if(inner==0)return -1;return inner->member(a);}

GUARDED_INNER2(GuardedInner10,Method10)

long __fastcall GuardedInner14(OuterLayout *object,long unused,long a,long b,long c)
{
    InnerObject *inner=object->inner;
    if(inner==0)return -1;
    return inner->Method14(a,b,c);
}

GUARDED_INNER2(GuardedInner8,Method8)
GUARDED_INNER1(GuardedInnerC,MethodC)

long __fastcall GuardedInner4(OuterLayout *object,long unused,long a,long b,long c,long d)
{
    InnerObject *inner=object->inner;
    if(inner==0)return -1;
    return inner->Method4(a,b,c,d);
}

long __fastcall GuardedInner18(OuterLayout *object,long unused)
{
    InnerObject *inner=object->inner;
    if(inner==0)return 0;
    return inner->Method18();
}

GUARDED_INNER2(GuardedInner1c,Method1c)
GUARDED_INNER1(GuardedInner20,Method20)
GUARDED_INNER1(GuardedInner24,Method24)
GUARDED_INNER2(GuardedInner28,Method28)

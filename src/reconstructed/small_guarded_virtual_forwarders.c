struct SmallInnerObject {
    virtual long V0();
    virtual long Method4(long a,long b);
    virtual long Method8(long a,long b);
    virtual long MethodC(long a,long b);
    virtual long Method10();
    virtual long Method14();
};

struct SmallOuterLayout {
    unsigned char gap[4];
    SmallInnerObject *inner;
};

#define SMALL_GUARDED2(name,member) long __fastcall name(SmallOuterLayout *object,long unused,long a,long b){SmallInnerObject *inner=object->inner;if(inner==0)return -1;return inner->member(a,b);}
SMALL_GUARDED2(GuardedSmallInner4,Method4)
SMALL_GUARDED2(GuardedSmallInner8,Method8)
SMALL_GUARDED2(GuardedSmallInnerC,MethodC)

#define SMALL_GUARDED0(name,member) long __fastcall name(SmallOuterLayout *object,long unused){SmallInnerObject *inner=object->inner;if(inner==0)return -1;return inner->member();}
SMALL_GUARDED0(GuardedSmallInner10,Method10)
SMALL_GUARDED0(GuardedSmallInner14,Method14)

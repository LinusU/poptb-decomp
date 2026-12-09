struct VirtualBase {
    virtual long V0();
    virtual long V1();
    virtual long V2();
    virtual long V3();
    virtual long V4();
    virtual long V5();
    virtual long V6();
    virtual long Target1c(long value);
    virtual long V8();
    virtual long Tail24();
    virtual long Target28(long value);
    virtual long V11();
    virtual long V12();
    virtual long V13();
    virtual long Target38(long value);
    virtual long Tail3c();
    virtual long Target40(long value);
    virtual long Tail44();
    virtual long Target48(long value);
    virtual long Tail4c();
    virtual long Target50(short value);
    virtual long Tail54();
    virtual long Tail58();
    virtual long Tail5c();
    virtual VirtualBase *GetObject();
};

#define PAIR(name,target) long __fastcall name(VirtualBase *object,long unused,long value){object=object->GetObject();return object->target(value);}
PAIR(InvokeVirtualPair1c,Target1c)
PAIR(InvokeVirtualPair28,Target28)
PAIR(InvokeVirtualPair38,Target38)
PAIR(InvokeVirtualPair40,Target40)
PAIR(InvokeVirtualPair48,Target48)

long __fastcall InvokeVirtualPair50(VirtualBase *object,long unused,short value)
{
    object=object->GetObject();
    return object->Target50(value);
}

#define TAIL(name,target) long __fastcall name(VirtualBase *object,long unused){object=object->GetObject();return object->target();}
TAIL(TailVirtualPair24,Tail24)
TAIL(TailVirtualPair3c,Tail3c)
TAIL(TailVirtualPair44,Tail44)
TAIL(TailVirtualPair4c,Tail4c)
TAIL(TailVirtualPair54,Tail54)
TAIL(TailVirtualPair58,Tail58)
TAIL(TailVirtualPair5c,Tail5c)

struct Field14Object {
    unsigned char gap[0x14];
    long field14;
};

long __fastcall GetObjectField14(Field14Object *object)
{
    return object->field14;
}

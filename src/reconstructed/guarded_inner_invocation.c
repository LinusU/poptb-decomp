#pragma pack(push, 1)
class InnerInvokeObject {
    virtual void Method0();
public:
    virtual void Method4(long first,long second);
};
class GuardedInnerObject {
    virtual void Replace(GuardedInnerObject *node);
    virtual void SetPreviousLink(GuardedInnerObject *node);
    virtual void SetNextLink(GuardedInnerObject *node);
    virtual void ReleaseLink();
    virtual void VirtualSlot4();
    virtual void Insert(GuardedInnerObject *node);
    virtual void *VirtualSlot6(void *key);
    virtual void VirtualSlot7(void *value);
    virtual long VirtualSlot8(void *first,void *second,void *third);
    virtual void VirtualSlot9();
    virtual long VirtualSlot10(void *value);
    virtual void SetField4(void *value);
    virtual long ForwardVirtualSlot12(long value);
public:
    virtual void ForwardVirtualSlot13();
    long field4;
    unsigned char gap8[0xc];
    GuardedInnerObject *next14;
    void *previous18;
    unsigned char gap1c[8];
    InnerInvokeObject *inner;
    long field28;
    void InvokeInner();
    void LayoutPadding0();    void LayoutPadding1();    void LayoutPadding2();    void LayoutPadding3();    void LayoutPadding4();    void LayoutPadding5();    void LayoutPadding6();    void LayoutPadding7();    void LayoutPadding8();    void LayoutPadding9();    void LayoutPadding10();    void LayoutPadding11();    void LayoutPadding12();    void LayoutPadding13();    void LayoutPadding14();    void LayoutPadding15();    void LayoutPadding16();    void LayoutPadding17();    void LayoutPadding18();    void LayoutPadding19();    void LayoutPadding20();    void LayoutPadding21();    void LayoutPadding22();    void LayoutPadding23();    void LayoutPadding24();    void LayoutPadding25();    void LayoutPadding26();};
#pragma pack(pop)

void GuardedInnerObject::InvokeInner()
{
    if(inner)inner->Method4(field4,field28);
    else GuardedInnerObject::ForwardVirtualSlot13();
}
void GuardedInnerObject::LayoutPadding0()
{
}
void GuardedInnerObject::LayoutPadding1()
{
}
void GuardedInnerObject::LayoutPadding2()
{
}
void GuardedInnerObject::LayoutPadding3()
{
}
void GuardedInnerObject::LayoutPadding4()
{
}
void GuardedInnerObject::LayoutPadding5()
{
}
void GuardedInnerObject::LayoutPadding6()
{
}
void GuardedInnerObject::LayoutPadding7()
{
}
void GuardedInnerObject::LayoutPadding8()
{
}
void GuardedInnerObject::LayoutPadding9()
{
}
void GuardedInnerObject::LayoutPadding10()
{
}
void GuardedInnerObject::LayoutPadding11()
{
}
void GuardedInnerObject::LayoutPadding12()
{
}
void GuardedInnerObject::LayoutPadding13()
{
}
void GuardedInnerObject::LayoutPadding14()
{
}
void GuardedInnerObject::LayoutPadding15()
{
}
void GuardedInnerObject::LayoutPadding16()
{
}
void GuardedInnerObject::LayoutPadding17()
{
}
void GuardedInnerObject::LayoutPadding18()
{
}
void GuardedInnerObject::LayoutPadding19()
{
}
void GuardedInnerObject::LayoutPadding20()
{
}
void GuardedInnerObject::LayoutPadding21()
{
}
void GuardedInnerObject::LayoutPadding22()
{
}
void GuardedInnerObject::LayoutPadding23()
{
}
void GuardedInnerObject::LayoutPadding24()
{
}
void GuardedInnerObject::LayoutPadding25()
{
}
void GuardedInnerObject::LayoutPadding26()
{
}

void GuardedInnerObject::ForwardVirtualSlot13()
{
    if(next14)next14->ForwardVirtualSlot13();
}
